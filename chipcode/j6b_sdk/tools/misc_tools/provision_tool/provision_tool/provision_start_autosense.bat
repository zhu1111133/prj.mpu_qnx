@echo off
 
setlocal enabledelayedexpansion
set "lineIndex=0"
for /f "skip=1 tokens=1,1*" %%a in ('adb devices') do (
    if not "%%a"=="" (
        set /a lineIndex+=1
        set "line[!lineIndex!]=%%a"
    )
)
for /l %%i in (1,1,%lineIndex%) do (
    echo !line[%%i]!
    start "" cmd /c usb_provision_autosense.bat "!line[%%i]!"
)
endlocal
pause
exit
