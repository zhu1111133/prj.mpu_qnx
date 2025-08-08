#!/bin/bash

echo "Build STM package..."

. core-utils.sh

TARGET_COMP_DIR="../../system/lcm"

function setup_env() 
{
    echo "$HR_TOP_DIR/out/tmp_environment_variables.sh"

    if [ -e $HR_TOP_DIR/out/tmp_environment_variables.sh ]; then
        echo "source tmp environment variables ..."
        source $HR_TOP_DIR/out/tmp_environment_variables.sh
    fi

    set_out_path
}

function post_build()
{
	echo "Start building all ..."
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/vrte/stm-project/bin
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/vrte/stm-project/lib
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/vrte/stm-project/etc/ecu-cfg/
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/rb-stm-shutdown-driveos/etc/ecu-cfg/
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/rb-stm-shutdown-driveos/bin/
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/lcm_tester/bin/
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/debug/bin/

    cp -rf ${OUT_DIR}/_bin_qnx8_$RB_TARGET_ARCHITECTURE/opt/vrte/stm-project/bin/* ${RB_INSTALL_PATH}/opt/vrte/stm-project/bin
    cp -rf ${OUT_DIR}/_bin_qnx8_$RB_TARGET_ARCHITECTURE/opt/app/lcm_tester/bin/*   ${RB_INSTALL_PATH}/opt/app/lcm_tester/bin
    cp -rf ${OUT_DIR}/_bin_qnx8_$RB_TARGET_ARCHITECTURE/opt/app/rb-stm-shutdown-driveos/bin/* ${RB_INSTALL_PATH}/opt/app/rb-stm-shutdown-driveos/bin/

}

function build_all()
{
    echo "Start building lcm ..."

    if [ -d $OUT_DIR/ ]; then
        rm -rf $OUT_DIR/
    fi
    # options
    export BUILD_OPTIONS="-experimental"

    set -e -o pipefail

    vrteb.sh install -o $OUT_DIR  -s $(pwd) $BUILD_OPTIONS -a $VRTEB_ARCH --cb
}

function clean()
{
    echo "Clean the build ..."
    if [ -d $OUT_DIR ]; then
        rm -rf $OUT_DIR
    fi
    if [ -d ./_log ]; then
        rm -rf ./_log
    fi
}

setup_env

cmd=$1
if [ "$cmd" = "clean" ]; then
	echo "Start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "Start to build lcm"
	build_all
	post_build
else
	echo "Nothing happended"
fi
