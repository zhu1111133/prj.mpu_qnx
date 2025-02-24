@echo off
setlocal enabledelayedexpansion
set current_dir=%~dp0

goto FLASH_WHOLE_NOR_FLASH_SECURE

:FLASH_WHOLE_NOR_FLASH_SECURE
echo please input disk image file: flash_disk_xxxx.img
set /p disk_img=

echo ------------ start download hsm ------------
dfu-util -d,3652:6610 -a 0 -D ".\cmd_load_hsmfw"
dfu-util -d,3652:6610 -a 0 -D ".\hsmfw_se.pkg"
dfu-util -d,3652:6610 -a 0 -D ".\cmd_exit_hsmfw"
echo waiting for hsm start...
ping -n 5 127.0.0.1 >nul

echo ------------ start download sbl ------------
dfu-util -d,3652:6615 -a 0 -D ".\fpt.img" -R
ping -n 3 127.0.0.1 >nul
dfu-util -d,3652:6615 -a 0 -D ".\keyimage.img" -R
ping -n 3 127.0.0.1 >nul
dfu-util -d,3652:6615 -a 0 -D ".\SBL.img" -R
ping -n 3 127.0.0.1 >nul
dfu-util -d,3652:6615 -a 0 -D ".\hsmrca.pkg" -R
echo waiting for sbl start...
ping -n 5 127.0.0.1 >nul

echo ------------ start download disk ------------
:: DFU download disk image
dfu-util -d,3652:6620 -a 1 -D "%disk_img%"
echo -------------- download success, please reboot your board. --------------

goto end

:end
pause
endlocal