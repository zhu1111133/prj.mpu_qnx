#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end

OPTEE_PLATFORM=hobot
OPTEE_FLAVOR=${HR_TARGET_PROJECT}
TA_DEVKIT_TARGET_DIR=""
TEE_CRYPTO_ENABLE=true

export CUR_DEVKIT_DIR=$PWD/external/hobot_tee_devkit
export DEPLOY_OPTEE_DIR=${TARGET_DEPLOY_DIR}/optee/${HR_TARGET_MODE}

if [ x"${USE_MINI_HSM}" != "xtrue" ]; then
	all_ta=("aead" "akcipher" "hb_secure_save" "hb_secure_storage" "kpp" "md" "skcipher" "pkcs11")
else
	all_ta=("hb_secure_storage")
fi

function build
{
	echo "optee platform: ${OPTEE_PLATFORM}-${OPTEE_FLAVOR}"
	N=$(cat /proc/cpuinfo |grep 'processor'|wc -l)
	
	#for recovery
	make -j${N} CROSS_COMPILE_ta_arm64=${CROSS_COMPILE} \
		PLATFORM=${OPTEE_PLATFORM} \
		PLATFORM_FLAVOR=${OPTEE_FLAVOR} \
		ARCH=arm USE_MINI_HSM=${USE_MINI_HSM} TEE_CRYPTO_ENABLE=${TEE_CRYPTO_ENABLE} \
		O=${OUT_DIR} DEBUG=0 || {
			echo "make ${OPTEE_PLATFORM}-${OPTEE_FLAVOR} failed"
			exit 1
		}
	cpfiles ${OUT_DIR}/core/tee-pager_v2.bin ${TARGET_DEPLOY_DIR}/optee/release/
	
	if [ "${HR_TARGET_MODE}" = "debug" ]; then
		make -j${N} CROSS_COMPILE_ta_arm64=${CROSS_COMPILE} \
		PLATFORM=${OPTEE_PLATFORM} \
		PLATFORM_FLAVOR=${OPTEE_FLAVOR} \
		ARCH=arm USE_MINI_HSM=${USE_MINI_HSM} TEE_CRYPTO_ENABLE=${TEE_CRYPTO_ENABLE} \
		O=${OUT_DIR} DEBUG=1 || {
			echo "make ${OPTEE_PLATFORM}-${OPTEE_FLAVOR} failed"
			exit 1
		}
	cpfiles ${OUT_DIR}/core/tee-pager_v2.bin ${TARGET_DEPLOY_DIR}/optee/debug/
	fi
}

function TA
{
	if [[ "$CC_VER_STR" != "qnx" ]]; then
		mkdir -p ${DEPLOY_BASESYS_DIR}/lib/optee_armtz
	fi
	mkdir -p ${TARGET_DEPLOY_DIR}/optee/${HR_TARGET_MODE}/ta
	for ta_folder in "${all_ta[@]}"; do
		if [ -d "${OUT_DIR}/ta/$ta_folder" ]; then
			if [[ "$CC_VER_STR" != "qnx" ]]; then
				cpfiles "${OUT_DIR}/ta/$ta_folder"/*.ta ${DEPLOY_BASESYS_DIR}/lib/optee_armtz/
			else
				cpfiles "${OUT_DIR}/ta/$ta_folder"/*.ta ${HR_TOP_DIR}/install/aarch64le/lib/optee_armtz/
			fi
			echo "${OUT_DIR}/ta/$ta_folder"
			cpfiles "${OUT_DIR}/ta/$ta_folder"/ ${TARGET_DEPLOY_DIR}/optee/${HR_TARGET_MODE}/ta/
		else
			echo "ta $ta_folder does not exist."
			exit 1
		fi
	done
}

if [ x"$TARGET_PRODUCT_DIR" != x"" ]; then
	TA_DEVKIT_TARGET_DIR="$TARGET_PRODUCT_DIR/"
else
	TA_DEVKIT_TARGET_DIR="$(dirname "$(readlink -f "$0")")/"
fi

function ta_dev_kit
{
	cpfiles ${CUR_DEVKIT_DIR} ${DEPLOY_OPTEE_DIR}
	cpfiles ${OUT_DIR}/export-ta_arm64 ${DEPLOY_OPTEE_DIR}/hobot_tee_devkit
	#rm ${TARGET_DEPLOY_DIR}/optee/${HR_TARGET_MODE}/hobot_tee_devkit/export-ta_arm64/host_include/conf.h
	#sed -i '/ta-dev-kit-dir\$(sm) := \$(ta-dev-kit-dir)/a include \$(ta-dev-kit-dir)/host_include/conf.mk' "${devkit_DIR}/export-ta_arm64/mk/ta_dev_kit.mk"
	if command -v 7z &> /dev/null; then
		TA_DEVKIT_TARGET="$DEPLOY_OPTEE_DIR/hobot_tee_devkit.7z"
		rm -f ${TA_DEVKIT_TARGET}
		7z a $TA_DEVKIT_TARGET ${DEPLOY_OPTEE_DIR}/hobot_tee_devkit/*
	elif command -v tar &> /dev/null; then
		TA_DEVKIT_TARGET="$DEPLOY_OPTEE_DIR/hobot_tee_devkit.tar.gz"
		rm -f ${TA_DEVKIT_TARGET}
		tar -czvf $TA_DEVKIT_TARGET ${DEPLOY_OPTEE_DIR}/hobot_tee_devkit/*
	else
		echo "7z and tar command not found!"
		exit 1
	fi
	cp $TA_DEVKIT_TARGET $TA_DEVKIT_TARGET_DIR
}

function all
{
	build
	TA
	ta_dev_kit
}

function clean
{
	echo "clean output path: ${OUT_DIR}"
	make ARCH=arm  PLATFORM=${OPTEE_PLATFORM}  PLATFORM_FLAVOR=${OPTEE_FLAVOR}  O=${OUT_DIR} clean
	echo ${DEPLOY_OPTEE_DIR} $TA_DEVKIT_TARGET_DIR/$TA_DEVKIT_TARGET
	rm -rf ${TARGET_DEPLOY_DIR}/optee/${HR_TARGET_MODE}/
}

cd ${SRC_OPTEE_DIR}
# export OUT_DIR
set_out_path
cmd=$1

if [ -f "${PART_CRYPT_KEY_PATH}/optee/default_ta.pem" ];then
	cp ${PART_CRYPT_KEY_PATH}/optee/default_ta.pem $PWD/keys/default_ta.pem
fi

if [ "$cmd" = "clean" ]
then
	clean
else
	# start to build
	echo "start to compile optee:"
	all
fi
