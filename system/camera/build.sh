#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

SRC_PATH=`pwd`
MODULE_OUT_DIR=${OUTPUT_BUILD_DIR}/`realpath --relative-to=${HR_TOP_DIR} ${SRC_PATH}`
SAMPLE_INSTALL_DIR=${DEPLOY_APP_DIR}

function rm_cmake_cache_files()
{
	rm -rf $1/CMakeFiles
	rm -rf $1/cmake_install.cmake
	rm -rf $1/CMakeLists.txt
	rm -rf $1/Makefile
	rm -rf $1/*.hpp
	rm -rf $1/*.cpp
}

function prepare()
{
	mkdir -p ${MODULE_OUT_DIR}
	cp -r ${SRC_PATH}/* ${MODULE_OUT_DIR}/
	SRC_PATH=$MODULE_OUT_DIR
	cd $SRC_PATH
	sed -i "1 i prefix=${DEPLOY_ROOTFS_DEV_DIR}/usr" ./pkgconfig/wayland-protocols.pc
	sed -i "1 i prefix=${SRC_HOBOT_TOOLS_DIR}/misc_tools" ./pkgconfig/wayland-scanner.pc
	export PKG_CONFIG_PATH=${MODULE_OUT_DIR}/pkgconfig/:$PKG_CONFIG_PATH
}

function build()
{
	prepare

	cmake -S . \
	      -D CMAKE_C_COMPILER=${CROSS_COMPILE}gcc \
	      -D CMAKE_CXX_COMPILER=${CROSS_COMPILE}g++ \
	      -D CMAKE_C_COMPILER_FORCED=ON \
	      -D CMAKE_CXX_COMPILER_FORCED=ON \
	    #   -D CMAKE_CXX_FLAGS="-std=c++17"\
	      -D CMAKE_EXPORT_COMPILE_COMMANDS=True
	cmake --build . -j`nproc`

	rm_cmake_cache_files $SRC_PATH
	mkdir -p $SAMPLE_INSTALL_DIR/system
	cp -r $SRC_PATH $SAMPLE_INSTALL_DIR/system
}

function clean()
{
	if [ -d "$MODULE_OUT_DIR" ]
	then
		rm -r $MODULE_OUT_DIR
	fi
}

function all()
{
	build
}

function all_32()
{
	all
}

function cleanall()
{
	clean
}

if [ ! -z "$INCLUDE_FUNCS" ];then
	# include
	. $INCLUDE_FUNCS
	# include end

	cd $(dirname $0)

	buildopt $1
else
	if [[ "$(type -t $1)" == "function" ]];then
		$1
	else
		echo "Option \"$1\" not supported!"
		echo "Please use ./build.sh all/all_32/clean!"
		exit 1
	fi
fi