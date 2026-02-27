#!/bin/bash
set -e
echo "QTD build"
PRIKEY_QTD=${QTD_KEY_PATH}/ec_private_key.pem
PARTITION_SIZE=$3
echo "Partition size is $PARTITION_SIZE"
echo "Build type is $RB_BUILD_TYPE"

if [ "$QTD_ENABLE" = "yes" ] && [ "${RB_BUILD_TYPE}" != "debug" ]; then
	echo "******QTD enable*******"
        sed -i "s/\[num_sectors=[0-9]\+k\]/[num_sectors=$((($3 / 4) - 10))k]/" "${SRC_BLD_DIR}/$2.build"
	${QNX_HOST}/usr/bin/mkxfs -t qnx6fsimg ${SRC_BLD_DIR}/$2.build ${PRODUCT_IMAGE_DIR}/$2_tmp.img
	${QNX_HOST}/usr/bin/mkqfs qtd -s -vv -B 16384 -H sha256 -S ecdsa-sha256 -K ${PRIKEY_QTD} -P $3M -o ${PRODUCT_IMAGE_DIR}/$2.img ${PRODUCT_IMAGE_DIR}/$2_tmp.img
	rm -rf ${PRODUCT_IMAGE_DIR}/$2_tmp.img
else
	if [ "${RB_BUILD_TYPE}" = "debug" ]; then
		echo "******Debug mode*******"
	else
		echo "******QTD disabled*******"
	fi
		sed -i "s/\[num_sectors=[0-9]\+k\]/[num_sectors=$(($3 / 4))k]/" "${SRC_BLD_DIR}/$2.build"
	${QNX_HOST}/usr/bin/mkxfs -t qnx6fsimg ${SRC_BLD_DIR}/$2.build ${PRODUCT_IMAGE_DIR}/$2.img
fi
echo "QTD build End"