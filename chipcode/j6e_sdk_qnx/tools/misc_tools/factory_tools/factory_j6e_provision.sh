#!/bin/bash
set -ex

function help() {
    echo "USAGE: $1 <dtb file name> <secure/nonsecure>"
    echo "   dtb file name: shoule in img_packages/factory/"
    echo "   secure/nonsecure: secure or nonsecure, default is secure"
    exit 0
}

function check_file()
{
    if [ ! -d "${TOP_DIR}/xmodem_tools/" ]; then
        echo "ERROR: xmodem_tools not exist, exit!"
        exit 1
    fi
    if [ ! -d "${TOP_DIR}/img_packages/factory/" ]; then
        echo "ERROR: img_packages/factory/ not exist, exit!"
        exit 1
    fi
    if [ ! -f "${TOP_DIR}/img_packages/factory/${dtb_file}" ]; then
        echo "ERROR: dtb file ${TOP_DIR}/img_packages/factory/${dtb_file} not exist, exit!"
        exit 1
    fi
    if [ ! -f "${TOP_DIR}/img_packages/factory/factory_rootfs.cpio.gz" ]; then
        echo "ERROR: ${TOP_DIR}/img_packages/factory/factory_rootfs.cpio.gz not exist, exit!"
        exit 1
    fi
    ls ${TOP_DIR}/img_packages/factory/vmlinuz* || {
        echo "ERROR: ${TOP_DIR}/img_packages/factory/vmlinuz* not exist, exit!"
        exit 1
    }
}

function dfu_boot_uboot()
{
	cd ${TOP_DIR}/img_packages/
    #secure
    echo ${bootmode} | grep -w secure && bash ./usb_serial_download_secure.sh ../img_packages/
    #nonsecure
    echo ${bootmode} | grep -w nonsecure && bash ./usb_serial_download.sh
    sleep 2
}

function dfu_boot_kernel_and_config()
{
    cd ${TOP_DIR}/img_packages/factory/
    fastboot oem interface:ram
    fastboot flash 0xAb000000 ${dtb_file}
    fastboot flash 0x98000000 factory_rootfs.cpio.gz
    fastboot flash 0x90000000 vmlinuz*
    fastboot boot ${dtb_file}

    # wait config end
    echo "wait kernel config end ..."
    local loop=0
	local loop_max=300
    while true; do
        if [ "$((++loop))" -ge "${loop_max}" ]; then
            echo "ERROR: wait kernel config end timeout 300s, exit!"
			exit 1;
		fi
        dfu-util -l | grep "Device Firemware Upgrade" && break
        sleep 1
    done
    sleep 2
}

function usb_fastboot()
{
    cd ${TOP_DIR}/img_packages/
	./flash_all.sh -m disk
    sleep 2
}


if [ -z "$1" ] || [ "$1" == "help" ]; then
    help "$0"
fi

TOP_DIR=$(pwd)/../../
dtb_file="$1"
# dtb_file="hobot-j6e-matrix-sipA.dtb"
if [ -z "$2" ]; then
    bootmode="secure"
else
    bootmode="$2"
fi

check_file
dfu_boot_uboot
dfu_boot_kernel_and_config
dfu_boot_uboot
usb_fastboot
