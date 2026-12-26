@echo off
chcp 65001 >nul
setlocal
cd /d "%~dp0"

set "DEFAULT_PORT=COM109"
if defined RESET_COM_PORT set "DEFAULT_PORT=%RESET_COM_PORT%"

set "RESET_PORT=%~1"
if /I "%~1"=="-Port" set "RESET_PORT=%~2"
if not defined RESET_PORT set "RESET_PORT=%DEFAULT_PORT%"

powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0reset.ps1" -Port "%RESET_PORT%"
set "EXIT_CODE=%ERRORLEVEL%"

if not "%EXIT_CODE%"=="0" (
    echo Reset failed with error code %EXIT_CODE%.
)
pause
exit /b %EXIT_CODE%
