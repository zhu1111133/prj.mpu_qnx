#!/bin/bash -e
echo "**********************************************************************************************************************"
echo "*"
echo "* COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved."
echo "* The reproduction, distribution and utilization of this document as well as the communication of its contents to"
echo "* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages."
echo "* All rights reserved in the event of the grant of a patent, utility model or design."
echo "*"
echo "**********************************************************************************************************************"
echo   Script:    build_vrteb.sh
echo   Date:      `date`
echo   Node:      `hostname`
echo   User:      `whoami`
echo

ROOT_DIR=$PWD
cd ${ROOT_DIR}
echo current path is: ${ROOT_DIR}


if [ -z "${BUILD_TARGET}" ]; then echo "ERROR: BUILD_TARGET is not defined" && exit 1; fi

echo BUILD_TARGET=${BUILD_TARGET}
echo BUILD_OPTIONS=${BUILD_OPTIONS}
echo BUILD_CMAKE_GENOPTIONS=${BUILD_CMAKE_GENOPTIONS}
echo BUILD_CMAKE_BUILDOPTIONS=${BUILD_CMAKE_BUILDOPTIONS}
echo BUILD_NATIVE_OPTIONS=${BUILD_NATIVE_OPTIONS}

# vrteb.sh install -a ${BUILD_TARGET} ${BUILD_OPTIONS}  -m ${ROOT_DIR}/init_tools.sh -Dsdk.qnx.profile1.path=${RB_QNX_HOME} -Dqnx.sdk.path=${RB_QNX_HOME} -Dvrte.sdk.fs1.aarch64.path=${ROOT_DIR}/_dep_QNX_aarch64 -Dvrte.sdk.fs1.x86_64.path=${ROOT_DIR}/_dep_QNX_x86_64 --c ${BUILD_CMAKE_GENOPTIONS} --cb ${BUILD_CMAKE_BUILDOPTIONS} -- ${BUILD_NATIVE_OPTIONS}
vrteb.sh install -o ${ROOT_DIR}/build -a ${BUILD_TARGET} ${BUILD_OPTIONS} -Dsdk.qnx.profile1.path=${RB_QNX_HOME} -Dqnx.sdk.path=${RB_QNX_HOME} --c ${BUILD_CMAKE_GENOPTIONS} --cb ${BUILD_CMAKE_BUILDOPTIONS} -- ${BUILD_NATIVE_OPTIONS}

