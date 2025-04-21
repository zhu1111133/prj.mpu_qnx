#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end
SRC_PATH=$PWD

function mk_kds
{
        if [ ! -d "${PRODUCT_IMAGE_DIR}/mcu_kds" ];then
                mkdir ${PRODUCT_IMAGE_DIR}/mcu_kds
        fi
        if [ "$HR_BASE_BOARD_TYPE" = "zeekr" ]; then
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_52.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_54.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_52_kms.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_54_kms.img ${PRODUCT_IMAGE_DIR}/mcu_kds
        else
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_00.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_44.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_45.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_46.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_47.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_4C.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_4D.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_4E.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_4F.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_00_kms.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_44_kms.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_45_kms.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_46_kms.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_47_kms.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_4C_kms.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_4D_kms.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_4E_kms.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_4F_kms.img ${PRODUCT_IMAGE_DIR}/mcu_kds
            cpfiles ${SRC_PATH}/mcu_kds_tools/kds_brdid_53_kms.img ${PRODUCT_IMAGE_DIR}/mcu_kds
        fi
        cpfiles ${SRC_PATH}/mcu_kds_tools/dfu_flash_disk_secure.bat ${PRODUCT_IMAGE_DIR}/mcu_kds
        cpfiles ${SRC_PATH}/mcu_kds_tools/dfu_flash_kds_nvm_secure.bat ${PRODUCT_IMAGE_DIR}/mcu_kds
        cpfiles ${SRC_PATH}/mcu_kds_tools/dfu_flash_disk_secure.sh ${PRODUCT_IMAGE_DIR}/mcu_kds
        cpfiles ${SRC_PATH}/mcu_kds_tools/dfu_flash_kds_nvm_secure.sh ${PRODUCT_IMAGE_DIR}/mcu_kds
        cpfiles ${SRC_PATH}/mcu_kds_tools/dfu_flash_disk_secure_ohp.bat ${PRODUCT_IMAGE_DIR}/mcu_kds
        cpfiles ${SRC_PATH}/mcu_kds_tools/dfu_flash_kds_nvm_secure_ohp.bat ${PRODUCT_IMAGE_DIR}/mcu_kds
        cpfiles ${SRC_PATH}/mcu_kds_tools/dfu_flash_disk_secure_ohp.sh ${PRODUCT_IMAGE_DIR}/mcu_kds
        cpfiles ${SRC_PATH}/mcu_kds_tools/dfu_flash_kds_nvm_secure_ohp.sh ${PRODUCT_IMAGE_DIR}/mcu_kds
        cpfiles ${SRC_PATH}/mcu_kds_tools/nvm_default.img ${PRODUCT_IMAGE_DIR}/mcu_kds
}

function mk_fpt
{
	cpfiles ${SRC_PATH}/fastboot_tools/flash_all.sh ${PRODUCT_IMAGE_DIR}/
	cp ${SRC_PATH}/fastboot_tools/flash_all_midtrim.sh ${PRODUCT_IMAGE_DIR}/
	if [ ! -d "${PRODUCT_IMAGE_DIR}/provision_tool" ]; then
		mkdir ${PRODUCT_IMAGE_DIR}/provision_tool
	fi
	cp ${SRC_PATH}/provision_tool/provision_tool/*.bat ${PRODUCT_IMAGE_DIR}/provision_tool/
	cp ${SRC_PATH}/provision_tool/provision_tool/dh-robotics-winusb.zip ${PRODUCT_IMAGE_DIR}/provision_tool/
	cp -rf ${SRC_PATH}/provision_tool/efusemap_parse_tool ${PRODUCT_IMAGE_DIR}/provision_tool/
    if [ "$HR_BASE_BOARD_TYPE" = "zeekr" ]; then
	    cp ${SRC_PATH}/xmodem_tools/usb_serial_download_secure_zeekr.sh ${PRODUCT_IMAGE_DIR}/usb_serial_download_secure.sh
        cp ${SRC_PATH}/xmodem_tools/usb_serial_download_secure_ohp_zeekr.sh ${PRODUCT_IMAGE_DIR}/usb_serial_download_secure_ohp.sh
    else
	    cp ${SRC_PATH}/xmodem_tools/usb_serial_download_secure.sh ${PRODUCT_IMAGE_DIR}/
        cp ${SRC_PATH}/xmodem_tools/usb_serial_download_secure_ohp.sh ${PRODUCT_IMAGE_DIR}/
    fi
}

function all
{
	mk_fpt
	mk_kds
}

function clean
{
	if [ -e "${PRODUCT_IMAGE_DIR}/flash_all.sh" ]; then
		rm -rf ${PRODUCT_IMAGE_DIR}/flash_all.sh
	fi
}

cd ${SRC_PATH}

# export OUT_DIR
set_out_path

cmd=$1

if [ "$cmd" = "clean" ]
then
    echo "start to clean"
    clean
else
    # start to build
    echo "start to make hbbin:"
    all
fi
