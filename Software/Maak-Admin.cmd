@echo off
rem Maak een speler admin:   Maak-Admin.cmd koen
rem Admin weghalen:          Maak-Admin.cmd koen --remove
rem Lijst van admins:        Maak-Admin.cmd --list
cd /d "%~dp0"
if not exist .venv\Scripts\python.exe (
    python -m venv .venv
    .venv\Scripts\python -m pip install -r requirements.txt
)
.venv\Scripts\python -m app.make_admin %*
