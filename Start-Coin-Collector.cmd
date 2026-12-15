@echo off
setlocal
if not exist "%LOCALAPPDATA%\SPPR\Launcher\coincollectorLauncher.exe" (
  powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0Game\Build-Arena.ps1" -Register
  if errorlevel 1 goto failed
)
cd /d "%~dp0Full-stack\coin-collector-website"
if not exist "node_modules\.bin\vite.cmd" (
  call npm.cmd ci
  if errorlevel 1 goto failed
)
echo Houd dit venster open. Kies na het inloggen My Account en dan Speel.
call npm.cmd run dev -- --host localhost --port 5173 --strictPort --open /my-account
if not errorlevel 1 exit /b 0
:failed
echo Controleer de melding hierboven. Draait de site al? Open dan http://localhost:5173/my-account
pause
exit /b 1
