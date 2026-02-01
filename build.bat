@echo off
REM Build script for Algorithms Performance Benchmark

setlocal enabledelayedexpansion

echo.
echo ====================================================================
echo Algorithms Performance Benchmark - Build Script
echo ====================================================================
echo.

REM Check if CMake is installed
cmake --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: CMake is not installed or not in PATH
    echo Please install CMake from: https://cmake.org/download/
    echo.
    pause
    exit /b 1
)

REM Create build directory
if not exist build (
    echo Creating build directory...
    mkdir build
) else (
    echo Build directory already exists
)

REM Generate build files
echo.
echo Generating CMake build files...
cd build
cmake .. -G "Visual Studio 17 2022"
if errorlevel 1 (
    echo ERROR: CMake configuration failed
    pause
    exit /b 1
)

REM Build the project
echo.
echo Building project...
cmake --build . --config Release --parallel
if errorlevel 1 (
    echo ERROR: Build failed
    pause
    exit /b 1
)

echo.
echo ====================================================================
echo Build completed successfully!
echo ====================================================================
echo.
echo Executable location: build\Release\benchmark.exe
echo.
echo To run the benchmark, execute:
echo   cd build
echo   Release\benchmark.exe
echo.
pause
