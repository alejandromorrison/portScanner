@echo off
echo ========================================
echo PortWatchCLI Global Installation
echo ========================================
echo.

REM Check if running as administrator
net session >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: This script requires administrator privileges.
    echo Please run as Administrator to install globally.
    echo.
    echo Alternative: Add the build directory to your PATH manually.
    pause
    exit /b 1
)

REM Build the project first
echo Building PortWatchCLI...
call build.bat
if %errorlevel% neq 0 (
    echo Build failed. Cannot install.
    pause
    exit /b 1
)

REM Create global installation directory
set INSTALL_DIR=C:\Program Files\PortWatchCLI
echo Creating installation directory: %INSTALL_DIR%
mkdir "%INSTALL_DIR%" 2>nul

REM Copy executable
echo Installing executable...
copy "build\Release\portwatchcli.exe" "%INSTALL_DIR%\portwatchcli.exe"

REM Add to PATH
echo Adding to system PATH...
setx PATH "%PATH%;%INSTALL_DIR%" /M

echo.
echo ========================================
echo Installation completed successfully!
echo ========================================
echo.
echo PortWatchCLI is now installed globally.
echo You can now run 'portwatchcli' from anywhere.
echo.
echo Restart your terminal/PowerShell to use the new PATH.
echo.
echo Test it with:
echo   portwatchcli --help
echo   portwatchcli --dangerous-only
echo.
pause

