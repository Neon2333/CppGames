@echo off
setlocal

set "SOURCE_DIR=%~dp0.."
set "BUILD_DIR=%~dp0..\build_Debug"

cmake -S "%SOURCE_DIR%" -B "%BUILD_DIR%" -G "Visual Studio 18 2026" -A x64
if errorlevel 1 (
    echo CMake configure failed.
    exit /b 1
)

cmake --build "%BUILD_DIR%" --config Debug -j 16
if errorlevel 1 (
    echo Build failed.
    exit /b 1
)

echo build complete!
exit /b 0