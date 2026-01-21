#!/bin/bash
set -e
project_variant=$1

copy_rpu_bin () {
    ROOT_RPU_BIN_PATH="${ROOT_PATH}/mcubin"
    CUSTOMER=${RB_CUSTOMER_NAME}

    echo "rb_customer name is:$RB_CUSTOMER_NAME"
    echo "customer name is:$CUSTOMER"
    echo "DV_VARIANT option is: $DV_VARIANT"
    
    #choose the customer bin folder
    if [ "$DV_VARIANT" = "true" ]; then
        VEHICLE_RPU_BIN_PATH=$(echo "${CUSTOMER}_dv" | tr '[:upper:]' '[:lower:]')
    else
        VEHICLE_RPU_BIN_PATH=$(echo "${CUSTOMER}" | tr '[:upper:]' '[:lower:]')
    fi

    RPU_BIN_IMAGE_NAME=$(echo "rpu_${CUSTOMER}" | tr '[:upper:]' '[:lower:]')

    local hw_variant=${project_variant%%_*}
    
    if [ -z "$APP_1B_MCU_BIN_PATH" ]; then
        if [ -z "$project_variant" ]; then # for ppj project"
            SOURCE_RPU_APP_BIN_1B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_1b.bin"
            SOURCE_RPU_APP_BIN_2B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2b.bin"
        elif [ "$hw_variant" = "1b" ]; then # customer hardware 1 box
            SOURCE_RPU_APP_BIN_1B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_${project_variant}.bin"
            SOURCE_RPU_APP_BIN_2B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2b.bin"
        else # customer hardware 2bxox
            SOURCE_RPU_APP_BIN_1B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_1b.bin"
            SOURCE_RPU_APP_BIN_2B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_${project_variant}.bin"
        fi
    else
        if [ -z "$APP_2B_MCU_BIN_PATH" ]; then
            echo "Error: APP_2B_MCU_BIN_PATH is not set when APP_1B_MCU_BIN_PATH is provided"
            exit 1
        fi
        SOURCE_RPU_APP_BIN_1B="${APP_1B_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin"
        SOURCE_RPU_APP_BIN_2B="${APP_2B_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin"
    fi
    SOURCE_RPU_APP_RECOVERY_BIN="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_recovery.bin"
    if [ -z "$SBL_MCU_BIN_PATH" ]; then
        SOURCE_RPU_SBL_BIN="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_sbl.bin"
        SOURCE_RPU_SBL_PKG="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/sbl.pkg"
    else
        SOURCE_RPU_SBL_BIN="${SBL_MCU_BIN_PATH}/rpu_mpc4_ghsarm_sbl.bin"
        SOURCE_RPU_SBL_PKG="${SBL_MCU_BIN_PATH}/sbl.pkg"
    fi
    if [ -z "$SBL_4GB_MCU_BIN_PATH" ]; then
        SOURCE_RPU_SBL_BIN_4GB="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_sbl_4GB.bin"
        SOURCE_RPU_SBL_PKG_4GB="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/sbl_4GB.pkg"
    else
        SOURCE_RPU_SBL_BIN_4GB="${SBL_4GB_MCU_BIN_PATH}/rpu_mpc4_ghsarm_sbl.bin"
        SOURCE_RPU_SBL_PKG_4GB="${SBL_4GB_MCU_BIN_PATH}/sbl.pkg"
    fi
    TARGET_RPU_APP_BIN_1B=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_1B_B0_V1.0.bin
    TARGET_RPU_APP_BIN_2B=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_2B_B0_V1.0.bin
    TARGET_RPU_APP_RECOVERY_BIN=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6E_Midtrim_A_recovery.bin
    TARGET_RPU_SBL_BIN=${PF_SDK_ROOT}/hbbin/mcubin/sbl/${BUILD_TYPE}/J6_BootLoader_DEBUG.bin
    TARGET_RPU_SBL_PKG=${PF_SDK_ROOT}/hbbin/mcubin/sbl/${BUILD_TYPE}/sbl.pkg

    TARGET_CUST_APP_BIN_1B=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/${RPU_BIN_IMAGE_NAME}_app_1b.bin
    TARGET_CUST_APP_BIN_2B=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/${RPU_BIN_IMAGE_NAME}_app_2b.bin
    TARGET_CUST_APP_RECOVERY_BIN=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/${RPU_BIN_IMAGE_NAME}_app_recovery.bin
    TARGET_CUST_SBL_BIN=${PF_SDK_ROOT}/hbbin/mcubin/sbl/${BUILD_TYPE}/${RPU_BIN_IMAGE_NAME}_sbl.bin
    echo "root path is :${ROOT_PATH}"
    echo "CUSTOMER:${CUSTOMER}"

    #copy 1 box app bin
    copy_bin ${SOURCE_RPU_APP_BIN_1B} ${TARGET_RPU_APP_BIN_1B}
    copy_bin ${SOURCE_RPU_APP_BIN_1B} ${TARGET_CUST_APP_BIN_1B}

    #copy 2 box app bin
    copy_bin ${SOURCE_RPU_APP_BIN_2B} ${TARGET_RPU_APP_BIN_2B}
    copy_bin ${SOURCE_RPU_APP_BIN_2B} ${TARGET_CUST_APP_BIN_2B}
    
    copy_bin ${SOURCE_RPU_APP_RECOVERY_BIN} ${TARGET_RPU_APP_RECOVERY_BIN}
    copy_bin ${SOURCE_RPU_APP_RECOVERY_BIN} ${TARGET_CUST_APP_RECOVERY_BIN}
    
    #copy sbl bin and pkg file which supports both 1box amd 2 box
    if [ "$SBL_VARIANT" = "2GB" ]; then
        copy_bin ${SOURCE_RPU_SBL_BIN} ${TARGET_RPU_SBL_BIN}
        copy_bin ${SOURCE_RPU_SBL_BIN} ${TARGET_CUST_SBL_BIN}
        copy_bin ${SOURCE_RPU_SBL_PKG} ${TARGET_RPU_SBL_PKG}
    elif [ "$SBL_VARIANT" = "4GB" ]; then
        copy_bin ${SOURCE_RPU_SBL_BIN_4GB} ${TARGET_RPU_SBL_BIN}
        copy_bin ${SOURCE_RPU_SBL_BIN_4GB} ${TARGET_CUST_SBL_BIN}
        copy_bin ${SOURCE_RPU_SBL_PKG_4GB} ${TARGET_RPU_SBL_PKG}
    else
        echo "SBL VARIANT parameter value is invalid"
        echo "SBL_VARIANT: $SBL_VARIANT"
    fi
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
