#!/bin/bash

echo "Build Diag package..."

. core-utils.sh

function install_package()
{
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/diag/bin/
	mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/diag/etc/
 
    if [[ "$RB_CUSTOMER_NAME" = "zeekr_qnx" || "$RB_CUSTOMER_NAME" = "lynkco_qnx" ]]; then

    echo "Customer Name: $RB_CUSTOMER_NAME"
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/diag/lib/
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/diag/etc/ecu-cfg_mdiag
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/ara_diag/etc/* ${RB_INSTALL_PATH}/opt/app/diag/etc/
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/diag_app/etc/* ${RB_INSTALL_PATH}/opt/app/diag/etc/ecu-cfg_mdiag
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/ara_diag/bin/* ${RB_INSTALL_PATH}/opt/app/diag/bin/
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/lib/*.so ${RB_INSTALL_PATH}/opt/app/diag/lib/
    fi

    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/* ${RB_INSTALL_PATH}/opt/
}

function all()
{
    echo "Start building all ..."
    TARGET_ARCHITECTURE=$RB_TARGET_ARCHITECTURE

    ./do_build.sh

    if [ $? -eq 0 ]; then
        install_package
    fi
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

cd $(dirname $0)

set_out_path

echo "$HR_TOP_DIR/out/tmp_environment_variables.sh"

if [ -e $HR_TOP_DIR/out/tmp_environment_variables.sh ]; then
	echo "source tmp environment variables ..."
	source $HR_TOP_DIR/out/tmp_environment_variables.sh
fi

cmd=$1
if [ "$cmd" = "clean" ]; then
	echo "start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "start to vrte"
	all
fi
