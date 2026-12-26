# BAW E7 drive recorder. Windows only, nothing to install.
# Reads every standard OBD2 value the car lists, over and over, and saves each reply to a CSV file.
# Read only: it sends adapter setup commands and standard "mode 01" reads. It never asks for the VIN.
param(
  [string]$Port,                 # e.g. COM6. Found automatically for a paired adapter named OBDII or similar.
  [double]$Minutes = 0,          # Stop by itself after this long. 0 = until Q is pressed.
  [string]$Folder,               # Where to save. Default: a 'recordings' folder inside this one.
  [int]$Baud = 38400,            # Bluetooth ignores this. Use 115200 for an OBDLink USB adapter.
  [ValidateRange(0, 4)][int]$State = 0,   # 1 on but not READY, 2 READY and parked, 3 driving, 4 charging
  [switch]$NoPrompt
)
$ErrorActionPreference = 'Stop'
if (-not $Folder) { $Folder = Join-Path $PSScriptRoot 'recordings' }
$ic = [Globalization.CultureInfo]::InvariantCulture
$stateNames = 'not noted', 'on, not READY', 'READY, parked', 'driving', 'charging'

function Find-ObdPort {
  $all = Get-CimInstance Win32_PnPEntity | Where-Object { $_.DeviceID -like 'BTHENUM\*' }
  foreach ($d in $all | Where-Object { $_.DeviceID -match '\\DEV_([0-9A-F]{12})' -and $_.Name -match 'OBD|ELM|V-?LINK' }) {
    $address = [regex]::Match($d.DeviceID, 'DEV_([0-9A-F]{12})').Groups[1].Value
    foreach ($p in $all | Where-Object { $_.DeviceID -match $address -and $_.Name -match '\((COM\d+)\)' }) {
      return [regex]::Match($p.Name, '\((COM\d+)\)').Groups[1].Value
    }
  }
}

function Send-Elm([string]$Command, [int]$TimeoutMs = 3000) {
  if ($Command -notmatch '^(AT(Z|E0|L0|S1|H1|SP0|RV|MA)|01[0-9A-F]{2})$') { throw "Blocked command: $Command" }
  $script:serial.DiscardInBuffer()
  $script:serial.Write("$Command`r")
  $text = ''; $clock = [Diagnostics.Stopwatch]::StartNew()
  while ($text -notmatch '>') {
    if ($clock.ElapsedMilliseconds -gt $TimeoutMs) { throw "No answer to $Command" }
    Start-Sleep -Milliseconds 5
    $text += $script:serial.ReadExisting()
  }
  ($text -replace '[>\0]', '' -replace '[\r\n]+', ' | ').Trim(' ', '|')
}

function Connect-Car {
  $script:serial = New-Object System.IO.Ports.SerialPort $Port, $Baud, 'None', 8, 'One'
  $script:serial.WriteTimeout = 3000
  $script:serial.Open()
  [void](Send-Elm 'ATZ' 6000)
  foreach ($c in 'ATE0', 'ATL0', 'ATS1', 'ATH1', 'ATSP0') { [void](Send-Elm $c) }
  # The adapter answers even when the car is off, so only a real reply from the car counts as connected.
  $reply = Send-Elm '0100' 15000
  if ($null -eq (Get-Data $reply '00')) { throw 'The adapter works, but the car is not answering. Is it switched on?' }
  $reply
}

function Close-Car { if ($script:serial) { try { $script:serial.Close() } catch {}; $script:serial = $null } }

# Data bytes of a mode 01 reply as "00 1F", or $null when the car did not answer this one.
function Get-Data([string]$Reply, [string]$Code) {
  foreach ($line in $Reply -split ' \| ') {
    if ($line -match "^[0-9A-F]{3} 0([1-7]) 41 $Code((?: [0-9A-F]{2})*)") { $n = [int]$Matches[1] - 2; return (($Matches[2].Trim() -split ' ')[0..($n - 1)] -join ' ') }
    if ($line -match "^[0-9A-F]{3} 1([0-9A-F]) ([0-9A-F]{2}) 41 $Code(.*)$") {
      # Long reply: join the parts, then cut to the stated length so filler bytes are not mistaken for data.
      $size = [Convert]::ToInt32($Matches[1] + $Matches[2], 16) - 2; $head = $Matches[3].Trim()
      $rest = [regex]::Matches($Reply, '(?:^|\| )[0-9A-F]{3} 2[0-9A-F]((?: [0-9A-F]{2})+)') | ForEach-Object { $_.Groups[1].Value.Trim() }
      $bytes = @(((@($head) + @($rest)) -join ' ') -split ' ' | Where-Object { $_ })
      if ($bytes.Count -lt $size) { return $null }   # a part went missing
      return ($bytes[0..($size - 1)] -join ' ')
    }
  }
  return $null
}

function Write-Row([string]$Request, [string]$Reply) {
  $now = Get-Date
  $script:log.WriteLine(('{0},{1},{2},"{3}","{4}"' -f $now.ToUniversalTime().ToString('yyyy-MM-ddTHH:mm:ss.fffZ', $ic), ($now - $script:began).TotalSeconds.ToString('F1', $ic), $Request, $Reply.Replace('"', "'"), $stateNames[$script:carState]))
}

function Save-Summary {
  $lines = @("BAW E7 drive recording, $([math]::Round(((Get-Date) - $script:began).TotalMinutes, 1)) minutes, $script:passes passes, $script:drops reconnects", '')
  foreach ($k in $script:seen.Keys | Sort-Object) {
    $s = $script:seen[$k]
    $what = if ($k -eq 'ATRV') { 'adapter voltage' } elseif ($s.NonZero) { "NOT ZERO, first at $($s.FirstAt) s" } else { 'always zero' }
    $lines += '{0}: {1} samples, {2} different values, {3}. Examples: {4}' -f $k, $s.Count, $s.Values.Count, $what, (@($s.Values.Keys | Select-Object -First 8) -join ' / ')
  }
  # The control module's own supply voltage (0142) gives a placeholder away: a real one reads about 12 V in any state.
  $lines += '', 'By car state:'
  foreach ($k in $script:byState.Keys | Sort-Object) {
    $b = $script:byState[$k]
    $lines += '  {0}: {1} readings taken, {2}' -f $k, $b.Count, $(if ($b.Live.Count) { 'real data in ' + (@($b.Live.Keys | Sort-Object) -join ', ') } else { 'all zero' })
  }
  $live = @($script:seen.Keys | Where-Object { $script:seen[$_].NonZero })
  $lines += '', $(if ($live.Count) { "VERDICT: real data found in $($live -join ', '). The standard readings are worth decoding." }
    elseif ($script:byState.ContainsKey('driving') -and $script:seen.ContainsKey('010D')) { 'VERDICT: speed and everything else stayed zero while driving. These are placeholders, so a better adapter is the next step.' }
    elseif ($script:seen.ContainsKey('0142')) { 'VERDICT: probably placeholders, because the car reports its own supply as 0 V. A recording marked as driving would confirm it.' }
    else { 'VERDICT: not enough data yet.' })
  $lines += '', "Extra codes tried that the car does not list: $script:tried", "Lines heard while only listening: $script:heard"
  Set-Content -Path $script:summaryPath -Value $lines -Encoding UTF8
}

function Add-Seen([string]$Key, [string]$Value) {
  if (-not $script:seen.ContainsKey($Key)) { $script:seen[$Key] = @{ Count = 0; Values = [ordered]@{}; NonZero = $false; FirstAt = '' } }
  $s = $script:seen[$Key]; $s.Count++
  if ($Key -ne 'ATRV') {
    $name = $stateNames[$script:carState]
    if (-not $script:byState.ContainsKey($name)) { $script:byState[$name] = @{ Count = 0; Live = @{} } }
    $script:byState[$name].Count++
    if ($Value -match '[1-9A-F]') { $script:byState[$name].Live[$Key] = 1 }
  }
  if ($s.Values.Count -lt 5000) { $s.Values[$Value] = 1 }
  if ($Key -ne 'ATRV' -and -not $s.NonZero -and $Value -match '[1-9A-F]') {
    $s.NonZero = $true; $s.FirstAt = [int]((Get-Date) - $script:began).TotalSeconds
    Write-Host "  Reading $Key is no longer zero: $Value" -ForegroundColor Green
  }
}

Write-Host "`nBAW E7 drive recorder`n" -ForegroundColor Cyan
if (-not $Port) { $Port = Find-ObdPort }
if (-not $Port) { Write-Host 'No paired OBD adapter found. Pair it in Bluetooth settings, or run with -Port COM6 (your port).' -ForegroundColor Red; exit 1 }
if (-not $NoPrompt) {
  Write-Host 'Set this up while parked: car in READY, laptop plugged in or charged, lid open, secured.'
  Write-Host "Close the dashboard page first, because only one program can use the adapter.`nDon't touch the laptop while driving.`n"
  Write-Host "What is the car doing now?`n  1  On, but not READY`n  2  READY and parked`n  3  Driving (choose this if you are about to set off)`n  4  Charging"
  while ($State -notin 1..4) { $answer = Read-Host 'Type 1, 2, 3 or 4 and press Enter to start'; if ($answer -match '^[1-4]$') { $State = [int]$answer } }
}

# Keep Windows awake while this window is open. Closing the lid can still put it to sleep.
Add-Type -Namespace BawE7 -Name Power -MemberDefinition '[DllImport("kernel32.dll")] public static extern uint SetThreadExecutionState(uint flags);'
[void][BawE7.Power]::SetThreadExecutionState([uint32]2147483651)

[void](New-Item -ItemType Directory -Force $Folder)
$name = 'drive-' + (Get-Date -Format 'yyyy-MM-dd-HHmmss')
$csvPath = Join-Path $Folder "$name.csv"; $script:summaryPath = Join-Path $Folder "$name-summary.txt"
$script:log = New-Object IO.StreamWriter $csvPath, $false, (New-Object Text.UTF8Encoding $false)
$script:log.AutoFlush = $true   # Every row reaches the disk at once, so a crash loses nothing.
$script:log.WriteLine('time_utc,seconds,request,reply,car_state')
$script:began = Get-Date; $script:seen = @{}; $script:passes = 0; $script:drops = 0; $script:tried = 0; $script:heard = 0; $script:byState = @{}; $script:carState = $State
$codes = New-Object Collections.Generic.List[string]
$extra = New-Object Collections.Generic.Queue[string]
$failures = 0; $connected = $false; $lastListen = Get-Date; $stop = $false

try {
  while (-not $stop) {
    try {
      if (-not $connected) {
        Write-Row 'CONNECT' (Connect-Car); $connected = $true
        if ($codes.Count -eq 0) {
          # Ask the car which readings it has. Its first block is empty, so later blocks are always asked for too.
          foreach ($base in 0..6 | ForEach-Object { $_ * 32 }) {
            $h = $base.ToString('X2'); $reply = Send-Elm "01$h"; Write-Row "01$h" $reply
            $data = Get-Data $reply $h
            if ($data) { $b = $data -split ' ' | ForEach-Object { [Convert]::ToInt32($_, 16) }
              foreach ($i in 0..30) { if ($b[$i -shr 3] -band (0x80 -shr ($i -band 7))) { $codes.Add(($base + $i + 1).ToString('X2')) } } }
          }
          foreach ($i in 1..255) { $h = $i.ToString('X2'); if ($i % 32 -and -not $codes.Contains($h)) { $extra.Enqueue($h) } }
          Write-Host "Recording $($codes.Count) readings from $Port, car state: $($stateNames[$script:carState]).`nWhen parked: press Q to stop, or 1 to 4 if the car's state changes.`n" -ForegroundColor Green
        }
      }
      $v = Send-Elm 'ATRV'; Write-Row 'ATRV' $v; Add-Seen 'ATRV' $v
      foreach ($c in @($codes)) {
        $reply = Send-Elm "01$c"; Write-Row "01$c" $reply
        $data = Get-Data $reply $c; if ($null -ne $data) { Add-Seen "01$c" $data }
      }
      # Two codes the car doesn't list, each pass, in case one answers anyway.
      foreach ($n in 1..2) { if ($extra.Count) {
        $c = $extra.Dequeue(); $reply = Send-Elm "01$c"; $script:tried++
        $data = Get-Data $reply $c; if ($null -ne $data) { Write-Row "01$c" $reply; Add-Seen "01$c" $data; $codes.Add($c) }
      } }
      # Once a minute, only listen for 2 seconds: anything the car broadcasts by itself shows up here.
      if (((Get-Date) - $lastListen).TotalSeconds -ge 60) {
        $lastListen = Get-Date; $script:serial.DiscardInBuffer(); $script:serial.Write("ATMA`r"); Start-Sleep -Seconds 2
        $text = $script:serial.ReadExisting(); $script:serial.Write("`r"); Start-Sleep -Milliseconds 400; $text += $script:serial.ReadExisting()
        $frames = @($text -split '[\r\n>]+' | Where-Object { $_ -match '^[0-9A-F]{3}( [0-9A-F]{2})+\s*$' })
        $script:heard += $frames.Count; Write-Row 'LISTEN' ($frames -join ' | '); Save-Summary
      }
      $script:passes++; $failures = 0
      $moving = @($script:seen.Keys | Where-Object { $script:seen[$_].NonZero }).Count
      Write-Host ("`r{0:hh\:mm\:ss}  12 V system: {1}  passes: {2}  readings not zero: {3}   " -f ((Get-Date) - $script:began), $v, $script:passes, $moving) -NoNewline
    } catch {
      $failures++; Write-Row 'ERROR' $_.Exception.Message
      if ($failures -ge 2 -or -not $connected) {
        if ($connected) { $script:drops++ }
        $connected = $false; Close-Car
        Write-Host "`nNOT RECORDING: $($_.Exception.Message) Trying again..." -ForegroundColor Yellow
        Start-Sleep -Seconds 3
      }
    }
    if ($Minutes -gt 0 -and ((Get-Date) - $script:began).TotalMinutes -ge $Minutes) { $stop = $true }
    if (-not $NoPrompt) { while ([Console]::KeyAvailable) {
      $key = [Console]::ReadKey($true).KeyChar
      if ($key -eq 'q') { $stop = $true }
      elseif ($key -match '[1-4]') { $script:carState = [int]"$key"; Write-Row 'STATE' $stateNames[$script:carState]; Write-Host "`nCar state is now: $($stateNames[$script:carState])" -ForegroundColor Cyan }
    } }
  }
} finally {
  Save-Summary; $script:log.Close(); Close-Car
  [void][BawE7.Power]::SetThreadExecutionState([uint32]2147483648)
}
Write-Host "`n`nSaved in $Folder`n"
Get-Content $script:summaryPath
if (-not $NoPrompt) { [void](Read-Host "`nPress Enter to close") }
