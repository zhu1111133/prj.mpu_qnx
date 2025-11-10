#!/bin/bash

#get source code
busybox_version="busybox-1.35.0"
if [ ! -d ./${busybox_version} ]; then
    ls ${busybox_version}.tar.bz2 2> /dev/null || wget https://www.busybox.net/downloads/${busybox_version}.tar.bz2
    tar -xjf ${busybox_version}.tar.bz2
fi
cd ./${busybox_version}

#chang code, rotated logs maximum number changed to 9999
sed -i 's/xatou_range(opt_b, 0, 99)/xatou_range(opt_b, 0, 9999)/g' sysklogd/syslogd.c
sed -i 's/N rotated logs to keep (default 1, max 99, 0=purge)/N rotated logs to keep (default 1, max 9999, 0=purge)/g' sysklogd/syslogd.c

#build
make -j40 ARCH=${ARCH} CROSS_COMPILE=${CROSS_COMPILE} clean
#generate syslogd.config method: make allnoconfig, make menuconfig, cp .config to syslogd.config
cp ../syslogd.config .config
make -j40 ARCH=${ARCH} CROSS_COMPILE=${CROSS_COMPILE}
cd -
echo "If you want to update syslogd, run cp ${busybox_version}/busybox syslogd && cp ${busybox_version}/.config syslogd.config"
