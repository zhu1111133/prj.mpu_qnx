#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end

function selecte_config
{
	export UBOOT_DEFCONFIG="hobot_${HR_TARGET_PROJECT}_defconfig"

	if [ "$HR_BASE_BOARD_TYPE" = "mpc4" ]
	then
		export UBOOT_DEFCONFIG="hobot_${HR_TARGET_PROJECT}_${HR_BASE_BOARD_TYPE}_defconfig"
	else
		export UBOOT_DEFCONFIG="hobot_${HR_TARGET_PROJECT}_defconfig"
	fi

	# Drive PART_BUILD_WITH_KMS_KEYS into C preprocessor for avb_root_pub key selection
	if [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]; then
		export KCFLAGS="${KCFLAGS} -DPART_BUILD_WITH_KMS_KEYS"
	fi
	if [ "${HR_TARGET_MODE}" == "release" ]; then
		if [ "$HR_BASE_BOARD_TYPE" = "mpc4" ]
		then
			cat ${SRC_UBOOT_DIR}/configs/hobot_${HR_TARGET_PROJECT}_${HR_BASE_BOARD_TYPE}_release_defconfig > ${SRC_UBOOT_DIR}/configs/hobot_${HR_TARGET_PROJECT}_rel_tmp_defconfig
		else
			cat ${SRC_UBOOT_DIR}/configs/hobot_${HR_TARGET_PROJECT}_defconfig > ${SRC_UBOOT_DIR}/configs/hobot_${HR_TARGET_PROJECT}_rel_tmp_defconfig
		fi
		cat ${SRC_UBOOT_DIR}/configs/hobot_${HR_TARGET_PROJECT}_rel_defconfig >> ${SRC_UBOOT_DIR}/configs/hobot_${HR_TARGET_PROJECT}_rel_tmp_defconfig
		export UBOOT_DEFCONFIG="hobot_${HR_TARGET_PROJECT}_rel_tmp_defconfig"
	fi
}

function all
{
	echo "uboot defconfig: ${UBOOT_DEFCONFIG}"

	make ARCH=${ARCH_UBOOT} O=${OUT_DIR} ${UBOOT_DEFCONFIG} || {
			echo "make $config failed"
			exit 1
		}

	make O=${OUT_DIR} -j${N} || {
		echo "make failed"
		exit 1
	}
	cpfiles ${OUT_DIR}/u-boot.bin ${TARGET_DEPLOY_DIR}/uboot/
	cpfiles ${OUT_DIR}/spl/u-boot-spl.bin ${TARGET_DEPLOY_DIR}/spl/
	if [ -f ${SRC_UBOOT_DIR}/configs/hobot_${HR_TARGET_PROJECT}_rel_tmp_defconfig ];then
		rm ${SRC_UBOOT_DIR}/configs/hobot_${HR_TARGET_PROJECT}_rel_tmp_defconfig
	fi
}

function clean
{
	echo "build output path: ${OUT_DIR}"
	make O=${OUT_DIR} mrproper
	make ARCH=${ARCH_UBOOT} O=${OUT_DIR} distclean
}



cd ${SRC_UBOOT_DIR}

# export OUT_DIR
set_out_path

selecte_config

cmd=$1

if [ "$cmd" = "clean" ]
then
    echo "start to clean"
    clean
else
    # start to build
    echo "start to compile uboot:"
    all
fi
