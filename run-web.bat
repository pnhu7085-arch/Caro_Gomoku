@echo off
title Co Caro (  15x15) - Web Server
cd /d "%~dp0"
echo ======================================================
echo   Co Caro (Gomoku 15x15) - Ban Web HTML5 (Version 1.0)
echo   Mo trinh duyet tai: http://127.0.0.1:8000
echo   (KHONG dung http://[::]:8000)
echo   Nhan Ctrl+C hoac dong cua so nay de dung server.
echo ======================================================
start "" /b cmd /c "timeout /t 2 /nobreak >nul & start "" http://127.0.0.1:8000"
uv run python -m http.server 8000 -b 127.0.0.1 -d web
pause
