# This is executed by running mkqnximage --update=...


QTD_OFFSET=$1

mount -uo exec /dev/shmem
cp /system/xbin/shutdown /dev/shmem
cp /system/xbin/slay /dev/shmem
cp /system/xbin/sleep /dev/shmem
cp /system/xbin/sync /dev/shmem
cp /system/xbin/printf /dev/shmem

PATH=/dev/shmem:$PATH


sync

slay devb-virtio
while ! slay -p devb-virtio >/dev/null 2>&1; do
	sleep 0.2
done

 devb-virtio cam user=20:20 blk cache=64M,auto=partition,vnode=2000,ncache=2000,commit=low virtio smem=0xa003e00,irq=79
waitfor /dev/hd0

if [ -e boot.part ]; then
	dd bs=163840 if=boot.part of=/dev/hd0t177
	# Set the boot offset (usually done by diskimage)
	printf "\1" | dd of=/dev/hd0t177 bs=1 seek=4 count=1
fi
if [ -e system.part ]; then
	if [ -e /dev/hd0t178 ]; then
		SYSTEM_PART=/dev/hd0t178
	elif [ -e /dev/hd0t181 ]; then
		SYSTEM_PART=/dev/hd0t181
	elif [ -e /dev/hd0t185 ]; then
		SYSTEM_PART=/dev/hd0t185
	elif [ -e /dev/hd0t186 ]; then
		SYSTEM_PART=/dev/hd0t186
	fi
	dd bs=163840 if=system.part of=$SYSTEM_PART
	if [ -e system-qtd.part ]; then
		dd bs=512 if=system-qtd.part of=$SYSTEM_PART seek=$QTD_OFFSET
	fi
fi
if [ -e data.part ]; then
	dd bs=163840 if=data.part of=/dev/hd0t179
fi
dd if=diskpart.part of=/dev/hd0
/dev/shmem/sync

echo Rebooting . . .
/bin/sh -c "sleep 2; shutdown" &
exit
