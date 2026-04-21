#!/bin/bash
set -e

# Get the build time and hostname
date=$(date +%Y%m%d_%H:%M:%S)
whoiam=$(whoami)

ROOTFS_PATH=${HR_TOP_DIR}/${HB_PKG_RECOVERY_ROOTFS_PATH}/src
SRC_PATH=${HR_TOP_DIR}/${HB_PKG_FACTORY_TOOLS_PATH}/factory_rootfs/src
MODULE_OUT_DIR=${OUTPUT_BUILD_DIR}/${HB_PKG_FACTORY_TOOLS_PATH}/factory_rootfs
MODULE_OUT_DIR_SRC=${MODULE_OUT_DIR}/src
MODULE_OUT_DIR_SRC_FACTORY=${MODULE_OUT_DIR_SRC}/factory
PRODUCT_IMAGE_FACTORY_DIR=${PRODUCT_IMAGE_DIR}/factory

function cpfile()
{
    mkdir -p ${MODULE_OUT_DIR_SRC_FACTORY}
    #add self-starting script in SRC_PATH
    cp -af ${SRC_PATH}/* ${MODULE_OUT_DIR_SRC}
    cp ${OUTPUT_BUILD_DIR}/hbre/boot-utils/hb-init-scripts/usr/bin/ufs-config.sh    ${MODULE_OUT_DIR_SRC}/usr/bin/
    cp ${OUTPUT_BUILD_DIR}/hbre/boot-utils/hb-init-scripts/usr/bin/ufs-utils        ${MODULE_OUT_DIR_SRC}/usr/bin/
}

function all()
{
    if [ -d "${SRC_PATH}" ]; then
        echo "start make factory_rootfs.cpio.gz"
    else
        echo "no existing ${SRC_PATH}"
        exit 1
    fi

	rm -rf ${MODULE_OUT_DIR}
    mkdir -p ${MODULE_OUT_DIR}
    cp -af ${ROOTFS_PATH} ${MODULE_OUT_DIR_SRC}
    cpfile
    cd ${MODULE_OUT_DIR_SRC}
    find . | cpio -H newc -o > ${MODULE_OUT_DIR}/factory_rootfs.cpio 2> /dev/null
    gzip -9 -k --suffix=.tmp ${MODULE_OUT_DIR}/factory_rootfs.cpio
    mkimage -n factory_rootfs_${whoiam}_${date} -A arm64 -O linux -T ramdisk -C gzip -d ${MODULE_OUT_DIR}/factory_rootfs.cpio.tmp ${MODULE_OUT_DIR}/factory_rootfs.cpio.gz

    mkdir -p ${PRODUCT_IMAGE_DIR}
    cp -rf ${MODULE_OUT_DIR}/factory_rootfs.cpio.gz ${PRODUCT_IMAGE_FACTORY_DIR}
    ls ${MODULE_OUT_DIR}/factory_rootfs.cpio.gz ${PRODUCT_IMAGE_FACTORY_DIR}/factory_rootfs.cpio.gz
}

function clean()
{
    echo "Cleaning ${MODULE_OUT_DIR}"
	rm -rf ${MODULE_OUT_DIR}
}

if [ "$1" = "clean" ]; then
    echo "start to clean"
    clean
else
    echo "start to make factory_rootfs"
    all
fi
