#!/bin/bash

echo "Build diag_app package..."

. core-utils.sh

TARGET_COMP_DIR="../../system/diag_app"


function setup_env() {
	echo "$HR_TOP_DIR/out/tmp_environment_variables.sh"

	if [ -e $HR_TOP_DIR/out/tmp_environment_variables.sh ]; then
		echo "source tmp environment variables ..."
		source $HR_TOP_DIR/out/tmp_environment_variables.sh
	fi

	set_out_path
}

function clean() {
	echo "Clean the build directory..."
    rm -rf ${OUT_DIR}
    if [ -d ./_log ]; then
        rm -rf ./_log
    fi
}

#function install_package()
#{
#    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/diag_app
#    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/* ${RB_INSTALL_PATH}/opt/
#}

function install_package()
{
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/diag_app
    mkdir -p ${RB_INSTALL_PATH}/opt   # make sure target exists

    find $OUT_DIR/_bin_$VRTEB_ARCH/opt -mindepth 1 -maxdepth 1 -exec bash -c '
        for item; do
            if [ -L "$item" ] && [ -d "$item" ]; then
                # symlinked directory → copy contents
                cp -rfL "$item" "$0/"
            else
                # normal dirs, files, symlinked files → copy as-is
                cp -rfP "$item" "$0/"
            fi
        done
    ' ${RB_INSTALL_PATH}/opt _ {} +
}

function build_all() {
	# options
	echo "Start building all ..."
    #TARGET_ARCHITECTURE=$RB_TARGET_ARCHITECTURE

	export BUILD_OPTIONS="-experimental"
	
	set -e -o pipefail
	
	vrteb.sh install -o $OUT_DIR  -s $(pwd) $BUILD_OPTIONS -a $VRTEB_ARCH

   	if [ $? -eq 0 ]; then
        install_package
    fi
}

function post_build() {

	echo "Install binary and configuration files ..."
	SRC_DIR=`pwd`
	cp -r $SRC_DIR/DEBIAN $OUT_DIR

	export MODULE_NAME=diag-app
    MODULE_RUNTIME_DIR=${OUT_DIR}/${MODULE_NAME}_runtime
    MODULE_DEV_DIR=${OUT_DIR}/${MODULE_NAME}_dev

	if [ "${HB_PKG_VRTE_RUNTIME_DEB}" == "y" ]; then
        mkdir -p ${MODULE_RUNTIME_DIR}/opt/app/diag_app/bin
        mkdir -p ${MODULE_RUNTIME_DIR}/opt/app/diag_app/etc

        cp -rf ${OUT_DIR}/_bin_$VRTEB_ARCH/opt/app/diag_app/bin/* ${MODULE_RUNTIME_DIR}/opt/app/diag_app/bin
        mk_deb_package.py --name ${MODULE_NAME} \
                --pkg_type runtime \
                --control ${OUT_DIR}/DEBIAN/control \
                --ori_dir ${MODULE_RUNTIME_DIR} \
                --out_dir ${PRODUCT_DEB_DIR}
    fi

    if [ "${HB_PKG_VRTE_DEV_DEB}" == "y" ]; then
		mkdir -p ${MODULE_DEV_DIR}/opt/app/diag_app/bin
        mkdir -p ${MODULE_DEV_DIR}/opt/app/diag_app/etc

        cp -rf ${OUT_DIR}/_bin_$VRTEB_ARCH/opt/app/diag_app/bin/* ${MODULE_DEV_DIR}/opt/app/diag_app/bin
        mk_deb_package.py --name ${MODULE_NAME} \
                --pkg_type dev \
                --control ${OUT_DIR}/DEBIAN/control \
                --ori_dir ${MODULE_DEV_DIR} \
                --out_dir ${PRODUCT_DEB_DIR}
    fi
}

setup_env

cmd=$1
if [ "$cmd" = "clean" ]; then
	echo "Start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "Start to build"
	build_all
	post_build
else
	echo "Nothing happended"
fi
