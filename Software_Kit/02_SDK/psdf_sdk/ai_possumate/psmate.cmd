@echo off
chcp 65001 >nul
setlocal
if not defined PSMATE_SDK_ROOT (
    if exist "%~dp0..\project" if exist "%~dp0..\platform" set "PSMATE_SDK_ROOT=%~dp0.."
)

set "PYTHON=python"
if defined PSMATE_PYTHON set "PYTHON=%PSMATE_PYTHON%"

"%PYTHON%" "%~dp0modules\core\cli.py" %*
exit /b %ERRORLEVEL%
