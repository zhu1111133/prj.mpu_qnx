@echo off

if "%~1"=="" (
    echo No parameters were entered. Press any key to exit.
	pause
    exit /b 1
)

call :start_provision %1

:start_provision
echo start_provision: %1
call :adb_detect %1
if "%adb_found%"=="true" (
	echo "push efuse_map.bin.enc"
	adb -s %1 push .\efuse_map.bin.enc /userdata/
	echo "set debug mode"
	adb -s %1 shell provision_tool --prov-set-mode debug
	adb -s %1 shell provision_tool --get-lifecycle
	echo "prov-efusemap"
	adb -s %1 shell provision_tool --prov-efusemap /userdata/efuse_map.bin.enc
	echo "delete efuse_map.bin.enc"
	adb -s %1 shell rm /userdata/efuse_map.bin.enc
	echo "delete /data/tee/"
	adb -s %1 shell rm -rf /data/tee/*
	adb -s %1 shell sync
	ping -n 1 127.0.0.1 >nul
	echo "keep-autosense-reset"
	adb -s %1 shell provision_tool --keep-autosense-reset
	adb -s %1 shell reboot
	ping -n 10 127.0.0.1 >nul
	call :adb_detect %1
	if "%adb_found%"=="true" (
		adb -s %1 shell "rmmod hobot_vspi_debug > /dev/null 2>&1"
		adb -s %1 shell modprobe hobot_vspi
		echo "set debug mode"
		adb -s %1 shell provision_tool --prov-set-mode debug
		echo "prov-imgs"
		adb -s %1 shell provision_tool --prov-imgs
		echo "prov-finish"
		adb -s %1 shell provision_tool --prov-finish
		adb -s %1 shell provision_tool --get-lifecycle	
		echo "reboot"
		adb -s %1 shell reboot
		ping -n 10 127.0.0.1 >nul
	)
	call :adb_detect %1
	if "%adb_found%"=="true" (
		echo "get-lifecycle"
		adb -s %1 shell provision_tool --get-lifecycle	
	)
)
pause
exit

:adb_detect
echo adb_detect: %1
set curent_device=%1
set timeout_seconds=100
set remaining_seconds=%timeout_seconds%
set start_time=%time%

set adb_found=false

:check_adb
adb devices | findstr %curent_device% > nul

if %errorlevel% == 0 (
    set adb_found=true
    goto :end_script
)

timeout /t 1 > nul
set /a remaining_seconds-=1

echo Waiting for device connection, %remaining_seconds% seconds remaining...

if %remaining_seconds% equ 0 (
    echo Timeout of %timeout_seconds% seconds reached, exiting detection.
    goto :end_script
)

goto :check_adb

:end_script
if "%adb_found%"=="true" (
    echo ADB connected to device.
) else (
    echo ADB did not detect any connected device or ADB not installed correctly.
)
exit /b




