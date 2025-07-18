#!/bin/bash

function all()
{
    prefix=$TARGET_TMPROOTFS_DIR
    dirpath=`pwd`
    [ -z "${BUILD_OUTPUT_PATH}" ] && export BUILD_OUTPUT_PATH="$(pwd)"

    # build tsn
    can_config_out=${BUILD_OUTPUT_PATH}
    cmake $dirpath -B${can_config_out}/ -DCMAKE_INSTALL_PREFIX=${can_config_out}/ \
          -DCROSS_COMPILE=$CROSS_COMPILE -DTARGET_TMPROOTFS_DIR=$TARGET_TMPROOTFS_DIR -DCMAKE_VERBOSE_MAKEFILE=ON
    # real build
    make ${can_config_out} -j${N} || {
        echo "make failed"
        exit 1
    }
    make -C ${can_config_out} install

    # install
    mkdir -p ${prefix}/bin/
    mkdir -p ${prefix}/etc/
    # put binaries to dest directory
	cpfiles "${BUILD_OUTPUT_PATH}/can_config" "$prefix/bin/"
    cpfiles "$dirpath/config/spi_can_config.json" "$prefix/etc/"
    cpfiles "$dirpath/config/can_controllers.json" "$prefix/etc/"
}

function all_32()
{
    all
}

function clean()
{
    rm "${BUILD_OUTPUT_PATH}" -rf
}

# include
. $INCLUDE_FUNCS
# include end
dependon spi_hal

cd $(dirname $0)

buildopt $1

