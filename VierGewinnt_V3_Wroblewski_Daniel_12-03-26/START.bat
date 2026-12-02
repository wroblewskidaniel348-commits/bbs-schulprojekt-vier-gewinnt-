@echo off
setlocal
cd /d "%~dp0"
call BUILD.bat
if errorlevel 1 (
    pause
    exit /b 1
)
VierGewinnt.exe
if errorlevel 1 (
    echo Das Spiel wurde mit einem Fehler beendet.
    pause
    exit /b 1
)
pause
exit /b 0
