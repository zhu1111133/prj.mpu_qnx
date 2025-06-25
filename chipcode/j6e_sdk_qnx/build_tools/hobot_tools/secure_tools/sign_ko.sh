#!/bin/sh

if [ "${HR_TARGET_MODE}" != "release" ];then
	echo "debug build without module sig"
	exit 0
fi

if [ ! -d "$1" -a ! -f "$1" ]; then
	echo "dir $1 not exist ."
	exit 1
fi

SIG_HASH=`cat ${OUTPUT_BUILD_DIR}/kernel/.config | grep CONFIG_MODULE_SIG_HASH | cut -d '"' -f 2`

find $1 -name "*.ko" -exec ${OUTPUT_BUILD_DIR}/kernel/scripts/sign-file ${SIG_HASH} ${KERNEL_MODULE_SIG_KEYS_NAME}.pem ${KERNEL_MODULE_SIG_KEYS_NAME}.x509 '{}' \;
