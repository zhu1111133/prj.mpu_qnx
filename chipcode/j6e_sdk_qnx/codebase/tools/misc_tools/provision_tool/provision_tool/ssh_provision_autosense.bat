@echo off
set remote_ip=%1
if "%remote_ip%"=="" exit
echo remote_ip: %remote_ip%

call :PingLoop

echo "push efuse_map.bin.enc"
scp .\efuse_map.bin.enc root@%remote_ip%:/userdata/
echo "set debug mode"
ssh root@%remote_ip% "provision_tool --prov-set-mode debug"
ssh root@%remote_ip% "provision_tool --get-lifecycle"
echo "prov-efusemap"
ssh root@%remote_ip% "provision_tool --prov-efusemap /userdata/efuse_map.bin.enc"
echo "delete efuse_map.bin.enc"
ssh root@%remote_ip% "rm /userdata/efuse_map.bin.enc"
echo "delete /data/tee/"
ssh root@%remote_ip% "rm -rf /data/tee/*"
ssh root@%remote_ip% "sync"
echo "keep-autosense-reset"
ssh root@%remote_ip% "provision_tool --keep-autosense-reset"
echo "reboot"
ssh root@%remote_ip% "reboot"

ping -n 10 127.0.0.1 >nul
call :PingLoop
ping -n 5 127.0.0.1 >nul
call :PingLoop

ssh root@%remote_ip% "rmmod hobot_vspi_debug > /dev/null 2>&1"
ssh root@%remote_ip% "modprobe hobot_vspi"
echo "set debug mode"
ssh root@%remote_ip% "provision_tool --prov-set-mode debug"
echo "prov-imgs"
ssh root@%remote_ip% "provision_tool --prov-imgs"
echo "prov-finish"
ssh root@%remote_ip% "provision_tool --prov-finish"
echo "keep-autosense-reset"
ssh root@%remote_ip% "provision_tool --keep-autosense-reset"
echo "reboot"
ssh root@%remote_ip% "reboot"

ping -n 10 127.0.0.1 >nul
call :PingLoop
ping -n 5 127.0.0.1 >nul
call :PingLoop

ssh root@%remote_ip% "provision_tool --get-lifecycle"
pause
exit

:PingLoop
ping %remote_ip% -n 1 > nul
if %errorlevel% neq 0 (
    echo waiting %remote_ip% ...
    ping -n 1 127.0.0.1 >nul
    call :PingLoop
) else (
    echo %remote_ip% ready.
)
exit /b
