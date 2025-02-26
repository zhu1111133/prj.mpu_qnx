#!/bin/bash -e
echo "**********************************************************************************************************************"
echo "*"
echo "* COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved."
echo "* The reproduction, distribution and utilization of this document as well as the communication of its contents to"
echo "* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages."
echo "* All rights reserved in the event of the grant of a patent, utility model or design."
echo "*"
echo "**********************************************************************************************************************"
echo   Script:    do_build_qnx_x86_x64.sh
echo   Date:      `date`
echo   Node:      `hostname`
echo   User:      `whoami`
echo

ROOT_DIR=$PWD
cd ${ROOT_DIR}
echo current path is: ${ROOT_DIR}


export APP_NAME=carma_comd

export BUILD_TARGET="qnx_x86_64"
export BUILD_OPTIONS="-sca2 -experimental"
export BUILD_CMAKE_GENOPTIONS="-DDEBUG_LEVEL=DEBUG_LEVEL_NONE -DTESTING=0 -DCOVERAGE=0 -DTARGET=QNX -DCMAKE_EXPORT_COMPILE_COMMANDS=1 $ADD_BUILD_CMAKE_GENOPTIONS"

echo $BUILD_CMAKE_GENOPTIONS

. ./init_tools.sh

. ./build_vrteb.sh

# Call VRTEB twice, for some reason the first call doesn't generate compile_commands.json
. ./build_vrteb.sh