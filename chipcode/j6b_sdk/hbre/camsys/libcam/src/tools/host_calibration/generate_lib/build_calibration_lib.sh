#!/bin/bash
CURRENT_DIR=$(pwd)

DOWNLOAD_DIR_NAME="mpc4_omnivision_ox08d_isp_configs"
CONFIG_NAME="mpc4_omnivision_ox08d_pwl2_v00"
ARCHIVE_NAME="$CONFIG_NAME.tar.gz"
ARTIFACTORY_URL_IN="https://artifactory-02.boschdevcloud.com/artifactory/mpc4-generic-develop-local/viper/teams/imp/isp/arm_mali_c78ae/configs/$ARCHIVE_NAME"
GENERATE_DIR=$(dirname "$(readlink -f "$0")")
DOWNLOAD_DIR=${GENERATE_DIR}/${DOWNLOAD_DIR_NAME}
CONFIG_LIBRARY_NAME="lib_$CONFIG_NAME.so"
ARTIFACTORY_URL_OUT="https://artifactory-02.boschdevcloud.com/artifactory/mpc4-generic-develop-local/prj.mpu_qnx/isp_configs/$CONFIG_LIBRARY_NAME"

# download config files
echo "Downloading ISP config files for MPC4 Omnivision OX08D from Artifactory to ${DOWNLOAD_DIR}"

mkdir -p $DOWNLOAD_DIR
wget $ARTIFACTORY_URL_IN --directory-prefix $DOWNLOAD_DIR --timestamping
tar xvf $DOWNLOAD_DIR/$ARCHIVE_NAME --directory=$DOWNLOAD_DIR/
cp ${DOWNLOAD_DIR}/${CONFIG_NAME}_static.json ${GENERATE_DIR}/${CONFIG_NAME}_static.json
cp ${DOWNLOAD_DIR}/${CONFIG_NAME}_dynamic.json ${GENERATE_DIR}/${CONFIG_NAME}_dynamic.json

# generate config library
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

# upload config library to artifactory
CONFIG_LIBRARY_PATH="$GENERATE_DIR/$CONFIG_LIBRARY_NAME"
if [ ! -f "$CONFIG_LIBRARY_PATH" ]; then
    echo "isp config library not found locally!"
    exit 1
fi
config_library_hash=$(md5sum ${CONFIG_LIBRARY_PATH} | awk '{print $1}')
echo "isp config library md5sum $config_library_hash"
config_already_exists=$(curl -o /dev/null --silent --head --write-out '%{http_code}' --netrc $ARTIFACTORY_URL_OUT)
if [[ "$config_already_exists" == "200" ]]; then
    echo "isp config library already exists in artifactory!"
    exit 0
elif [[ "$config_already_exists" != "404" ]]; then
    echo "error checking if isp config library exists!"
    exit 1
fi

echo "Uploading to artifactory"
exit 1
# TODO implement uploading after library has been tested
