@echo off
title Player Leaderboard - Tests
python "%~dp0run_tests.py"
set "test_result=%errorlevel%"
echo.
pause
exit /b %test_result%
