@echo off
chcp 65001 >nul
setlocal EnableDelayedExpansion

set "ROOT=%~dp0"
set "PYTHON=python"
if defined PSMATE_PYTHON set "PYTHON=%PSMATE_PYTHON%"
set "CLI=%ROOT%modules\core\cli.py"
set "DLL=%ROOT%assets\DownloadLib.dll"
set "SKILL_SRC=%ROOT%skill\autoburn"
set "MODE=all"

if /i "%~1"=="--cli-only" set "MODE=cli"
if /i "%~1"=="--skill-only" set "MODE=skill"

"%PYTHON%" --version >nul 2>nul
if errorlevel 1 (
    echo ERROR: Python not found.
    echo Set PSMATE_PYTHON to python.exe and retry.
    exit /b 2
)

if not "%MODE%"=="skill" (
    "%PYTHON%" "%CLI%" --dll "%DLL%" install --add-path
    if errorlevel 1 exit /b 1
)

if not "%MODE%"=="cli" (
    if defined PSMATE_SKILLS set "SKILL_DEST=!PSMATE_SKILLS!"
    if not defined SKILL_DEST if defined CODEX_HOME set "SKILL_DEST=!CODEX_HOME!\skills\autoburn"
    if not defined SKILL_DEST set "SKILL_DEST=!USERPROFILE!\.codex\skills\autoburn"
    if not exist "!SKILL_DEST!" mkdir "!SKILL_DEST!"
    xcopy "%SKILL_SRC%\*" "!SKILL_DEST!\" /E /I /Y >nul
    if errorlevel 1 exit /b 1
    echo SKILL_INSTALLED=!SKILL_DEST!
)

echo INSTALL_OK=1
echo Restart the terminal before using the bare command: psmate
exit /b 0
