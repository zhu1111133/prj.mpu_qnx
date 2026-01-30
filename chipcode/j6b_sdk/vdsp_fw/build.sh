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
	fi
}

function clean()
{
	if [ -d "${DEPLOY_APP_DIR}/utils/vdsploading/" ];then
		rm -rf ${DEPLOY_APP_DIR}/utils/vdsploading/vdsp*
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
