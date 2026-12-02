@echo off
setlocal
cd /d "%~dp0"
rem GCC aus PATH verwenden, sonst typische MSYS2-Pfade pruefen.
where.exe g++.exe >nul 2>nul
if not errorlevel 1 goto compile
for %%D in ("C:\msys64\ucrt64\bin" "C:\msys64\mingw64\bin" "D:\msys64\ucrt64\bin" "D:\ucrt64\bin" "D:\msys64\mingw64\bin" "D:\mingw64\bin") do (
    if exist "%%~D\g++.exe" (
        set "PATH=%%~D;%PATH%"
        goto compile
    )
)
echo Fehler: g++ wurde nicht gefunden. Bitte MSYS2 GCC installieren.
echo Anleitung: README.md
exit /b 1

:compile
rem Nur die fuenf C++-Quelldateien kompilieren, nie eine EXE.
echo Kompiliere Vier Gewinnt ...
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -static -Iinclude src/main.cpp src/Spiel.cpp src/Spieler.cpp src/Spielfeld.cpp src/Dateien.cpp -o VierGewinnt.exe
if errorlevel 1 (
    echo Build fehlgeschlagen. Bitte Fehlermeldung beachten.
    exit /b 1
)
echo Build erfolgreich: VierGewinnt.exe
exit /b 0
