#!/bin/bash

#set -e

ID=${VDSP_ID:-"0"}
BTYPE=${VDSP_BTYPE:-"debug"}
TC=${VDSP_TC:-"yes"}
SW_VERSION=${VDSP_SW_VERSION:-"1.6.0"}
PLATFORM_INIT_BUILTIN_THREADS=${VDSP_PLATFORM_INIT_BUILTIN_THREADS:-"yes"}

export VDSP_TARGET_ID=$ID
export VDSP_TARGET_NAME=vdsp$ID
export VDSP_TARGET_BUILD_TYPE=$BTYPE
export VDSP_TARGET_TEST_CASE=$TC
export VDSP_CORETYPE="Q8"
export PLATFORM_INIT_BUILTIN_THREADS
#export VDSP_J6X_SPARKLER=yes

# set license server
export LM_LICENSE_FILE=5280@10.9.9.21:5280@10.9.9.22:5280@10.9.9.23

if [ _"$HR_TARGET_PROJECT" == _"j6b" ]; then
	export XTENSA_VERSION=${XTENSA_VERSION:-"RJ-2025.5-linux"}
	export XTENSA_CORE=${XTENSA_CORE:-"v130_real_config"}
	export MLSP=${MLSP:-${PWD}/custom_lsp/v130-min-rt}
	export VDSP_CORETYPE="V130"
fi

export XTENSA_DIR=${XTENSA_DIR:-"/opt/xtensa"}
# version history:
# - RJ-2025.5-linux +FUSA for V130 (default)
# - RJ-2024.3-linux +NON-FUSA for V130
# - RI-2024.4-linux +NON-FUSA
# - RI-2023.11-linux +FUSA (default)
# - RI-2021.7-linux +FUSA
export XTENSA_VERSION=${XTENSA_VERSION:-"RI-2023.11-linux"}
export XTENSA_CORE=${XTENSA_CORE:-"Vision_Q8"} # set default core
export XTENSA_ROOT=${XTENSA_DIR}/XtDevTools/install/tools/${XTENSA_VERSION}/XtensaTools
export PATH=$PATH:$XTENSA_ROOT/bin

# setting cross compiler
export CC=$XTENSA_ROOT/bin/xt-clang
export CXX=$XTENSA_ROOT/bin/xt-clang++
export AR=$XTENSA_ROOT/bin/xt-ar
export XTENSA_CONFIG=${XTENSA_DIR}/XtDevTools/install/builds/${XTENSA_VERSION}/${XTENSA_CORE}/config

export MLSP=${MLSP:-${PWD}/custom_lsp/q8-min-rt}

BUILD_FILE="include/buildinfo.h"

function gen_buildinfo()
{
	COMPILE_TIME=$(date +"%Y%m%d%H%M%S")
	VDSP_VERSION="VDSP"$ID"_"V$SW_VERSION"_"$COMPILE_TIME"_$BTYPE"
	GIT_SHA_ID=$(git rev-parse HEAD 2>/dev/null || echo 0)
	echo "vdsp version:"$VDSP_VERSION
	echo "compile time:"$COMPILE_TIME
	echo "git commit-id:"$GIT_SHA_ID

	cat<<EOF > $BUILD_FILE
#ifndef VDSP_COMPILE_INFO_
#define VDSP_COMPILE_INFO_

#define VDSP_VERSION "$VDSP_VERSION"
#define COMPILE_TIME "$COMPILE_TIME"
#define GIT_SHA_ID "$GIT_SHA_ID"

#endif
EOF
}

function del_buildinfo()
{
	rm $BUILD_FILE
}

# probe vdsp build env and try build fw from source code
# exit immiditely if env is not ready
function probe_vdsp_build_env()
{
	if [ ! -d $XTENSA_ROOT ]; then
		echo "vdsp build env XTENSA_ROOT:'$XTENSA_ROOT' check failed will do fake build"
		make fake-build
		exit 0
	fi
}
