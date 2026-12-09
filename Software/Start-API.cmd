@echo off
rem Start de SPPR API. Eerste keer: maakt .venv en installeert alles.
rem Andere poort: Start-API.cmd 8001
cd /d "%~dp0"
set PORT=%1
if "%PORT%"=="" set PORT=8000
if not exist .venv\Scripts\python.exe (
    python -m venv .venv
    .venv\Scripts\python -m pip install -r requirements.txt
)
.venv\Scripts\python -m uvicorn app.main:app --reload --port %PORT%
