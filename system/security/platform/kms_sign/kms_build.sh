#!/bin/bash
set -e
ROOT_PATH=$(pwd)
CUSTOMER_FOLDER=""

SDK_FOLDER="chipcode/j6e_sdk"
HSM_OHP_IMG_ROOT_PATH=${ROOT_PATH}/system/security/platform/hsm_fw_ohp/
function kms_setup(){
    if [ -z "$SMARTCARD_PINCODE" ]; then
        echo "SMARTCARD_PINCODE is not set. Exiting script."
        exit 1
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

function hsm_ohp_setup(){
    echo "HSM_OHP_IMG_PATH is "${HSM_OHP_IMG_PATH}
    echo "HSM_TARGET_PATH is "${HSM_TARGET_PATH}
    echo "copy hsmfw_se_ohp.pkg and hsmrca_ohp.pkg from "${HSM_OHP_IMG_PATH} "to " ${HSM_TARGET_PATH}
    SOURCE_HSMFW_BIN=${HSM_OHP_IMG_PATH}/hsmfw_se_ohp.pkg
    SOURCE_HSMRCA_BIN=${HSM_OHP_IMG_PATH}/hsmrca_ohp.pkg
    TARGET_HSMFW_BIN=${HSM_TARGET_PATH}/hsmfw_se_ohp.pkg
    TARGET_HSMRCA_BIN=${HSM_TARGET_PATH}/hsmrca_ohp.pkg
    copy_bin ${SOURCE_HSMFW_BIN} ${TARGET_HSMFW_BIN}
    copy_bin ${TARGET_HSMFW_BIN} ${TARGET_HSMRCA_BIN}
}

copy_bin() {
    local source="$1"
    local target="$2"
    cp -rf "$source" "$target"
    if [ $? -eq 0 ]; then
        echo "Successfully copied $source to $target"
    else
        echo "Failed to copy $source to $target"
    fi
}



function parameter_setup(){
    if [[ "$CUSTOMER_FOLDER" == *_qnx ]]; then
        CUSTOMER_FOLDER="${CUSTOMER_FOLDER%_qnx}"
        SDK_FOLDER="chipcode/j6e_sdk_qnx"
    fi
    HSM_OHP_IMG_PATH=${HSM_OHP_IMG_ROOT_PATH}/${CUSTOMER_FOLDER}/
    SDK_PATH=${ROOT_PATH}/${SDK_FOLDER}
    OPTEE_KMS_BUILD_PATH=${SDK_PATH}/optee/kms_sign
    PARTITION_KMS_BUILD_PATH=${SDK_PATH}/build_tools/hobot_tools/partition_tools
    HSM_TARGET_PATH=${SDK_PATH}/hbbin/hsm/ohp
    echo "SDK_FOLDER is "${SDK_PATH}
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

parameter_setup

if [ -n "$SMARTCARD_PINCODE" ]; then
    echo "smart card pincode is not null, setup kms buildup environment."
    kms_setup
fi

hsm_ohp_setup
./build.sh $@

if [ -n "$SMARTCARD_PINCODE" ]; then
    echo "clean kms buildup environment."
    kms_cleanup
fi

