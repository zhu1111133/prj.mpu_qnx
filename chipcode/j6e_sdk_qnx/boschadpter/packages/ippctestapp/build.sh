#!/bin/bash

echo "Build ippctestapp package..."

. core-utils.sh

TARGET_COMP_NAME="ippctestapp"
TARGET_COMP_DIR="/opt"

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

	if [ -d ./_log ];then
        rm -rf ./_log
    fi
}

# function make_deb() {
# 	local DEB_TYPE=$1
# 	local TARGET_DIR="${OUT_DIR}/${MODULE_NAME}-${DEB_TYPE}"

#     if [ -d ${TARGET_DIR} ]; then
#         rm -rf ${TARGET_DIR}
#     fi

#     if [ "${HB_PKG_IPPCTESTAPP}" == "y" ]; then

#         mkdir -p ${TARGET_DIR}/lib/systemd/system/
#         mkdir -p ${TARGET_DIR}/opt/app/ippctestapp/lib/
# 		mkdir -p ${TARGET_DIR}/opt/app/ippctestapp/bin/
# 		mkdir -p ${TARGET_DIR}/opt/app/ippctestapp/etc/

#         # cp -rf $SRC_DIR/DEBIAN $TARGET_DIR
#         # cp $SRC_DIR/asw.service ${TARGET_DIR}/lib/systemd/system/.
# 		# cp $SRC_DIR/asw.timer ${TARGET_DIR}/lib/systemd/system/.

#         # cp asw_stop.sh ${TARGET_DIR}/opt/app/asw/etc/.
#         # cp -f arch/$TARGET_ARCHITECTURE/startup.sh ${TARGET_DIR}/opt/app/asw/etc/startup.sh

# 	    mk_deb_package.py --name ${MODULE_NAME} \
#                 --pkg_type ${DEB_TYPE} \
#                 --control ${SRC_DIR}/DEBIAN/control \
#                 --ori_dir ${TARGET_DIR} \
#                 --out_dir ${PRODUCT_DEB_DIR}
#     fi
# }

function make_deb() {
	local DEB_TYPE=$1
	local TARGET_DIR="${OUT_DIR}/${TARGET_COMP_NAME}_${DEB_TYPE}"

	mkdir -p ${TARGET_DIR}${TARGET_COMP_DIR}
	cp -rf ${OUT_DIR}/_bin_linux_ubuntu_${RB_TARGET_ARCHITECTURE}${TARGET_COMP_DIR}/* ${TARGET_DIR}${TARGET_COMP_DIR}

	mk_deb_package.py --name ${TARGET_COMP_NAME} \
                --pkg_type ${DEB_TYPE} \
                --control ${OUT_DIR}/DEBIAN/control \
                --ori_dir ${TARGET_DIR} \
                --out_dir ${PRODUCT_DEB_DIR}
}

function post_build() {
	echo "Start install IPPCTESTAPP"
	mkdir -p ${TARGET_DEPLOY_DIR}/opt/app/

	echo "TARGET_DEPLOY_DIR: ${TARGET_DEPLOY_DIR}"

	cp -rf ${OUT_DIR}/_bin_qnx8_$RB_TARGET_ARCHITECTURE/bin/* ${RB_INSTALL_PATH}/opt/app/

	echo "RB_INSTALL_PATH: ${RB_INSTALL_PATH}"

	echo "RB_TARGET_ARCHITECTURE: ${RB_TARGET_ARCHITECTURE}"
	echo "VRTEB_ARCH: ${VRTEB_ARCH}"
}

# function install_service() {
# 	echo "Install service files ..."

# 	SRC_DIR=`pwd`

# 	echo "PRODUCT_DEB_DIR: ${PRODUCT_DEB_DIR}"
# 	export MODULE_NAME="ippctestapp"

# 	make_deb "runtime"
# 	make_deb "dev"
# }

function build_all()
{

    echo "Start building all ..."

	export BUILD_OPTIONS="-experimental"

	echo "ROOT_PROJECT_PATH: ${ROOT_PROJECT_PATH}"

	set -e -o pipefail

	vrteb.sh install -o $OUT_DIR  -s $(pwd) $BUILD_OPTIONS -a $VRTEB_ARCH --cb
}

# function clean()
# {
# 	echo "Clean the build ..."
#     rm -rf $OUT_DIR
# }

setup_env

cmd=$1
if [ "$cmd" = "clean" ]; then
	echo "Start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "Start to build"
	build_all
	# install_service
	post_build
else
	echo "Nothing happended"
fi
















#!/bin/bash

# echo "Build ippctestapp package..."

# . core-utils.sh

# TARGET_COMP_DIR="../../system/ippctestapp"



# function setup_env() {
# 	echo "$HR_TOP_DIR/out/tmp_environment_variables.sh"

# 	if [ -e $HR_TOP_DIR/out/tmp_environment_variables.sh ]; then
# 		echo "source tmp environment variables ..."
# 		source $HR_TOP_DIR/out/tmp_environment_variables.sh
# 	fi

# 	set_out_path
# }

# function clean() {
# 	echo "Clean the build directory..."
#     rm -rf ${OUT_DIR}

#     if [ -d ./_log ]; then
#         rm -rf ./_log
#     fi
# }

# function build_all() {
# 	# options
# 	echo "Start building all ..."
# 	export BUILD_OPTIONS="-experimental"

# 	set -e -o pipefail

# 	vrteb.sh install -o $OUT_DIR  -s $(pwd) $BUILD_OPTIONS -a linux_ubuntu_$RB_TARGET_ARCHITECTURE --cb -DUSE_WOLFSSL_LIC_AVAILABLE=OFF
# }

# function post_build() {

# 	echo "Install binary and configuration files ..."
# 	SRC_DIR=`pwd`
# 	cp -r $SRC_DIR/DEBIAN $OUT_DIR

# 	export MODULE_NAME=variant
#     MODULE_RUNTIME_DIR=${OUT_DIR}/${MODULE_NAME}_runtime
#     MODULE_DEV_DIR=${OUT_DIR}/${MODULE_NAME}_dev

# 	if [ "${HB_PKG_VRTE_RUNTIME_DEB}" == "y" ]; then
#         mkdir -p ${MODULE_RUNTIME_DIR}/opt/app/ippctestapp/bin
#         mkdir -p ${MODULE_RUNTIME_DIR}/opt/app/ippctestapp/etc
#         cp -rf ${OUT_DIR}/_bin_linux_ubuntu_$RB_TARGET_ARCHITECTURE/bin/* ${MODULE_RUNTIME_DIR}/opt/app/ippctestapp/bin
# 		#cp -rf /home/uvh4kor/prj.mpu_j6e/chipcode/j6e_sdk/out/debug-gcc_12.2-64/build/boschadpter/packages/mpc4_app/_bin_linux_ubuntu_aarch64/bin/* /home/uvh4kor/prj.mpu_j6e/chipcode/j6e_sdk/out/debug-gcc_12.2-64/build/boschadpter/packages/mpc4_app/variant_runtime/opt/app/mpc4_app/bin/
# 		#cp -rf /home/uvh4kor/prj.mpu_j6e/chipcode/j6e_sdk/out/debug-gcc_12.2-64/build/boschadpter/packages/mpc4_app/_bin_linux_ubuntu_aarch64/bin/mpc4_app ${MODULE_RUNTIME_DIR}/opt/app/mpc4_app/bin/

#         mk_deb_package.py --name ${MODULE_NAME} \
#                 --pkg_type runtime \
#                 --control ${OUT_DIR}/DEBIAN/control \
#                 --ori_dir ${MODULE_RUNTIME_DIR} \
#                 --out_dir ${PRODUCT_DEB_DIR}
#     fi

#     if [ "${HB_PKG_VRTE_DEV_DEB}" == "y" ]; then
# 		mkdir -p ${MODULE_DEV_DIR}/opt/app/ippctestapp/bin
#         mkdir -p ${MODULE_DEV_DIR}/opt/app/ippctestapp/etc

#         cp -rf ${OUT_DIR}/_bin_linux_ubuntu_$RB_TARGET_ARCHITECTURE/bin/* ${MODULE_DEV_DIR}/opt/app/ippctestapp/bin
#         mk_deb_package.py --name ${MODULE_NAME} \
#                 --pkg_type dev \
#                 --control ${OUT_DIR}/DEBIAN/control \
#                 --ori_dir ${MODULE_DEV_DIR} \
#                 --out_dir ${PRODUCT_DEB_DIR}
#     fi
# }

# setup_env

# cmd=$1
# if [ "$cmd" = "clean" ]; then
# 	echo "Start to clean"
# 	clean
# elif [ "$cmd" = "all" ]; then
# 	echo "Start to build"
# 	build_all
# 	post_build
# else
# 	echo "Nothing happended"
# fi
