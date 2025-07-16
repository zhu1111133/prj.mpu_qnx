#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end  $ENV{OUTPUT_HBROOTFS_DIR}
SRC_PATH=${HR_TOP_DIR}/../../system/security/platform/recovery/signature_verify/to_ifs_recovery
function all
{
	cpfiles ${SRC_PATH}/lib/qnx_aarch64/libRSAPSSVerification.so ${HR_TOP_DIR}/install/aarch64le/lib
	cpfiles ${SRC_PATH}/bin/qnx_aarch64/Recover_tool_verify ${HR_TOP_DIR}/install/aarch64le/bin
	cpfiles ${SRC_PATH}/bin/qnx_aarch64/signature_verify_test_client ${HR_TOP_DIR}/install/aarch64le/bin
	if [ "$HR_BASE_BOARD_TYPE" = "dongfeng" ]; then
		cpfiles ${SRC_PATH}/etc/dongfeng/bosch_secure_flash.pem ${HR_TOP_DIR}/install/etc
	elif [ "$HR_BASE_BOARD_TYPE" = "lynkco" ]; then
		cpfiles ${SRC_PATH}/etc/zeekr/bosch_secure_flash.pem ${HR_TOP_DIR}/install/etc
	elif [ "$HR_BASE_BOARD_TYPE" = "zeekr" ]; then
		cpfiles ${SRC_PATH}/etc/zeekr/bosch_secure_flash.pem ${HR_TOP_DIR}/install/etc
	else
		cpfiles ${SRC_PATH}/etc/jetour/bosch_secure_flash.pem ${HR_TOP_DIR}/install/etc
	fi
}

function clean
{
	if [ -e "${HR_TOP_DIR}/install/aarch64le/lib/libRSAPSSVerification.so" ]; then
		rm -rf ${HR_TOP_DIR}/install/aarch64le/lib/libRSAPSSVerification.so
	fi
	if [ -e "${HR_TOP_DIR}/install/aarch64le/bin/Recover_tool_verify" ]; then
		rm -rf ${HR_TOP_DIR}/install/aarch64le/bin/Recover_tool_verify
	fi
	if [ -e "${HR_TOP_DIR}/install/aarch64le/bin/signature_verify_test_client" ]; then
		rm -rf ${HR_TOP_DIR}/install/aarch64le/bin/signature_verify_test_client
	fi
	if [ -e "${HR_TOP_DIR}/install/etc/bosch_secure_flash.pem" ]; then
		rm -rf ${HR_TOP_DIR}/install/etc/bosch_secure_flash.pem
	fi
}

cd ${SRC_PATH}

cmd=$1

if [ "$cmd" = "clean" ]
then
    echo "start to clean"
    clean
else
    # start to build
    echo "start to make sig_r:"
    all
fi
