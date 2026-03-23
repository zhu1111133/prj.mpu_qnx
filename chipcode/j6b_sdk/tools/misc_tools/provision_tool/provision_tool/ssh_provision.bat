@echo off
set remote_ip=%1
set provision_mode=%2
if "%remote_ip%"=="" exit
if "%provision_mode%"=="" set provision_mode="release"
echo remote_ip: %remote_ip%

if not "%provision_mode%" == "debug" (
	if not "%provision_mode%" == "release" (
		echo "invalid provision mode"
		exit
	)
)
call :PingLoop

echo "push efuse_map.bin.enc"
scp .\efuse_map.bin.enc root@%remote_ip%:/userdata/

echo "flash efuse"
ssh -o ConnectTimeout=60 -o ServerAliveInterval=2 -o ServerAliveCountMax=2 root@%remote_ip% "ksh -lc 'provision.sh %provision_mode% burn_efuse'"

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
