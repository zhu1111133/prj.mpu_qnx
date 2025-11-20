#!/bin/bash
set -e

CURRENT_DIR=$(pwd)

DOWNLOAD_DIR_NAME="mpc4_omnivision_ox08d_isp_configs"
CONFIG_NAME="mpc4_omnivision_ox08d_pwl2_v00"
ARCHIVE_NAME="$CONFIG_NAME.tar.gz"
ARTIFACTORY_URL_IN="https://artifactory-02.boschdevcloud.com/artifactory/mpc4-generic-develop-local/viper/teams/imp/isp/arm_mali_c78ae/configs/$ARCHIVE_NAME"
GENERATE_DIR=$(dirname "$(readlink -f "$0")")
DOWNLOAD_DIR=${GENERATE_DIR}/${DOWNLOAD_DIR_NAME}
CONFIG_LIBRARY_NAME="lib_$CONFIG_NAME.so"
ARTIFACTORY_URL_OUT="https://artifactory-02.boschdevcloud.com/artifactory/mpc4-generic-develop-local/prj.mpu_qnx/isp_configs/$CONFIG_LIBRARY_NAME"

DOWNLOAD_ENABLED=false
if [ "$DOWNLOAD_ENABLED" = true ] ; then
    # download config files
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

# check library exists
CONFIG_LIBRARY_PATH="$GENERATE_DIR/$CONFIG_LIBRARY_NAME"
if [ ! -f "$CONFIG_LIBRARY_PATH" ]; then
    echo "isp config library not found locally!"
    exit 1
fi
echo "isp config library: $CONFIG_LIBRARY_PATH"
CONFIG_LIBRARY_HASH=$(md5sum ${CONFIG_LIBRARY_PATH} | awk '{print $1}')
echo "isp config library md5sum $CONFIG_LIBRARY_HASH"

# upload config library to artifactory
UPLOAD_ENABLED=false # do not upload via this script, use upload_calibration_files.sh instead
if [ "$UPLOAD_ENABLED" = true ] ; then
    STATUS_CODE_EXIST=$(curl -o /dev/null --silent --head --write-out '%{http_code}' --netrc $ARTIFACTORY_URL_OUT)
    if [[ "$STATUS_CODE_EXIST" == "200" ]]; then
        echo "isp config library already exists in artifactory!"
        exit 0
    elif [[ "$STATUS_CODE_EXIST" != "404" ]]; then
        echo "error checking if isp config library exists! $STATUS_CODE_EXIST"
        exit 1
    fi

    echo "Uploading to $ARTIFACTORY_URL_OUT"
    RESPONSE_UPLOAD=$(curl --silent --write-out '\n%{http_code}' --netrc --upload-file $CONFIG_LIBRARY_PATH -H "X-Checksum-Md5: ${CONFIG_LIBRARY_HASH}" $ARTIFACTORY_URL_OUT)
    STATUS_CODE=$(echo "$RESPONSE_UPLOAD" | tail -n1)
    if [[ "$STATUS_CODE" == "201" ]]; then
        echo "isp config library uploaded successfully!"
        exit 0
    fi
    echo "unexpected response uploading isp config library! $RESPONSE_UPLOAD"
    exit 1
else
    echo "Upload disabled"
    exit 0
fi
