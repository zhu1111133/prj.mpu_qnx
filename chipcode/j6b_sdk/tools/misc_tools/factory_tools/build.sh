#!/bin/bash
set -e

PRODUCT_IMAGE_FACTORY_DIR=${PRODUCT_IMAGE_DIR}/factory

function all()
{
	rm -rf ${PRODUCT_IMAGE_FACTORY_DIR}
	mkdir -p ${PRODUCT_IMAGE_FACTORY_DIR}
    cp factory_j6e_provision.sh           											${PRODUCT_IMAGE_FACTORY_DIR}
	cp ${OUTPUT_BUILD_DIR}/kernel/debian/linux-image/boot/vmlinuz-${KERNEL_VER}* 	${PRODUCT_IMAGE_FACTORY_DIR}
	cp ${OUTPUT_BUILD_DIR}/kernel/debian/linux-image/boot/hobot/*.dtb 				${PRODUCT_IMAGE_FACTORY_DIR}
}

function clean()
{
    echo "Cleaning ${PRODUCT_IMAGE_FACTORY_DIR}"
	rm -rf ${PRODUCT_IMAGE_FACTORY_DIR}
}

if [ "$1" = "clean" ]; then
    echo "start to clean"
    clean
else
    echo "start to make factory_tools"
    all
	cd factory_rootfs/ && ./build.sh
	echo "${PRODUCT_IMAGE_FACTORY_DIR}"
fi
