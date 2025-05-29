#!/bin/bash
#
touch Makefile.dnm
BIN_PATH="$HR_TOP_DIR/install/aarch64le/bin"
SBIN_PATH="$HR_TOP_DIR/install/aarch64le/sbin"
LIB_PATH="$HR_TOP_DIR/install/aarch64le/lib"
USR_PATH="$HR_TOP_DIR/install/aarch64le/usr"
COMPILER_BIN_PATH="$HR_TOP_DIR/build_tools/Compiler/qnx800/target/qnx/aarch64le"
mkdir -p $BIN_PATH $SBIN_PATH $LIB_PATH $USR_PATH

if [ -d "$HR_TOP_DIR/build_tools/Compiler/qnx800" ]; then
     cp $QNX_TARGET/aarch64le/usr/bin/timestamp $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/bin
fi

if [ -d "$COMPILER_BIN_PATH" ]; then
    #bin
    mkdir -p $USR_PATH/bin
    mkdir -p $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/sbin/dhcpcd $SBIN_PATH
    cp $COMPILER_BIN_PATH/sbin/ifconfig $SBIN_PATH
    cp $COMPILER_BIN_PATH/sbin/io-sock $SBIN_PATH
    cp $COMPILER_BIN_PATH/sbin/io-sock.sym $SBIN_PATH
    cp $COMPILER_BIN_PATH/sbin/io-sock-diag $SBIN_PATH
    cp $COMPILER_BIN_PATH/sbin/pfctl $SBIN_PATH
    cp $COMPILER_BIN_PATH/sbin/ping $SBIN_PATH
    cp $COMPILER_BIN_PATH/sbin/route $SBIN_PATH
    cp $COMPILER_BIN_PATH/sbin/sysctl $SBIN_PATH
    cp $COMPILER_BIN_PATH/usr/sbin/ntpd $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/sbin/ntpdate $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/bin/ntpq $USR_PATH/bin
    cp $COMPILER_BIN_PATH/usr/bin/netstat $USR_PATH/bin
    cp $COMPILER_BIN_PATH/usr/bin/sockstat $USR_PATH/bin
    cp $COMPILER_BIN_PATH/usr/bin/vmstat $USR_PATH/bin
    cp $COMPILER_BIN_PATH/usr/sbin/arp $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/sbin/devctl $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/sbin/devinfo $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/sbin/fs-nfs3 $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/sbin/if_up $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/sbin/ifmcstat $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/sbin/ifwatchd $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/sbin/ip6addrctl $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/sbin/ndp $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/sbin/traceroute $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/sbin/traceroute6 $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/sbin/pci-server $SBIN_PATH
    cp $COMPILER_BIN_PATH/usr/sbin/pci-tool $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/sbin/io-usb-otg $SBIN_PATH
    cp $COMPILER_BIN_PATH/sbin/usb $SBIN_PATH
    cp $COMPILER_BIN_PATH/sbin/devc-pty $SBIN_PATH
    cp $COMPILER_BIN_PATH/usr/bin/pdebug $USR_PATH/bin
    cp $COMPILER_BIN_PATH/usr/sbin/qconn $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/sbin/sshd $USR_PATH/sbin
    cp $COMPILER_BIN_PATH/usr/bin/scp $USR_PATH/bin
    cp $COMPILER_BIN_PATH/usr/bin/ssh $USR_PATH/bin
    cp $COMPILER_BIN_PATH/usr/bin/ssh-keygen $USR_PATH/bin
    cp $COMPILER_BIN_PATH/bin/login $BIN_PATH
    cp $COMPILER_BIN_PATH/bin/su $BIN_PATH
    cp $COMPILER_BIN_PATH/usr/bin/passwd $USR_PATH/bin
    cp $COMPILER_BIN_PATH/sbin/mkdosfs $SBIN_PATH
    cp $COMPILER_BIN_PATH/sbin/fsencrypt $SBIN_PATH
    cp $COMPILER_BIN_PATH/bin/slmctl $BIN_PATH
    cp $COMPILER_BIN_PATH/usr/bin/valgrind $BIN_PATH
    cp $COMPILER_BIN_PATH/usr/bin/valgrind-di-server $BIN_PATH
    cp $COMPILER_BIN_PATH/usr/bin/valgrind-listener $BIN_PATH
    cp -r $COMPILER_BIN_PATH/usr/lib/valgrind $LIB_PATH
    cp $COMPILER_BIN_PATH/bin/setfacl $BIN_PATH
    cp $COMPILER_BIN_PATH/bin/getfacl $BIN_PATH
    cp $COMPILER_BIN_PATH/sbin/devb-ram $SBIN_PATH
    if [ "${HR_TARGET_MODE}" = "debug" ]; then
        cp $COMPILER_BIN_PATH/usr/sbin/tcpdump $USR_PATH/sbin
    fi

    #lib
    mkdir -p $LIB_PATH/dll/
    mkdir -p $LIB_PATH/dll/pci/
    mkdir -p $USR_PATH/lib/
fi

if [ -d "$HR_TOP_DIR/hardware/bsp-qnx" ]; then
    [ -d "$HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/sbin/" ] || mkdir -p $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/sbin/
    cp -r $HR_TOP_DIR/hardware/bsp-qnx/src/hardware/startup/ $HR_TOP_DIR/hardware/minsys-qnx
    cp -r $HR_TOP_DIR/hardware/minsys-qnx/startup_build.sh $HR_TOP_DIR/hardware/minsys-qnx/startup/build.sh
    cp $HR_TOP_DIR/hardware/bsp-qnx/prebuilt/aarch64le/sbin/devb-sdmmc-hobotj6x $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/sbin/
    cp $HR_TOP_DIR/hardware/bsp-qnx/prebuilt/aarch64le/sbin/devc-ser8250-dw $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/sbin/
    cp $HR_TOP_DIR/hardware/bsp-qnx/prebuilt/aarch64le/sbin/spi-dwc-hobotj6x $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/sbin/
    cp $HR_TOP_DIR/hardware/bsp-qnx/prebuilt/aarch64le/bin/wdtkick $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/bin/
    cp $HR_TOP_DIR/hardware/bsp-qnx/prebuilt/aarch64le/lib/devs-dwceqos.so $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/lib/
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/mods-fdt.so $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/lib/
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/mods-phy_fdt.so $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/lib/
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/devb-ufs $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/sbin
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/devb-ufs-hobot-j6x.so $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/lib
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/pci_hw-hobot_J6e-dvb.so $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/lib
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/ptpd2 $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/sbin
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/dma-test-mem-hot-j6 $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/sbin
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/resource_seed $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/sbin
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/libj6e-mdma.so $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/lib
    cp $HR_TOP_DIR/hardware/bsp-qnx/prebuilt/aarch64le/lib/libj6e-pdma.so $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/lib
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/devu-hcd-hobot_j6x-dwc3-xhci.so $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/lib
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/spiinfo $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/sbin
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/spixchng $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/sbin
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/smmu-cfg-j6e.so $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/lib/
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/smmu-armsmmuv3.so $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/lib/
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/hobot-j6e.smmu $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/lib/
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/libdma-j6.so $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/lib/
    cp $HR_TOP_DIR/hardware/bsp-qnx/qnx-desktop/smmuman $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/sbin/
    cp $HR_TOP_DIR/hardware/bsp-qnx/prebuilt/aarch64le/bin/wdtkick $HR_TOP_DIR/hardware/minsys-qnx/prebuilt/aarch64le/bin/
else
    echo "not bsp-qnx"
fi

cp Makefile.dnm external/glm
cp Makefile.dnm external/libdrm
cp Makefile.dnm external/selinux
cp Makefile.dnm external/vulkan_loader
cp Makefile.dnm external/wayland

cp Makefile.dnm hbre/boot-utils
cp Makefile.dnm hbre/cgroup
cp Makefile.dnm hbre/hbutils/bpu_group_ratio
cp Makefile.dnm hbre/hbutils/hrut_ipfull
cp Makefile.dnm hbre/hbutils/hrut_mac
cp Makefile.dnm hbre/hbutils/mcu_panic_dump
cp Makefile.dnm hbre/hbutils/mcu_shell
cp Makefile.dnm hbre/hbutils/pcie_tool
cp Makefile.dnm hbre/hbutils/veeprom
cp Makefile.dnm hbre/hbutils/watchdog
cp Makefile.dnm hbre/libhbpcie
cp Makefile.dnm hbre/libhbpciehl
cp Makefile.dnm hbre/libhsm-update
cp Makefile.dnm hbre/libload-hbm
cp Makefile.dnm hbre/libsystrace
cp Makefile.dnm hbre/perflock
cp Makefile.dnm hbre/stackdump

# skip bpu building
#cp Makefile.dnm hardware/bpu/

cp Makefile.dnm hardware/ide

rm -f Makefile.dnm
