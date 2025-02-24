#!/bin/bash

# When unexpected situations occur during script execution, exit immediately to avoid errors being ignored and incorrect final results
set -e

# start export core-utils functions for everyone project
. core-utils.sh
# end

function all()
{
	local vdsp_fw="samples/bsp-sample/vdsp0"

	./make.sh

	if [ -e ${vdsp_fw} ];then
		# deb vdsploading
		if [ ! -d "${DEPLOY_APP_DIR}/utils/vdsploading/" ];then
			mkdir -p ${DEPLOY_APP_DIR}/utils/vdsploading/
		fi
		cp ${vdsp_fw} ${DEPLOY_APP_DIR}/utils/vdsploading/
		# test S05_VDSP
		if [ -d "${HR_TOP_DIR}/test/qualitytest/source/S05_VDSP" ];then
			cp -v ${vdsp_fw} ${HR_TOP_DIR}/test/qualitytest/source/S05_VDSP/intergrationtest/src/res/q8sample
			cp -v ${vdsp_fw} ${HR_TOP_DIR}/test/qualitytest/source/S05_VDSP/api_test/src/res/q8sample
		fi
	fi

	# install to sample dir
	local src_fw="samples/libxi-sample/vdsp0_libxi"
	local dst_dir="${HR_TOP_DIR}/test/samples/platform_samples/source/S83_Sample/S83E04_Module/vdsp_sample/res/"
	if [ -e ${src_fw} -a -d ${dst_dir} ]; then
	    cp -v ${src_fw} ${dst_dir}/q8sample
	fi
}

function clean()
{
	if [ -d "${DEPLOY_APP_DIR}/utils/vdsploading/" ];then
		rm -rf ${DEPLOY_APP_DIR}/utils/vdsploading/vdsp*
	fi
	if [ -d "${HR_TOP_DIR}/test/qualitytest/source/S05_VDSP" ];then
		rm -rf ${HR_TOP_DIR}/test/qualitytest/source/S05_VDSP/intergrationtest/src/res/q8sample
		rm -rf ${HR_TOP_DIR}/test/qualitytest/source/S05_VDSP/api_test/src/res/q8sample
	fi
}

cd $(dirname $0)

# export OUT_DIR
set_out_path

cmd=$1

if [ "$cmd" = "clean" ]; then
	echo "start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "start to compile vdsp source:"
	all
fi
