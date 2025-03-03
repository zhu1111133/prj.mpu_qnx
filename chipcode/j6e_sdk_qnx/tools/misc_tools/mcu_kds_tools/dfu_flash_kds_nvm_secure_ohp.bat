@echo off
setlocal enabledelayedexpansion
set current_dir=%~dp0

echo ------------ start download hsm ------------
dfu-util -d,3652:6610 -a 0 -D ".\cmd_load_hsmfw_ohp"
dfu-util -d,3652:6610 -a 0 -D ".\hsmfw_se_ohp.pkg"
dfu-util -d,3652:6610 -a 0 -D ".\cmd_exit_hsmfw_ohp"
echo waiting for hsm start...
ping -n 5 127.0.0.1 >nul

echo ------------ start download sbl ------------
dfu-util -d,3652:6615 -a 0 -D ".\fpt.img" -R
ping -n 3 127.0.0.1 >nul
dfu-util -d,3652:6615 -a 0 -D ".\keyimage_ohp.img" -R
ping -n 3 127.0.0.1 >nul
dfu-util -d,3652:6615 -a 0 -D ".\SBL.img" -R
ping -n 3 127.0.0.1 >nul
dfu-util -d,3652:6615 -a 0 -D ".\hsmrca_ohp.pkg" -R
echo waiting for sbl start...
ping -n 5 127.0.0.1 >nul

:SELECT_OPTION
echo Please select one option:
echo 1. Flash KDS
echo 2. Clear NVM
echo 3. Exit
set /p option=
echo .

if %option% == 1 (
    goto FLASH_KDS
)
if %option% == 2 (
    goto CLEAR_NVM
)
if %option% == 3 (
    echo -------------- exit dfu flash, please reboot your board. --------------
    goto end
)
echo invalid option !!!!
echo .
goto SELECT_OPTION

:FLASH_KDS
echo flash kds block would change the board id. please enter yes to continue, and other words to back.
set /p permit=

if %permit% equ yes (
echo please input KDS image file that matches your board: kds_xxxx.img
set /p kds_img=

echo ------------ start download kds ------------
:: DFU download kds image
dfu-util -d,3652:6620 -a 3 -D "!kds_img!"
echo -------------- download success --------------
)

goto SELECT_OPTION

:CLEAR_NVM
echo are you sure to clear all nvm data? please enter yes to continue, and other words to back.
set /p permit=

if %permit% equ yes (
echo -------------- start clear nvm --------------
:: DFU clear nvm image
dfu-util -d,3652:6620 -a 4 -D ".\nvm_default.img"
echo -------------- download success --------------
)

goto SELECT_OPTION

:end
pause
endlocal