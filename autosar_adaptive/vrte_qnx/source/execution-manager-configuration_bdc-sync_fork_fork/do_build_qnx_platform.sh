#!/bin/bash
cat << EOF
**********************************************************************************************************************
*                                                                                                                    *
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.                                                  *
* The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
* All rights reserved in the event of the grant of a patent, utility model or design.                                *
*                                                                                                                    *
**********************************************************************************************************************
EOF
echo -e "Script:\t"    $0
echo -e "Date:\t"      $(date)
echo -e "Node:\t"      $(hostname)
echo -e "User:\t"      $USER
echo

export APP_NAME=execution-manager-configuration

ROOT_DIR=$(pwd)
echo ROOT_DIR=${ROOT_DIR}
cd ${ROOT_DIR}

VRTE_ARCH=$1

chmod +x init_tools.sh
chmod +x build_vrteb.sh
chmod +x _tools/vrteb/bin/vrteb.sh
chmod +x _tools/vrteb/bin/vrteb_cmake.sh

export BUILD_TARGET="qnx_${VRTE_ARCH}"
export BUILD_OPTIONS="-sca2 -experimental"

. ./init_tools.sh

./build_vrteb.sh
