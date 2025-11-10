#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

SRC_PATH="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR=${SRC_PATH}/build
INSTALL_DIR=${DEPLOY_APP_DIR}/sample/S83_Sample/S83E04_Module/gpu_sample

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
	mkdir -p ${BUILD_DIR}
	mkdir -p ${INSTALL_DIR}

	export PKG_CONFIG_PATH=${SRC_PATH}/pkgconfig/:$PKG_CONFIG_PATH
}

function build()
{
	prepare

	cmake -S ${SRC_PATH} \
	      -B ${BUILD_DIR} \
	      -D CMAKE_C_COMPILER=aarch64-unknown-nto-qnx8.0.0-gcc \
	      -D CMAKE_CXX_COMPILER=aarch64-unknown-nto-qnx8.0.0-g++ \
	      -D CMAKE_C_COMPILER_FORCED=ON \
	      -D CMAKE_CXX_COMPILER_FORCED=ON \
	      -D CMAKE_CXX_FLAGS="-std=c++17 -g"\
	      -D CMAKE_EXPORT_COMPILE_COMMANDS=True
	cmake --build ${BUILD_DIR} -j`nproc`

	# cp files to install dir
	cp -r $SRC_PATH/res $INSTALL_DIR/
	mkdir -p $INSTALL_DIR/gles

	# 1.  gles
	# 1.1 buf_import
	cp -r $SRC_PATH/src/gles/buf_import $INSTALL_DIR/gles
	cp -r $BUILD_DIR/src/gles/buf_import $INSTALL_DIR/gles
	rm_cmake_cache_files $INSTALL_DIR/gles/buf_import
	# 1.2 stitch_4v_3m_instanced_draw
	cp -r $SRC_PATH/src/gles/stitch_4v_3m_instanced_draw $INSTALL_DIR/gles
	cp -r $BUILD_DIR/src/gles/stitch_4v_3m_instanced_draw $INSTALL_DIR/gles
	rm_cmake_cache_files $INSTALL_DIR/gles/stitch_4v_3m_instanced_draw
}

function clean()
{
	if [ -d "$BUILD_DIR" ]
	then
		rm -r $BUILD_DIR
	fi

	if [ -d "$INSTALL_DIR" ]
	then
		rm -r $INSTALL_DIR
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

if [[ "$(type -t $1)" == "function" ]];then
	$1
else
	echo "Option \"$1\" not supported!"
	echo "Please use ./build.sh all/all_32/clean!"
	exit 1
fi
