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
            cpfiles "${SRC_PATH}/mcu_kds_tools/kds_brdid_52*.img" "${PRODUCT_IMAGE_DIR}/mcu_kds"
            cpfiles "${SRC_PATH}/mcu_kds_tools/kds_brdid_54*.img" "${PRODUCT_IMAGE_DIR}/mcu_kds"
            cpfiles "${SRC_PATH}/mcu_kds_tools/kds_brdid_55*.img" "${PRODUCT_IMAGE_DIR}/mcu_kds"
            cpfiles "${SRC_PATH}/mcu_kds_tools/kds_brdid_5E*.img" "${PRODUCT_IMAGE_DIR}/mcu_kds"
            cpfiles "${SRC_PATH}/mcu_kds_tools/kds_brdid_67*.img" "${PRODUCT_IMAGE_DIR}/mcu_kds"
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
	# cpfiles ${SRC_PATH}/fastboot_tools/flash_all.sh ${PRODUCT_IMAGE_DIR}/
	if [ ! -d "${PRODUCT_IMAGE_DIR}/provision_tool" ]; then
		mkdir ${PRODUCT_IMAGE_DIR}/provision_tool
	fi
	cp ${SRC_PATH}/provision_tool/provision_tool/*.bat ${PRODUCT_IMAGE_DIR}/provision_tool/
	cp ${SRC_PATH}/provision_tool/provision_tool/dh-robotics-winusb.zip ${PRODUCT_IMAGE_DIR}/provision_tool/
	cp -rf ${SRC_PATH}/provision_tool/efusemap_parse_tool ${PRODUCT_IMAGE_DIR}/provision_tool/
	cp ${PART_CRYPT_KEY_PATH}/efuse/* ${PRODUCT_IMAGE_DIR}/provision_tool/

	cp ${SRC_PATH}/xmodem_tools/usb_serial_download_secure_${HR_BASE_BOARD_TYPE}.sh ${PRODUCT_IMAGE_DIR}/usb_serial_download_secure.sh
	cp ${SRC_PATH}/xmodem_tools/usb_serial_download_secure_ohp_${HR_BASE_BOARD_TYPE}.sh ${PRODUCT_IMAGE_DIR}/usb_serial_download_secure_ohp.sh
	cp ${SRC_PATH}/xmodem_tools/usb_serial_download_secure_ohp_hr_${HR_BASE_BOARD_TYPE}.sh ${PRODUCT_IMAGE_DIR}/usb_serial_download_secure_ohp_hr.sh
	cpfiles ${SRC_PATH}/factory_tools/gen_new_disk_img.py ${PRODUCT_IMAGE_DIR}/
	sed -i 's#recovery_img/##g' ${PRODUCT_IMAGE_DIR}/gen_new_disk_img.py
	cpfiles ${SRC_PATH}/fastboot_tools/flash_all_${HR_BASE_BOARD_TYPE}.sh ${PRODUCT_IMAGE_DIR}/
	cpfiles ${SRC_PATH}/fastboot_tools/256M_8Gwb_provision.txt ${PRODUCT_IMAGE_DIR}/

	if [ "$HR_BASE_BOARD_TYPE" = "zeekr" ]; then
		sed -i 's/j6e-gpt-midtrim.json/j6m-gpt-zeekr.json/g' ${PRODUCT_IMAGE_DIR}/gen_new_disk_img.py
		sed -i 's/j6e-gpt-midtrim_out.json/j6m-gpt-zeekr_out.json/g' ${PRODUCT_IMAGE_DIR}/gen_new_disk_img.py
		sed -i 's/j6e-gpt-midtrim-recovery.json/j6m-gpt-zeekr-recovery.json/g' ${PRODUCT_IMAGE_DIR}/gen_new_disk_img.py
		sed -i 's/j6e-gpt-midtrim-recovery_out.json/j6m-gpt-zeekr-recovery_out.json/g' ${PRODUCT_IMAGE_DIR}/gen_new_disk_img.py
	fi
	cp ${SRC_HBBIN_DIR}/hsm/${HR_TARGET_MODE}/${PART_MISC_ENC_MODE}/flash/* ${PRODUCT_IMAGE_DIR}
	cp ${SRC_HBBIN_DIR}/hsm/ohp/cmd_load_hsmfw            ${PRODUCT_IMAGE_DIR}/cmd_load_hsmfw_ohp
	cp ${SRC_HBBIN_DIR}/hsm/ohp/hsmfw_se.pkg              ${PRODUCT_IMAGE_DIR}/hsmfw_se_ohp.pkg
	cp ${SRC_HBBIN_DIR}/hsm/ohp/cmd_exit_hsmfw            ${PRODUCT_IMAGE_DIR}/cmd_exit_hsmfw_ohp
	cp ${SRC_HBBIN_DIR}/hsm/ohp/hsmrca.pkg                ${PRODUCT_IMAGE_DIR}/hsmrca_ohp.pkg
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
