@echo off
setlocal enabledelayedexpansion
set "SCRIPT=%~dp0trace_clean.ps1"

net session >nul 2>&1
if %errorlevel% neq 0 (
    echo  [!] Yonetici hakki gerekiyor, yeniden baslatiliyor...
    powershell -Command "Start-Process cmd -ArgumentList '/c \"%~f0\"' -Verb RunAs -WorkingDirectory '%~dp0'"
    exit /b 0
)

if not exist "%SCRIPT%" (
    echo  [HATA] trace_clean.ps1 bulunamadi: %SCRIPT%
    pause
    exit /b 1
)

powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%SCRIPT%"

if %errorlevel% neq 0 (
    echo.
    echo  [HATA] Islem hatayla sonuclandi ^(kod: %errorlevel%^)
    pause
)

endlocal
