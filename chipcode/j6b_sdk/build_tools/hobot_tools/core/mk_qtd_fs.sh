#!/bin/bash
set -e
echo "QTD build"
PRIKEY_QTD=${QTD_KEY_PATH}/ec_private_key.pem
SCRIPT_PATH="${ROOT_PROJECT_PATH}/system/security/kms/script/kms_sign_qtd.sh"
echo "$2"

if [ "$RB_BUILD_TYPE" == "release" ]; then
	echo "Build type is release: forcing QTD enabled"
	QTD_ENABLE="yes"
elif [ "$RB_BUILD_TYPE" == "debug" ]; then
	echo "Build type is debug: forcing QTD disabled"
	QTD_ENABLE="no"
else
	echo "Warning: BUILD_TYPE='${RB_BUILD_TYPE}' is unrecognised, falling back to QTD_ENABLE='${QTD_ENABLE}'"
fi

if [ "$QTD_ENABLE" == "yes" ]; then
	echo "******QTD enable*******"
	if [ "$2" == "system" ]; then
        sed -i "s/\[num_sectors=[0-9]\+k\]/[num_sectors=$((($3 / 4) - 10))k]/" "${SRC_BLD_DIR}/$2.build"
	${QNX_HOST}/usr/bin/mkxfs -t qnx6fsimg ${SRC_BLD_DIR}/$2.build ${PRODUCT_IMAGE_DIR}/$2_tmp.img

	if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
		${QNX_HOST}/usr/bin/mkqfs qtd -s -vv -B 16384 -H sha256 -S ecdsa-sha256 -Z "${SCRIPT_PATH} --in <hashfile> --out <sigfile>" -P $3M -o ${PRODUCT_IMAGE_DIR}/$2.img ${PRODUCT_IMAGE_DIR}/$2_tmp.img
	else
		${QNX_HOST}/usr/bin/mkqfs qtd -s -vv -B 16384 -H sha256 -S ecdsa-sha256 -K ${PRIKEY_QTD} -P $3M -o ${PRODUCT_IMAGE_DIR}/$2.img ${PRODUCT_IMAGE_DIR}/$2_tmp.img
	fi
	elif [ "$2" == "basesystem" ]; then
		sed -i "s/\[num_sectors=[0-9]\+k\]/[num_sectors=$((($3 / 4) - 2))k]/" "${SRC_BLD_DIR}/$2.build"
	${QNX_HOST}/usr/bin/mkqnx6fsimg ${SRC_BLD_DIR}/$2.build $1 ${PRODUCT_IMAGE_DIR}/$2_tmp.img
	if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
		${QNX_HOST}/usr/bin/mkqfs qtd -s -vv -B 16384 -H sha256 -S ecdsa-sha256 -Z "${SCRIPT_PATH} --in <hashfile> --out <sigfile>" -P $3M -o ${PRODUCT_IMAGE_DIR}/$2.img ${PRODUCT_IMAGE_DIR}/$2_tmp.img
	else
		${QNX_HOST}/usr/bin/mkqfs qtd -s -vv -B 16384 -H sha256 -S ecdsa-sha256 -K ${PRIKEY_QTD} -P $3M -o ${PRODUCT_IMAGE_DIR}/$2.img ${PRODUCT_IMAGE_DIR}/$2_tmp.img
	fi
	else 
		sed -i "s/\[num_sectors=[0-9]\+k\]/[num_sectors=$((($3 / 4) - 10))k]/" "${SRC_BLD_DIR}/$2.build"
	${QNX_HOST}/usr/bin/mkqnx6fsimg ${SRC_BLD_DIR}/$2.build $1 ${PRODUCT_IMAGE_DIR}/$2_tmp.img
	if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
		${QNX_HOST}/usr/bin/mkqfs qtd -s -vv -B 16384 -H sha256 -S ecdsa-sha256 -Z "${SCRIPT_PATH} --in <hashfile> --out <sigfile>" -P $3M -o ${PRODUCT_IMAGE_DIR}/$2.img ${PRODUCT_IMAGE_DIR}/$2_tmp.img
	else
		${QNX_HOST}/usr/bin/mkqfs qtd -s -vv -B 16384 -H sha256 -S ecdsa-sha256 -K ${PRIKEY_QTD} -P $3M -o ${PRODUCT_IMAGE_DIR}/$2.img ${PRODUCT_IMAGE_DIR}/$2_tmp.img
	fi
	fi
	rm -rf ${PRODUCT_IMAGE_DIR}/$2_tmp.img
else
	echo "******QTD disabled*******"
	if [ "$2" == "system" ]; then
			sed -i "s/\[num_sectors=[0-9]\+k\]/[num_sectors=$(($3 / 4))k]/" "${SRC_BLD_DIR}/$2.build"
		${QNX_HOST}/usr/bin/mkxfs -t qnx6fsimg ${SRC_BLD_DIR}/$2.build ${PRODUCT_IMAGE_DIR}/$2.img
	else 
		${QNX_HOST}/usr/bin/mkqnx6fsimg ${SRC_BLD_DIR}/$2.build $1 ${PRODUCT_IMAGE_DIR}/$2.img

	fi
fi
echo "QTD build End"