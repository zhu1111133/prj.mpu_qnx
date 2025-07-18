#!/bin/bash -e
exec 2>&1

function extlinux_conf()
{
    local conf=$1
    eval "sed -i 's/KERNEL_IMAGE/vmlinuz-${kernel_release}/' $conf"
    eval "sed -i 's/CHIP/${HR_TARGET_PROJECT}/' $conf"
    if [ -n "$HR_SUB_BOARD_TYPE" ]; then
        eval "sed -i 's/BASE/${HR_BASE_BOARD_TYPE}-${HR_SUB_BOARD_TYPE}/' $conf"
    else
        eval "sed -i 's/BASE/${HR_BASE_BOARD_TYPE}/' $conf"
    fi
    eval "sed -i 's/UBUNTU_RAMDISK/initrd.img-${kernel_release}/' $conf"
}

function prepare_initramfs()
{
    gen_${ROOTFS_NAME}_rootfs.sh deb_config
    gen_${ROOTFS_NAME}_rootfs.sh deb_install ${PRODUCT_DEB_DIR}/runtime-pkg/
    gen_${ROOTFS_NAME}_rootfs.sh mk_normal_initramfs  ${SRC_ROOTFS_CONFIG_DIR}/normal_ramfs_recipe_extern.json
}

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end

kernel_release=$(cat ${OUTPUT_BUILD_DIR}/kernel/include/config/kernel.release)

mkdir -p ${DEPLOY_ROOTFS_DIR}/boot/extlinux/

if [ x"${HB_PKG_LANTINHV}" == x"y" ]; then
	cp -a ${SRC_DEVICE_CONFIG_DIR}/extlinux/${HR_TARGET_PROJECT}_extlinux_lantin ${DEPLOY_ROOTFS_DIR}/boot/extlinux/extlinux.conf
else
	cp -a ${SRC_DEVICE_CONFIG_DIR}/extlinux/${HR_TARGET_PROJECT}_extlinux ${DEPLOY_ROOTFS_DIR}/boot/extlinux/extlinux.conf
fi
extlinux_conf ${DEPLOY_ROOTFS_DIR}/boot/extlinux/extlinux.conf

prepare_initramfs
