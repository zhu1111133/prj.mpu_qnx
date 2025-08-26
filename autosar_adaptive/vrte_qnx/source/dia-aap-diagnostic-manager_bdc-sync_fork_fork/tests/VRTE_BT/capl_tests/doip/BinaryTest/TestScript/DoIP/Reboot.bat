@ECHO OFF
plink -batch root@192.168.115.20 -pw root "uname -a" | findstr "QNX"
IF %errorlevel%==0 (
GOTO:QNX
)
ELSE (
GOTO:DEFAULT
)

:QNX
ECHO Using QNX OS
timeout /t 2
plink -batch root@192.168.115.20 -pw root "shutdown -S reboot"
EXIT \B

:DEFAULT
ECHO Using Linux system as default
timeout /t 2
plink -batch root@192.168.115.20 -pw root "reboot"
EXIT \B
