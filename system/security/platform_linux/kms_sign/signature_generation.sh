#!/bin/bash

TARGET_DEPLOY_DIR=$1
PART_COMMON_HEADER_PRIV_KEY=$2
PART_COMMON_HEADER_PUB_KEY=$3
SmartCartPin=$4

echo -e "generate signed acore_cfg image with kms key."
    ./kms_sign.sh ${TARGET_DEPLOY_DIR} acore_cfg/hobot-j6e-bl31.dtb  acore_cfg/hobot-j6e-bl31.img.dtb ${PART_COMMON_HEADER_PRIV_KEY} $PART_COMMON_HEADER_PUB_KEY $SmartCartPin ACFG 0xAB000000
    if [[ $? != 0 ]]; then echo 'ERROR: generate signed acore_cfg image with kms key failure' && exit 1 ; fi

echo -e "generate signed bl31 image with kms key."
    ./kms_sign.sh ${TARGET_DEPLOY_DIR} bl31/bl31.bin  bl31/bl31.img.bin ${PART_COMMON_HEADER_PRIV_KEY} $PART_COMMON_HEADER_PUB_KEY $SmartCartPin BL31 0xA0100000
    if [[ $? != 0 ]]; then echo 'ERROR: generate signed bl31 image with kms key failure' && exit 1 ; fi

echo -e "generate signed op-tee image with kms key."
    ./kms_sign.sh ${TARGET_DEPLOY_DIR} optee/debug/tee-pager_v2.bin optee/debug/tee-pager_v2.img.bin ${PART_COMMON_HEADER_PRIV_KEY} $PART_COMMON_HEADER_PUB_KEY $SmartCartPin BL32 0xA2000000
    if [[ $? != 0 ]]; then echo 'ERROR: generate signed bl31 image with kms key failure' && exit 1 ; fi

echo -e "generate signed uboot image with kms key."
    ./kms_sign.sh ${TARGET_DEPLOY_DIR} uboot/u-boot.bin uboot/u-boot.img.bin ${PART_COMMON_HEADER_PRIV_KEY} $PART_COMMON_HEADER_PUB_KEY $SmartCartPin BL33 0xAB200000
    if [[ $? != 0 ]]; then echo 'ERROR: generate signed uboot image with kms key failure' && exit 1 ; fi

cp ${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6e-bl31.img.dtb ${TARGET_DEPLOY_DIR}/../product/img_packages/acore_cfg.img
cp ${TARGET_DEPLOY_DIR}/bl31/bl31.img.bin ${TARGET_DEPLOY_DIR}/../product/img_packages/bl31.img
cp ${TARGET_DEPLOY_DIR}/optee/debug/tee-pager_v2.img.bin ${TARGET_DEPLOY_DIR}/../product/img_packages/optee.img
cp ${TARGET_DEPLOY_DIR}/uboot/u-boot.img.bin  ${TARGET_DEPLOY_DIR}/../product/img_packages/uboot.img


