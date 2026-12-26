@echo off
chcp 65001 >nul
setlocal
cd /d "%~dp0"

powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0clean_cdk_cache.ps1" %*
set "EXIT_CODE=%ERRORLEVEL%"

if not "%EXIT_CODE%"=="0" (
    echo Clean CDK cache finished with error code %EXIT_CODE%.
)
pause
exit /b %EXIT_CODE%
