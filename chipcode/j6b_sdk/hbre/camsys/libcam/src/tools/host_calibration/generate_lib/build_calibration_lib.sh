#!/bin/bash
CURRENT_DIR=$(pwd)

DOWNLOAD_DIR_NAME="mpc4_omnivision_ox08d_isp_configs"
CONFIG_NAME="mpc4_omnivision_ox08d_pwl2_v00"
ARCHIVE_NAME=$CONFIG_NAME"_3a5977bbe2bb940f7dfc2f82109fd825.tar.gz"
ARTIFACTORY_URL="https://artifactory-02.boschdevcloud.com/artifactory/mpc4-generic-develop-local/viper/teams/imp/isp/arm_mali_c78ae/configs/"$ARCHIVE_NAME
GENERATE_DIR=$(dirname "$(readlink -f "$0")")
DOWNLOAD_DIR=${GENERATE_DIR}/${DOWNLOAD_DIR_NAME}

echo "Downloading ISP config files for MPC4 Omnivision OX08D from Artifactory to ${DOWNLOAD_DIR}"

mkdir -p $DOWNLOAD_DIR
wget $ARTIFACTORY_URL --directory-prefix $DOWNLOAD_DIR --timestamping
tar xvf $DOWNLOAD_DIR/$ARCHIVE_NAME --directory=$DOWNLOAD_DIR/
cp ${DOWNLOAD_DIR}/${CONFIG_NAME}_static.json ${GENERATE_DIR}/${CONFIG_NAME}_static.json
cp ${DOWNLOAD_DIR}/${CONFIG_NAME}_dynamic.json ${GENERATE_DIR}/${CONFIG_NAME}_dynamic.json

ROOT_DIR=${GENERATE_DIR}/../../../../../../../../..
cd ${ROOT_DIR}
./build/core/copy_rpu_bin_to_sdk.sh

cd ${ROOT_DIR}/chipcode/j6b_sdk
source build_tools/Compiler/qnx800/qnxsdp-env.sh
echo "3" | make lunch
source envsetup.sh full
export JLEVEL=15

cd ${ROOT_DIR}/chipcode/j6b_sdk/hbre/camsys/libcam/src/tools/host_calibration/json2c
make
mv j2cf ../generate_lib
cd ../generate_lib
make all
cd $CURRENT_DIR