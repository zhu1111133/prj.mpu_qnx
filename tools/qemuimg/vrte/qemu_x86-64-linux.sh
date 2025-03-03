#!/bin/bash

QEMU_BIN=qemu-system-x86_64 

BOOT_IMG=bzImage

RFS_IMG=core-image-rta-vrte-qemux86-64.ext4
DISK_IMG_LOCAL=disk-qemu.qcow2
DISK_IMG_LOCAL_SIZE=512M

echo "Using disk image $RFS_IMG" 

VRTEFS_IMG=linux-VRTE-fs.qcow2

echo "Guest CPU count"
CPU_COUNT=1
echo "Guest Memory size (MB)"
MEM_SIZE=512
echo "telnet port for QEMU monitor"
QEMU_MONITOR_PORT=4444

echo "------------------------------------------"
echo "QEMU user network settings (if no user network is used, this is obsolete)"
NETWORK=192.168.115
echo "HOST TCP ports to be forwarded to VM"
HOST_SSH_PORT=2210
HOST_QCONN_PORT=8010
HOST_DLT_PORT=3500
HOST_DOIP_PORT=13410
echo "housekeeping IP for SSH port forwarding"
VM_IP=$NETWORK.15
echo "------------------------------------------"


$QEMU_BIN --version
$QEMU_BIN -m $MEM_SIZE -smp $CPU_COUNT \
	-kernel $BOOT_IMG \
	-drive if=none,file=$RFS_IMG,id=hda,format=raw \
	-drive if=none,file=$VRTEFS_IMG,id=hdb,format=qcow2 \
	-netdev user,id=net0,net=$NETWORK.0/24,hostfwd=tcp::$HOST_SSH_PORT-$VM_IP:22,hostfwd=tcp::$HOST_QCONN_PORT-$VM_IP:8000,hostfwd=tcp::$HOST_DLT_PORT-$VM_IP:3490,hostfwd=tcp::$HOST_DOIP_PORT-$VM_IP:13400 \
	-device virtio-net,mac=52:54:00:12:34:72,netdev=net0 \
	-device ide-hd,bus=ide.0,drive=hda \
	-device ide-hd,bus=ide.1,drive=hdb \
	-append "root=/dev/sda console=ttyS0" \
	-nographic \
	-monitor telnet:127.0.0.1:$QEMU_MONITOR_PORT,server,nowait \
	-global virtio-mmio.force-legacy=false \
	-vga none
