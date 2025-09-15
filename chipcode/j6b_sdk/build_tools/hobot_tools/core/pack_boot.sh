#!/bin/bash -e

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
	pass_irq_py=${HR_TOP_DIR}/lantinhv/tools/seL4/resource-config-tool/check_all_pass_irq.py
	target_dtb=${OUTPUT_BUILD_DIR}/kernel/arch/arm64/boot/dts/hobot/hobot-j6p-matrix.dtb
	already_pass_yml=${HR_TOP_DIR}/lantinhv/buildenv/sys_config/j6p-matrix/vms/vm_group_single_linux/irq_pass_check.yml
	python3 ${pass_irq_py} ${target_dtb} ${already_pass_yml} ${OUTPUT_BUILD_DIR}/lantinhv
else
	cp -a ${SRC_DEVICE_CONFIG_DIR}/extlinux/${HR_TARGET_PROJECT}_extlinux ${DEPLOY_ROOTFS_DIR}/boot/extlinux/extlinux.conf
fi

exec 2>&1

extlinux_conf ${DEPLOY_ROOTFS_DIR}/boot/extlinux/extlinux.conf

prepare_initramfs
