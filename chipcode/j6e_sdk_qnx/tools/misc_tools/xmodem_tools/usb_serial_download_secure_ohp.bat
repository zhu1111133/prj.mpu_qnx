@echo off
setlocal enabledelayedexpansion

if "%~1" == "" (
    echo Usage: %~nx0 MCU_IMAGE_NAME
    echo Example: %~nx0 MCU_J6M_EVM_V1.0.img
    exit
)

set "mcu_img=%~1%"

echo ------------ start download hsm ------------
dfu-util -d,3652:6610 -a 0 -D "cmd_load_hsmfw_ohp"
dfu-util -d,3652:6610 -a 0 -D "hsmfw_se_ohp.pkg"
dfu-util -d,3652:6610 -a 0 -D "cmd_exit_hsmfw_ohp"
echo waiting for hsm start...
ping -n 5 127.0.0.1 >nul

echo ------------ start download sbl ------------
dfu-util -d,3652:6615 -a 0 -D "fpt.img" -R
ping -n 3 127.0.0.1 >nul
dfu-util -d,3652:6615 -a 0 -D "keyimage_ohp.img" -R
ping -n 3 127.0.0.1 >nul
dfu-util -d,3652:6615 -a 0 -D "SBL.img" -R
ping -n 3 127.0.0.1 >nul
dfu-util -d,3652:6615 -a 0 -D "hsmrca_ohp.pkg" -R
echo waiting for sbl start...
ping -n 5 127.0.0.1 >nul


echo ------------ start download spl ------------
dfu-util -d,3652:6620 -a 0 -D "spl.img" -R
echo waiting for spl start...
ping -n 3 127.0.0.1 >nul

echo ------------ start download mcu ------------
dfu-util -d,3652:6620 -a 0 -D "%mcu_img%" -R
echo waiting for mcu start...
ping -n 20 127.0.0.1 >nul

echo ------------ start download bl31 optee uboot ------------
dfu-util -d,3652:6625 -a 0 -D "acore_cfg.img"
dfu-util -d,3652:6625 -a 1 -D "bl31.img"
dfu-util -d,3652:6625 -a 2 -D "optee.img"
dfu-util -d,3652:6625 -a 3 -D "uboot.img" -R

echo ------------ download all success, start uboot... ------------

:end
endlocal
