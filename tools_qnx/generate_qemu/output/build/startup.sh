#!/bin/sh

. /proc/boot/build/options

# By default set umask so that services don't accidentally create group/world writable files.
umask 022


echo "---> Starting slogger2"
 slogger2 -U 21:21
waitfor /dev/slog

 devc-serpl011 -e -F 0x9000000,33

on  -d -t /dev/ser1 ksh -l

echo "---> Starting PCI Services"



echo "---> Starting fsevmgr"
 fsevmgr

echo "---> Starting devb"
  devb-virtio cam user=20:20 blk cache=64M,auto=partition,vnode=2000,ncache=2000,commit=low virtio smem=0xa003e00,irq=79
waitfor /dev/hd0

echo "---> Mounting file systems"
mount_fs.sh

#To support proper operation of input capture via io-hid, devc-con-hid should be used instead

 random -U 22:22 -s /data/var/random/rnd-seed  -l devr-virtio.so:mem=0xa003800
waitfor /dev/random
 pipe -U 24:24
waitfor /dev/pipe
 devc-pty -U 37:37
 dumper -U 30:30 -d /data/var/dumper

echo "---> Starting Networking"
setconf _CS_HOSTNAME MPC4
 io-sock -m phy -m pci -m usb -m fdt -d vtnet_mmio 
start_net.sh

echo "---> Starting sshd"
if [ ! -f /data/var/ssh/ssh_host_rsa_key ]; then
    ssh-keygen -q -t rsa -N '' -f /data/var/ssh/ssh_host_rsa_key
    chown 0:0 /data/var/ssh/ssh_host_rsa_key*
fi
if [ ! -f /data/var/ssh/ssh_host_ed25519_key ]; then
    ssh-keygen -q -t ed25519 -N '' -f /data/var/ssh/ssh_host_ed25519_key
    chown 0:0 /data/var/ssh/ssh_host_ed25519_key*
fi
 /system/bin/sshd -f /system/etc/ssh/sshd_config

 qconn &

echo "---> Starting misc"
 mqueue


# Execute the post startup script.  This is a separate script to allow for common behavior of
# both slm and script based startup.
 /proc/boot/post_startup.sh
