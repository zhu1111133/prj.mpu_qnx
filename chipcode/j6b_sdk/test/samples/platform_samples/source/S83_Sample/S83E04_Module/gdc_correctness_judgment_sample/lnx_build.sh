#!/bin/bash

#Function: This scripts is used to build gdc_correction_judgement_sample

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

SRC_PATH=`pwd`
MODULE_OUT_DIR=${OUTPUT_BUILD_DIR}/`realpath --relative-to=${HR_TOP_DIR} ${SRC_PATH}`
SAMPLE_INSTALL_DIR=${DEPLOY_APP_DIR}
BUILD_OUTPUT_PATH=${MODULE_OUT_DIR}


function build()
{

	mkdir -p ${MODULE_OUT_DIR}

    dirpath=`pwd`
    [ -z "${BUILD_OUTPUT_PATH}" ] && export BUILD_OUTPUT_PATH="$(pwd)"

    cmake -B${BUILD_OUTPUT_PATH}/build -H./ \
        -DCMAKE_BUILD_TYPE=Debug \
        -DCMAKE_C_COMPILER=${CROSS_COMPILE}gcc -DCMAKE_CXX_COMPILER=${CROSS_COMPILE}g++

    make -C ${BUILD_OUTPUT_PATH}/build -j$N || {
        echo "make failed"
        exit 1
    }

    #put binaries to dest directory
    mkdir -p $SAMPLE_INSTALL_DIR/sample/S83_Sample/S83E04_Module/gdc_correctness_judgment_sample/
    mkdir -p $SAMPLE_INSTALL_DIR/sample/S83_Sample/S83E04_Module/gdc_correctness_judgment_sample/lib/
    mkdir -p $SAMPLE_INSTALL_DIR/sample/S83_Sample/S83E04_Module/gdc_correctness_judgment_sample/res/

    cp -r ${BUILD_OUTPUT_PATH}/build/gdc_feedback/gdc_feedback ${SAMPLE_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/gdc_correctness_judgment_sample/
    cp -r ${BUILD_OUTPUT_PATH}/build/gdc_opencv/gdc_opencv ${SAMPLE_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/gdc_correctness_judgment_sample/
    
    cp -r ./gdc_test_case.sh ${SAMPLE_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/gdc_correctness_judgment_sample/
    cp -r ./lib/*.so* ${SAMPLE_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/gdc_correctness_judgment_sample/lib/
    cp -r ./res/* ${SAMPLE_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/gdc_correctness_judgment_sample/res/
    cp -r README.md ${SAMPLE_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/gdc_correctness_judgment_sample/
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