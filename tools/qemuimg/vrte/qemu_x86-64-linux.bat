@echo off
setlocal
rem ----------------------------------------------------------------------
rem qemu-x86_64-linux.bat
rem usage:
rem   qemu-x86_64-linux.bat [path-to-kernel-image] [[qemu-param1] [qemu-param2] ... ]
rem ----------------------------------------------------------------------

pushd %~dp0

set Path=c:\Program Files\qemu;%Path%
set QEMU_BIN=qemu-system-x86_64 

rem linux image
if "%1"=="" (
    set BOOT_IMG=bzImage
) else (
    set BOOT_IMG=%1
)

rem DISK image
set RFS_IMG=core-image-rta-vrte-qemux86-64.ext4
set DISK_IMG_LOCAL=disk-qemu.qcow2
set DISK_IMG_LOCAL_SIZE=512M

if not exist %RFS_IMG% (
    echo Disk image %RFS_IMG% not found. 
    if not exist %DISK_IMG_LOCAL% (
        echo Creating blank image %DISK_IMG_LOCAL% with size %DISK_IMG_LOCAL_SIZE%...
        qemu-img.exe create -f qcow2 %DISK_IMG_LOCAL% %DISK_IMG_LOCAL_SIZE%
    )
    set RFS_IMG=%DISK_IMG_LOCAL%
)
echo Using disk image %RFS_IMG%. 

set VRTEFS_IMG=linux-VRTE-fs.qcow2

rem Guest CPU count
set CPU_COUNT=1
rem Guest Memory size (MB)
set MEM_SIZE=512
rem telnet port for QEMU monitor
set QEMU_MONITOR_PORT=4444

rem ------------------------------------------
rem QEMU user network settings (if no user network is used, this is obsolete)
set NETWORK=192.168.115
rem HOST TCP ports to be forwarded to VM
set HOST_SSH_PORT=2210
set HOST_QCONN_PORT=8010
set HOST_DLT_PORT=3500
set HOST_DOIP_PORT=13410
rem housekeeping IP for SSH port forwarding
set VM_IP=%NETWORK%.15
rem ------------------------------------------


%QEMU_BIN% --version
%QEMU_BIN% -m %MEM_SIZE% -smp %CPU_COUNT% ^
	-kernel %BOOT_IMG% ^
	-drive if=none,file=%RFS_IMG%,id=hda,format=raw ^
	-drive if=none,file=%VRTEFS_IMG%,id=hdb,format=qcow2 ^
	-netdev user,id=net0,net=%NETWORK%.0/24,hostfwd=tcp::%HOST_SSH_PORT%-%VM_IP%:22,hostfwd=tcp::%HOST_QCONN_PORT%-%VM_IP%:8000,hostfwd=tcp::%HOST_DLT_PORT%-%VM_IP%:3490,hostfwd=tcp::%HOST_DOIP_PORT%-%VM_IP%:13400 ^
	-device virtio-net,mac=52:54:00:12:34:72,netdev=net0 ^
	-device ide-hd,bus=ide.0,drive=hda ^
	-device ide-hd,bus=ide.1,drive=hdb ^
	-append "root=/dev/sda console=ttyS0" ^
	-nographic ^
	-monitor telnet:127.0.0.1:%QEMU_MONITOR_PORT%,server,nowait ^
	-global virtio-mmio.force-legacy=false ^
	-vga none ^
	%2 %3 %4 %5 %6 %7 %8 %9

rem	-nographic 
rem	-no-reboot 

rem To add Hyper-V acceleration:
rem -accel whpx
popd
