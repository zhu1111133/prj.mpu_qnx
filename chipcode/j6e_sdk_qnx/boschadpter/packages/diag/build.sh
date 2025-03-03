#!/bin/bash

echo "Build Diag package..."

. core-utils.sh

function install_package()
{
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/diag/bin/
	mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/diag/etc/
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
