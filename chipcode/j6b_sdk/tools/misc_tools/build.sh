#!/bin/bash
#adding this print to create PR and build container.

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end
SRC_PATH=$PWD

function mk_fpt
{
	cp ${SRC_PATH}/fastboot_tools/*.sh ${PRODUCT_IMAGE_DIR}/
	cp ${ROOT_PATH}/mcubin/ppj_fvg4/intrinsic_calib.bin ${PRODUCT_IMAGE_DIR}/
	if [ ! -d "${PRODUCT_IMAGE_DIR}/provision_tool" ]; then
		mkdir ${PRODUCT_IMAGE_DIR}/provision_tool
	fi
	cp ${SRC_PATH}/provision_tool/provision_tool/*.bat ${PRODUCT_IMAGE_DIR}/provision_tool/
	cp ${SRC_PATH}/provision_tool/provision_tool/dh-robotics-winusb.zip ${PRODUCT_IMAGE_DIR}/provision_tool/
	cp -rf ${SRC_PATH}/provision_tool/efusemap_parse_tool ${PRODUCT_IMAGE_DIR}/provision_tool/
	cp ${PART_CRYPT_KEY_PATH}/efuse/* ${PRODUCT_IMAGE_DIR}/provision_tool/
}

function all
{
	mk_fpt
}

function clean
{
	if [ -e "${PRODUCT_IMAGE_DIR}/*.sh" ]; then
		rm -rf ${PRODUCT_IMAGE_DIR}/*.sh
	fi
	if [ -e "${PRODUCT_IMAGE_DIR}/intrinsic_calib.bin" ]; then
	    rm -rf ${PRODUCT_IMAGE_DIR}/intrinsic_calib.bin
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
