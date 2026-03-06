#!/bin/bash
# Exit immediately if a command exits with a non-zero status
set -e
CURRENT_DIR=$(pwd)

DOWNLOAD_DIR_NAME="mpc4_omnivision_ox08d_isp_configs"
CONFIG_NAME="mpc4_omnivision_ox08d_pwl2_v04.1"
ARCHIVE_NAME="$CONFIG_NAME.tar.gz"

ARTIFACTORY_URL_IN="https://artifactory-02.boschdevcloud.com/artifactory/rbadas-shared-generic-dev-local/viper/teams/imp/isp/arm_mali_c78ae/configs/$ARCHIVE_NAME"
GENERATE_DIR=$(dirname "$(readlink -f "$0")")
ROOT_DIR=${GENERATE_DIR}/../../../../../../../../../
DOWNLOAD_DIR=${GENERATE_DIR}/${DOWNLOAD_DIR_NAME}
CONFIG_LIBRARY_NAME="lib_$CONFIG_NAME.so"
ARTIFACTORY_URL_OUT="https://artifactory-02.boschdevcloud.com/artifactory/mpc4-generic-develop-local/prj.mpu_qnx/isp_configs/$CONFIG_LIBRARY_NAME"

# download json config files
DOWNLOAD_ENABLED=true
if [ "$DOWNLOAD_ENABLED" = true ] ; then
    echo "Downloading ISP config files for MPC4 Omnivision OX08D from Artifactory to ${DOWNLOAD_DIR}"
    mkdir -p $DOWNLOAD_DIR
    wget $ARTIFACTORY_URL_IN --directory-prefix $DOWNLOAD_DIR --timestamping
    tar xvf $DOWNLOAD_DIR/$ARCHIVE_NAME --directory=$DOWNLOAD_DIR/
    cp ${DOWNLOAD_DIR}/${CONFIG_NAME}_static.json ${GENERATE_DIR}/${CONFIG_NAME}_static.json
    cp ${DOWNLOAD_DIR}/${CONFIG_NAME}_dynamic.json ${GENERATE_DIR}/${CONFIG_NAME}_dynamic.json
else
    echo "Download disabled"
    if [ ! -f "${GENERATE_DIR}/${CONFIG_NAME}_static.json" ] || [ ! -f "${GENERATE_DIR}/${CONFIG_NAME}_dynamic.json" ]; then
        echo "isp configs not found locally!"
        exit 1
    fi
fi

# build calibration library
cd ${ROOT_DIR}/chipcode/j6b_sdk
echo "3" | make lunch
source envsetup.sh
export JLEVEL=15
./build.sh preaction

cd hbre/camsys/libcam/src/tools/host_calibration/json2c
make
mv j2cf ../generate_lib
cd ../generate_lib
make all
cd $CURRENT_DIR
