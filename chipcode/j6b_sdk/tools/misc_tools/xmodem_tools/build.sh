#!/bin/bash

set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end
SRC_PATH=$PWD

xmodem_dir=${TARGET_PRODUCT_DIR}/xmodem_tools/

function gen_xmodem_tools
{
    mkdir -p ${xmodem_dir}
    cp -af ${HR_TOP_DIR}/tools/misc_tools/xmodem_tools/*        ${xmodem_dir}/
    rm ${xmodem_dir}/build.sh

    evm_xmodem_dir=${xmodem_dir}/out/j6b/mpc4/
    rm -rf ${evm_xmodem_dir}/*
    mkdir -p ${evm_xmodem_dir}
    cp ${TARGET_DEPLOY_DIR}/uboot/u-boot.bin                  ${evm_xmodem_dir}
    cp ${TARGET_DEPLOY_DIR}/bl31/bl31.bin                     ${evm_xmodem_dir}
    cp ${TARGET_DEPLOY_DIR}/optee/${HR_TARGET_MODE}/tee-pager_v2.bin    ${evm_xmodem_dir}
    cp ${TARGET_DEPLOY_DIR}/spl/u-boot-spl.bin                ${evm_xmodem_dir}
    cp ${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6x-bl31.dtb      ${evm_xmodem_dir}
    cp ${TARGET_DEPLOY_DIR}/mcu/J6_MCU_ALL/*.bin              ${evm_xmodem_dir}
    cp ${TARGET_DEPLOY_DIR}/sbl/cmd_load_sbl                  ${evm_xmodem_dir}
    cp ${TARGET_DEPLOY_DIR}/sbl/sbl*                          ${evm_xmodem_dir}
    cp ${TARGET_DEPLOY_DIR}/sbl/cmd_exit                      ${evm_xmodem_dir}
    cp ${TARGET_DEPLOY_DIR}/hsm/*                             ${evm_xmodem_dir}
    cp ${PRODUCT_IMAGE_DIR}/fpt*                              ${evm_xmodem_dir}
    cp ${PRODUCT_IMAGE_DIR}/keyimage*                         ${evm_xmodem_dir}
    cp ${PRODUCT_IMAGE_DIR}/SBL.img                              ${evm_xmodem_dir}
    cp ${PRODUCT_IMAGE_DIR}/spl.img                           ${evm_xmodem_dir}
    cp ${PRODUCT_IMAGE_DIR}/MCU_J6B*                          ${evm_xmodem_dir}
    cp ${PRODUCT_IMAGE_DIR}/acore_cfg.img                     ${evm_xmodem_dir}
    cp ${PRODUCT_IMAGE_DIR}/bl31.img                          ${evm_xmodem_dir}
    cp ${PRODUCT_IMAGE_DIR}/optee.img                         ${evm_xmodem_dir}
    cp ${PRODUCT_IMAGE_DIR}/uboot.img                         ${evm_xmodem_dir}
	if [ x"${J6B}" != x"y" ];then
		cp ${TARGET_DEPLOY_DIR}/hsm/hsmrca.pkg                    ${evm_xmodem_dir}
		cp ${TARGET_DEPLOY_DIR}/hsm_ohp/hsmrca.pkg                ${evm_xmodem_dir}/hsmrca_ohp.pkg
	fi
    cp ${TARGET_DEPLOY_DIR}/hsm_ohp/cmd_load_hsmfw            ${evm_xmodem_dir}/cmd_load_hsmfw_ohp
    cp ${TARGET_DEPLOY_DIR}/hsm_ohp/hsmfw_se.pkg              ${evm_xmodem_dir}/hsmfw_se_ohp.pkg
    cp ${TARGET_DEPLOY_DIR}/hsm_ohp/cmd_exit_hsmfw            ${evm_xmodem_dir}/cmd_exit_hsmfw_ohp

    # cp hsmfw bin to product image dir for secure dfu boot
    mkdir -p ${PRODUCT_IMAGE_DIR}
    cp ${TARGET_DEPLOY_DIR}/hsm/*                             ${PRODUCT_IMAGE_DIR}
	if [ x"${J6B}" != x"y" ];then
		cp ${TARGET_DEPLOY_DIR}/hsm/hsmrca.pkg                    ${PRODUCT_IMAGE_DIR}
		cp ${TARGET_DEPLOY_DIR}/hsm_ohp/hsmrca.pkg                ${PRODUCT_IMAGE_DIR}/hsmrca_ohp.pkg
	fi
    cp ${TARGET_DEPLOY_DIR}/hsm_ohp/cmd_load_hsmfw            ${PRODUCT_IMAGE_DIR}/cmd_load_hsmfw_ohp
    cp ${TARGET_DEPLOY_DIR}/hsm_ohp/hsmfw_se.pkg              ${PRODUCT_IMAGE_DIR}/hsmfw_se_ohp.pkg
    cp ${TARGET_DEPLOY_DIR}/hsm_ohp/cmd_exit_hsmfw            ${PRODUCT_IMAGE_DIR}/cmd_exit_hsmfw_ohp
}

function all
{
	gen_xmodem_tools
}

function clean
{
	if [ -e "${xmodem_dir}" ]; then
		rm -rf ${xmodem_dir}
	fi
}

cd ${SRC_PATH}

cmd=$1
if [ "$cmd" = "clean" ]
then
    echo "start to clean xmodem tool"
    clean
else
    echo "start to make xmodem tool"
    all
fi
