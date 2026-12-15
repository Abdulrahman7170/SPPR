@echo off
setlocal
set "launcher=%LOCALAPPDATA%\SPPR\Launcher\coincollectorLauncher.exe"
if not exist "%launcher%" (
  if not exist "%~dp0Build-Arena.ps1" (
    echo Dubbelklik eerst op START HIER in de uitgepakte map.
    pause
    exit /b 1
  )
  powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0Build-Arena.ps1" -Register
  if errorlevel 1 goto failed
)
"%launcher%"
if not errorlevel 1 exit /b 0
:failed
echo Starten mislukt. Controleer de installatie van Unreal Engine en Visual Studio C++.
pause
exit /b 1
