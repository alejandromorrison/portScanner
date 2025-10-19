@echo off
echo ========================================
echo PortWatchCLI Build Script
echo ========================================
echo.

REM Check if build directory exists
if exist build (
    echo Build directory exists. Cleaning...
    rmdir /s /q build
)

REM Create build directory
echo Creating build directory...
mkdir build
cd build

echo.
echo Running CMake configuration...
cmake ..

if %errorlevel% neq 0 (
    echo.
    echo ERROR: CMake configuration failed!
    echo Please ensure CMake is installed and in your PATH.
    pause
    exit /b 1
)

echo.
echo Building project...
cmake --build . --config Release

if %errorlevel% neq 0 (
    echo.
    echo ERROR: Build failed!
    pause
    exit /b 1
)

echo.
echo ========================================
echo Build completed successfully!
echo ========================================
echo.
echo Executable location: build\Release\portwatchcli.exe
echo.
echo To run the program:
echo   cd build\Release
echo   portwatchcli.exe --help
echo.
pause

