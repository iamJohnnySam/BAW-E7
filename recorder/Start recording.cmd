@echo off
title BAW E7 drive recorder
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0record-drive.ps1" %*
if errorlevel 1 pause
