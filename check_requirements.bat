@echo off
echo ========================================
echo PortWatchCLI Requirements Checker
echo ========================================
echo.

echo Checking for CMake...
where cmake >nul 2>&1
if %errorlevel% equ 0 (
    echo [OK] CMake found:
    cmake --version
) else (
    echo [MISSING] CMake not found
    echo.
    echo Please install CMake from:
    echo https://cmake.org/download/
    echo.
    echo Make sure to check "Add CMake to PATH" during installation.
)

echo.
echo Checking for C++ compiler...
where cl >nul 2>&1
if %errorlevel% equ 0 (
    echo [OK] MSVC compiler found
    cl 2>&1 | findstr /C:"Version"
) else (
    echo [INFO] MSVC not in PATH
    echo Checking for MinGW...
    where g++ >nul 2>&1
    if %errorlevel% equ 0 (
        echo [OK] MinGW found:
        g++ --version | findstr /C:"g++"
    ) else (
        echo [MISSING] No C++ compiler found
        echo.
        echo Install options:
        echo 1. Visual Studio 2019+ with C++ tools
        echo    https://visualstudio.microsoft.com/downloads/
        echo 2. MinGW via MSYS2:
        echo    https://www.msys2.org/
    )
)

echo.
echo ========================================
pause

