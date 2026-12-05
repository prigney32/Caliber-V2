@echo off
setlocal

echo ============================================================
echo   Calibre Master - Windows VST3 Build ^& Installer Script
echo ============================================================
echo.

where cmake >nul 2>nul
if errorlevel 1 (
    echo [ERROR] CMake was not found in PATH. Install CMake from https://cmake.org/download/
    pause
    exit /b 1
)

echo [1/3] Configuring Calibre Master (VST3 + Standalone) with CMake...
cmake -B build -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo [ERROR] CMake configuration failed. Ensure Visual Studio 2022 C++ Desktop tools are installed.
    pause
    exit /b 1
)

echo [2/3] Compiling Release VST3 plugin...
cmake --build build --config Release --parallel
if errorlevel 1 (
    echo [ERROR] Compilation failed.
    pause
    exit /b 1
)

set "VST3_SRC=build\CalibreMaster_artefacts\Release\VST3\Calibre Master.vst3"
set "VST3_DEST=%ProgramFiles%\Common Files\VST3\Calibre Master.vst3"

echo [3/3] Installing VST3 into %ProgramFiles%\Common Files\VST3\ ...
if not exist "%ProgramFiles%\Common Files\VST3" mkdir "%ProgramFiles%\Common Files\VST3" >nul 2>nul
xcopy /E /I /Y "%VST3_SRC%" "%VST3_DEST%" >nul 2>nul

if errorlevel 1 (
    echo.
    echo [NOTE] Administrator permission is needed to copy into C:\Program Files\Common Files\VST3\.
    echo Right-click this script and choose "Run as administrator", OR copy manually:
    echo   From: %CD%\%VST3_SRC%
    echo   To:   %VST3_DEST%
) else (
    echo Installed successfully to: %VST3_DEST%
)

:: Build standalone Windows .exe installer if Inno Setup 6 is installed
if exist "%ProgramFiles(x86)%\Inno Setup 6\ISCC.exe" (
    echo.
    echo Inno Setup 6 detected - building CalibreMaster-Setup.exe ...
    "%ProgramFiles(x86)%\Inno Setup 6\ISCC.exe" "installer\CalibreMasterSetup.iss"
    echo Installer ready at: dist\CalibreMaster-Setup.exe
)

echo.
echo Open Fender Studio Pro -^> Settings -^> Locations -^> VST Plug-Ins -^> Update Plug-ins.
pause
