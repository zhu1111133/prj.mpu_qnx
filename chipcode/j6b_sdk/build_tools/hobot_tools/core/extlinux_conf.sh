#!/bin/bash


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

set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end

kernel_release=$(cat ${OUTPUT_BUILD_DIR}/kernel/include/config/kernel.release)

extlinux_conf $1
