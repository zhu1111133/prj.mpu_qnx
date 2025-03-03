#!/bin/bash
set -e
ROOT_PATH=$(pwd)
CUSTOMER_FOLDER=""

SDK_FOLDER="chipcode/j6e_sdk_qnx"
SDK_PATH=${ROOT_PATH}/${SDK_FOLDER}
OPTEE_KMS_BUILD_PATH=${SDK_PATH}/optee/kms_sign
PARTITION_KMS_BUILD_PATH=${SDK_PATH}/build_tools/hobot_tools/partition_tools

function kms_setup(){
    if [ -z "$SMARTCARD_PINCODE" ]; then
        echo "SMARTCARD_PINCODE is not set. Exiting script."
        exit 1
    fi

    if [[ "$CUSTOMER_FOLDER" == *_qnx ]]; then
        CUSTOMER_FOLDER="${CUSTOMER_FOLDER%_qnx}"
    fi

    export SMARTCARD_PINCODE=$SMARTCARD_PINCODE
    KMS_SIGN_SCRIPTS_PATH=${ROOT_PATH}/system/security/${CUSTOMER_FOLDER}/kms_sign_scripts
    echo $KMS_SIGN_SCRIPTS_PATH
    if [ ! -f "$KMS_SIGN_SCRIPTS_PATH/kms_keys.cfg" ]; then
        echo "KMS config file not found. Exiting script."
        exit 1
    fi
    sed -i "s/smartcard_pw = .*/smartcard_pw = $SMARTCARD_PINCODE/" "$KMS_SIGN_SCRIPTS_PATH/kms_keys.cfg"
    cd ${ROOT_PATH}
    cp ${KMS_SIGN_SCRIPTS_PATH}/kms_keys.cfg ${PARTITION_KMS_BUILD_PATH}
    if [ -d "${OPTEE_KMS_BUILD_PATH}" ]; then
      cp ${KMS_SIGN_SCRIPTS_PATH}/kms_keys.cfg ${OPTEE_KMS_BUILD_PATH}
    fi
}

function kms_cleanup(){
    KMS_SIGN_SCRIPTS_PATH=${ROOT_PATH}/system/security/${CUSTOMER_FOLDER}/kms_sign_scripts/
    new_pw="xxxxxx"
    sed -i "s/smartcard_pw = .*/smartcard_pw = $new_pw/" "$KMS_SIGN_SCRIPTS_PATH/kms_keys.cfg"
    if [ -f "${OPTEE_KMS_BUILD_PATH}/kms_keys.cfg" ]; then
      rm ${OPTEE_KMS_BUILD_PATH}/kms_keys.cfg
    fi
    if [ -f "${PARTITION_KMS_BUILD_PATH}/kms_keys.cfg" ]; then
      rm ${PARTITION_KMS_BUILD_PATH}/kms_keys.cfg
    fi
}


while getopts ":p:P:" OPT; do
    case $OPT in
        p)
            SMARTCARD_PINCODE=$OPTARG
            ;;
        P)
            CUSTOMER_FOLDER=$OPTARG
            ;;
        \?)
            # echo "options pass to build.sh"
            ;;
    esac
done

if [ -n "$SMARTCARD_PINCODE" ]; then
    echo "smart card pincode is not null, setup kms buildup environment."
    kms_setup
fi

./build.sh $@

if [ -n "$SMARTCARD_PINCODE" ]; then
    echo "clean kms buildup environment."
    kms_cleanup
fi

