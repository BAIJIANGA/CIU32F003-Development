@echo off
echo Installing CIU32F003 J-Link device support...
echo.

set "JLINK_DIR=C:\Program Files\SEGGER\JLink_V928"

if not exist "%JLINK_DIR%" (
    echo ERROR: J-Link installation not found at %JLINK_DIR%
    pause
    exit /b 1
)

mkdir "%JLINK_DIR%\Devices" 2>nul

copy /Y "%~dp0JLinkDevices.xml" "%JLINK_DIR%\" >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: Failed to copy JLinkDevices.xml
    echo Please run this script as Administrator (right-click - Run as administrator^)
    pause
    exit /b 1
)

copy /Y "%~dp0CIU32F003x5.FLM" "%JLINK_DIR%\Devices\" >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: Failed to copy CIU32F003x5.FLM
    pause
    exit /b 1
)

echo.
echo Files installed successfully:
echo   %JLINK_DIR%\JLinkDevices.xml
echo   %JLINK_DIR%\Devices\CIU32F003x5.FLM
echo.
pause
