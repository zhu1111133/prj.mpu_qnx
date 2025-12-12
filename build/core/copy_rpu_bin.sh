#!/bin/bash
set -e
project_variant=$1

copy_rpu_bin () {
    if [ -f "${ROOT_PATH}/build/core/ppj_nightly_sync_id.txt" ]; then
        PPJ_NIGHTLY_SYNC_ID=$(cat "${ROOT_PATH}/build/core/ppj_nightly_sync_id.txt")
        echo "Using PPJ_NIGHTLY_SYNC_ID from file: $PPJ_NIGHTLY_SYNC_ID"
    else
        echo "PPJ_NIGHTLY_SYNC_ID file not found."
        return 1
    fi
    ARTIFACTORY_BASE_URL_PPJ_NIGHTLY_SYNC="https://artifactory-02.boschdevcloud.com/artifactory/mpc4-conan-development-local/mcubin/ppj_fvg4_nightly_sync/${PPJ_NIGHTLY_SYNC_ID}"
    ARTIFACTORY_BASE_URL_PPJ_DV="https://artifactory-02.boschdevcloud.com/artifactory/mpc4-conan-development-local/mcubin/ppj_dv_variant/20251212"
    ARTIFACTORY_BASE_URL_CPJ_NISSAN="https://artifactory-02.boschdevcloud.com/artifactory/mpc4-conan-development-local/mcubin/cpj_nissan/20251212"
    ARTIFACTORY_BASE_URL_RECOVERY="https://artifactory-02.boschdevcloud.com/artifactory/mpc4-conan-development-local/mcubin/recovery/20251212"
    CUSTOMER=${RB_CUSTOMER_NAME}

    echo "rb_customer name is:$RB_CUSTOMER_NAME"
    echo "customer name is:$CUSTOMER"
    echo "DV_VARIANT option is: $DV_VARIANT"
    
    #choose the customer bin folder
    if [ "$DV_VARIANT" = "true" ]; then
        VEHICLE_RPU_BIN_PATH=$(echo "${CUSTOMER}_dv" | tr '[:upper:]' '[:lower:]')
        ARTIFACTORY_BASE_URL="${ARTIFACTORY_BASE_URL_PPJ_DV}"
    else
        VEHICLE_RPU_BIN_PATH=$(echo "${CUSTOMER}" | tr '[:upper:]' '[:lower:]')
        if [ "$CUSTOMER" = "ppj_fvg4" ]; then # for ppj_fvg4 project
            ARTIFACTORY_BASE_URL="${ARTIFACTORY_BASE_URL_PPJ_NIGHTLY_SYNC}"
        elif [ "$CUSTOMER" = "cpj_nissan" ]; then # for cpj_nissan project
            ARTIFACTORY_BASE_URL="${ARTIFACTORY_BASE_URL_CPJ_NISSAN}"
        else
            echo "Error: Unknown customer '$CUSTOMER'. Stopping build."
            exit 1
        fi
    fi

    RPU_BIN_IMAGE_NAME=$(echo "rpu_${CUSTOMER}" | tr '[:upper:]' '[:lower:]')

    local hw_variant=${project_variant%%_*}
    
    if [ -z "$project_variant" ]; then # no project variant used
        SOURCE_RPU_APP_BIN_1B="${ARTIFACTORY_BASE_URL}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_1b.bin"
        SOURCE_RPU_APP_BIN_2B="${ARTIFACTORY_BASE_URL}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2b.bin"
    elif [ "$hw_variant" = "1b" ]; then # customer hardware 1 box
        SOURCE_RPU_APP_BIN_1B="${ARTIFACTORY_BASE_URL}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_${project_variant}.bin"
        SOURCE_RPU_APP_BIN_2B="${ARTIFACTORY_BASE_URL}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2b.bin"
    else # customer hardware 2box
        SOURCE_RPU_APP_BIN_1B="${ARTIFACTORY_BASE_URL}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_1b.bin"
        SOURCE_RPU_APP_BIN_2B="${ARTIFACTORY_BASE_URL}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_${project_variant}.bin"
    fi
    
    SOURCE_RPU_APP_RECOVERY_BIN="${ARTIFACTORY_BASE_URL_RECOVERY}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_recovery.bin"
    SOURCE_RPU_SBL_BIN="${ARTIFACTORY_BASE_URL}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_sbl.bin"
    SOURCE_RPU_SBL_PKG="${ARTIFACTORY_BASE_URL}/${VEHICLE_RPU_BIN_PATH}/sbl.pkg"
    SOURCE_RPU_VINFO="${ARTIFACTORY_BASE_URL}/${VEHICLE_RPU_BIN_PATH}/build_version_info.h"

    TARGET_RPU_APP_BIN_1B=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_1B_B0_V1.0.bin
    TARGET_RPU_APP_BIN_2B=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_2B_B0_V1.0.bin
    TARGET_RPU_APP_RECOVERY_BIN=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6E_Midtrim_A_recovery.bin
    TARGET_RPU_SBL_BIN=${PF_SDK_ROOT}/hbbin/mcubin/sbl/${BUILD_TYPE}/J6_BootLoader_DEBUG.bin
    TARGET_RPU_SBL_PKG=${PF_SDK_ROOT}/hbbin/mcubin/sbl/${BUILD_TYPE}/sbl.pkg
    TARGET_RPU_VINFO=${ROOT_PATH}/_build/mcu_build_version_info.h

    TARGET_CUST_APP_BIN_1B=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/${RPU_BIN_IMAGE_NAME}_app_1b.bin
    TARGET_CUST_APP_BIN_2B=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/${RPU_BIN_IMAGE_NAME}_app_2b.bin
    TARGET_CUST_APP_RECOVERY_BIN=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/${RPU_BIN_IMAGE_NAME}_app_recovery.bin
    TARGET_CUST_SBL_BIN=${PF_SDK_ROOT}/hbbin/mcubin/sbl/${BUILD_TYPE}/${RPU_BIN_IMAGE_NAME}_sbl.bin
    echo "root path is :${ROOT_PATH}"
    echo "CUSTOMER:${CUSTOMER}"

    #copy 1 box app bin
    copy_bin ${SOURCE_RPU_APP_BIN_1B} ${TARGET_RPU_APP_BIN_1B}
    copy_bin ${TARGET_RPU_APP_BIN_1B} ${TARGET_CUST_APP_BIN_1B}

    #copy 2 box app bin
    copy_bin ${SOURCE_RPU_APP_BIN_2B} ${TARGET_RPU_APP_BIN_2B}
    copy_bin ${TARGET_RPU_APP_BIN_2B} ${TARGET_CUST_APP_BIN_2B}
    
    copy_bin ${SOURCE_RPU_APP_RECOVERY_BIN} ${TARGET_RPU_APP_RECOVERY_BIN}
    copy_bin ${TARGET_RPU_APP_RECOVERY_BIN} ${TARGET_CUST_APP_RECOVERY_BIN}
    
    #copy sbl bin which supports both 1box amd 2 box
    copy_bin ${SOURCE_RPU_SBL_BIN} ${TARGET_RPU_SBL_BIN}
    copy_bin ${TARGET_RPU_SBL_BIN} ${TARGET_CUST_SBL_BIN}

    #copy sbl pkg which supports both 1box amd 2 box
    copy_bin ${SOURCE_RPU_SBL_PKG} ${TARGET_RPU_SBL_PKG}

    #copy vinfo header file
    copy_bin ${SOURCE_RPU_VINFO} ${TARGET_RPU_VINFO}
}

copy_bin() {
    local source="$1"
    local target="$2"

    # Check if source is a URL (starts with http/https)
    if [[ "$source" =~ ^https?:// ]]; then
        echo "Downloading from Artifactory: $source"
        
        # Create target directory if it doesn't exist
        mkdir -p "$(dirname "$target")"
        
        # Download from Artifactory using curl with authentication
        curl -n --fail --show-error --location \
             --output "$target" \
             "$source"
        
        if [ $? -eq 0 ]; then
            echo "Successfully downloaded $source to $target"
        else
            echo "Failed to download $source to $target"
            return 1
        fi
    else
        cp -rf "$source" "$target"
        if [ $? -eq 0 ]; then
            echo "Successfully copied $source to $target"
        else
            echo "Failed to copy $source to $target"
        fi
    fi
}
