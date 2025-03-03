#!/bin/bash
set -e
echo "QTD build"
PRIKEY_QTD=${QTD_KEY_PATH}/ec_private_key.pem

if [ "$QTD_ENABLE" = "yes" ]; then
	echo "******QTD enable*******"
	${QNX_HOST}/usr/bin/mkxfs -t qnx6fsimg ${SRC_BLD_DIR}/$2_qtd.build $1 ${PRODUCT_IMAGE_DIR}/$2_tmp.img
	${QNX_HOST}/usr/bin/mkqfs qtd -s -vv -B 4096 -H sha256 -S ecdsa-sha256 -K ${PRIKEY_QTD} -P $3M -o ${PRODUCT_IMAGE_DIR}/$2.img ${PRODUCT_IMAGE_DIR}/$2_tmp.img
	rm -rf ${PRODUCT_IMAGE_DIR}/$2_tmp.img
else
	echo "******QTD disabled*******"
	${QNX_HOST}/usr/bin/mkxfs -t qnx6fsimg ${SRC_BLD_DIR}/$2.build $1 ${PRODUCT_IMAGE_DIR}/$2.img
fi
echo "QTD build End"
