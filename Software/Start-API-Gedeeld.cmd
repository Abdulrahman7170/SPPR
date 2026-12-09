@echo off
rem Start de SPPR API zo dat andere pc's op hetzelfde netwerk hem kunnen gebruiken.
rem Iedereen gebruikt dan deze ene database (sppr.db op deze pc).
cd /d "%~dp0"
if not exist .venv\Scripts\python.exe (
    python -m venv .venv
    .venv\Scripts\python -m pip install -r requirements.txt
)
echo.
echo  Teamgenoten gebruiken een van deze adressen (zelfde netwerk):
for /f "tokens=2 delims=:" %%a in ('ipconfig ^| findstr /c:"IPv4"') do for /f "tokens=*" %%b in ("%%a") do echo     http://%%b:8000
echo.
echo  Zet in de website: VITE_API_URL=http://^<IP-adres^>:8000
echo  Laat dit venster open zolang jullie testen.
echo.
.venv\Scripts\python -m uvicorn app.main:app --host 0.0.0.0 --port 8000
