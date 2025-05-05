@echo off
setlocal ENABLEDELAYEDEXPANSION

set CURRENT_FILE_DIR=%~dp0
set HDA=%TEMP%\%~n0_ifs.qcow2
set HDB=%TEMP%\%~n0_fs.qcow2
set SSH_HOST_PORT=2222
set MEMORY=1024
set CORE_NO=1

if not exist %HDA% copy %CURRENT_FILE_DIR%\ifs.qcow2 %HDA%
if not exist %HDB% copy %CURRENT_FILE_DIR%\fs.qcow2 %HDB%
if not defined QEMU_HOME ( echo 'QEMU_HOME' is not defined! && exit /b 1 )
set QEMU_PLATFORM=%QEMU_HOME%\qemu-system-x86_64.exe
for /F "tokens=* USEBACKQ" %%F in (`%QEMU_PLATFORM% -version ^| grep version`) do set QEMU_VERSION=%%F

echo.
echo QEMU Information:
echo =============================================================================================================
echo QEMU:         %QEMU_PLATFORM%
echo QEMU version: %QEMU_VERSION%
echo QNX Image:    QNX Neutrino 7.0.0 on x86_64 (Convert from VMware Image of qnx700.x86_64.7.0.0.SGA201703011126)
echo =============================================================================================================
echo.

cd /D %QEMU_HOME%
echo Start QEMU QNX...
start %PROCESS_NAME% qemu-system-x86_64 -m %MEMORY% -boot c -smp %CORE_NO% -hda %HDA% -hdb %HDB% -device vmxnet3,netdev=n1 -netdev user,id=n1,hostfwd=tcp::%SSH_HOST_PORT%-:22 %*