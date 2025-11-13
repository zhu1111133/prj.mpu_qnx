#!/bin/bash/trials
set -e
echo "QTD Image Build"

BUILD_FILE=$1
FS_PATH=$2
OUTPUT_PATH=$3
PARTITION_SIZE=$4
PRIKEY_PATH=$5

mkxfs -t qnx6fsimg ${BUILD_FILE} ${FS_PATH} ${OUTPUT_PATH}/asw_tmp.img
mkqfs qtd -s -vv -B 4096 -H sha256 -S ecdsa-sha256 -K ${PRIKEY_PATH} -P ${PARTITION_SIZE}M -o ${OUTPUT_PATH}/asw.img ${OUTPUT_PATH}/asw_tmp.img
rm -rf ${OUTPUT_PATH}/asw_tmp.img
