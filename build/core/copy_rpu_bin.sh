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
    
    if [ -z "$project_variant" ]; then # for ppj project"
        SOURCE_RPU_APP_BIN_1B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_1b.bin"
        SOURCE_RPU_APP_BIN_2B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2b.bin"
        if [ "$CUSTOMER" = "ppj_fvg4" ]; then
            SOURCE_RPU_APP_BIN_1BB2="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_1bb_b2.bin"
            SOURCE_RPU_APP_BIN_2BB2="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2bb_b2.bin"
            SOURCE_RPU_APP_BIN_2B_B_B1_SVC="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2bb_b1_svc.bin"
            SOURCE_RPU_APP_BIN_2B_B_B2_SVC="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2bb_b2_svc.bin"            
        elif [ "$CUSTOMER" = "cpj_jetour" ]; then
            SOURCE_RPU_APP_BIN_1BB2="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_1bb_b2.bin"
        elif [ "$CUSTOMER" = "cpj_gwm" ]; then
            SOURCE_RPU_APP_BIN_1BB2="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_1bb_b2.bin"
        fi
    elif [ "$hw_variant" = "1b" ]; then # customer hardware 1 box
        SOURCE_RPU_APP_BIN_1B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_${project_variant}.bin"
        SOURCE_RPU_APP_BIN_2B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2b.bin"
    else # customer hardware 2bxox
        SOURCE_RPU_APP_BIN_1B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_1b.bin"
        SOURCE_RPU_APP_BIN_2B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_${project_variant}.bin"
    fi
    
    SOURCE_RPU_APP_RECOVERY_BIN="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_recovery.bin"
    SOURCE_RPU_SBL_BIN="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_sbl.bin"
    SOURCE_RPU_SBL_PKG="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/sbl.pkg"

    SOURCE_STATIC_BIN_1B="${ROOT_RPU_BIN_PATH}/static_config_1b.bin"
    TARGET_STATIC_BIN_1B="${PF_SDK_ROOT}/hbbin/static_config/static_config_1b.bin"

    SOURCE_STATIC_BIN_2B="${ROOT_RPU_BIN_PATH}/static_config_2b.bin"
    TARGET_STATIC_BIN_2B="${PF_SDK_ROOT}/hbbin/static_config/static_config_2b.bin"  

    SOURCE_STATIC_BIN_1BB_B2="${ROOT_RPU_BIN_PATH}/static_config_1bb_b2.bin"
    TARGET_STATIC_BIN_1BB_B2="${PF_SDK_ROOT}/hbbin/static_config/static_config_1bb_b2.bin"

    SOURCE_STATIC_BIN_2B_B1="${ROOT_RPU_BIN_PATH}/static_config_2b_b1.bin"
    TARGET_STATIC_BIN_2B_B1="${PF_SDK_ROOT}/hbbin/static_config/static_config_2b_b1.bin"  

    SOURCE_STATIC_BIN_2BB_B2="${ROOT_RPU_BIN_PATH}/static_config_2bb_b2.bin"
    TARGET_STATIC_BIN_2BB_B2="${PF_SDK_ROOT}/hbbin/static_config/static_config_2bb_b2.bin"     

    SOURCE_STATIC_BIN_2BB_B2_SVC="${ROOT_RPU_BIN_PATH}/static_config_2bb_b2_svc.bin"
    TARGET_STATIC_BIN_2BB_B2_SVC="${PF_SDK_ROOT}/hbbin/static_config/static_config_2bb_b2_svc.bin"

    SOURCE_STATIC_BIN_2BB_B1_SVC="${ROOT_RPU_BIN_PATH}/static_config_2bb_b1_svc.bin"
    TARGET_STATIC_BIN_2BB_B1_SVC="${PF_SDK_ROOT}/hbbin/static_config/static_config_2bb_b1_svc.bin"          

    TARGET_RPU_APP_BIN_1B=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_1B_B0_V1.0.bin
    TARGET_RPU_APP_BIN_2B=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_2B_B0_V1.0.bin
    TARGET_RPU_APP_BIN_1BB2=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_1BB_B2_V1.0.bin
    TARGET_RPU_APP_BIN_2BB2=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_2BB_B2_V1.0.bin
    TARGET_RPU_APP_BIN_2B_B_B1_SVC=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_2B_B1_SVC_V1.0.bin
    TARGET_RPU_APP_BIN_2B_B_B2_SVC=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_2BB_B2_SVC_V1.0.bin    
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

    copy_bin ${SOURCE_STATIC_BIN_1B} ${TARGET_STATIC_BIN_1B}
    copy_bin ${SOURCE_STATIC_BIN_2B} ${TARGET_STATIC_BIN_2B}

    copy_bin ${SOURCE_STATIC_BIN_1BB_B2} ${TARGET_STATIC_BIN_1BB_B2}
    copy_bin ${SOURCE_STATIC_BIN_2BB_B2} ${TARGET_STATIC_BIN_2BB_B2}    

    copy_bin ${SOURCE_STATIC_BIN_2BB_B1_SVC} ${TARGET_STATIC_BIN_2BB_B1_SVC}
    copy_bin ${SOURCE_STATIC_BIN_2BB_B2_SVC} ${TARGET_STATIC_BIN_2BB_B2_SVC}

    copy_bin ${SOURCE_STATIC_BIN_2B_B1} ${TARGET_STATIC_BIN_2B_B1}

    if [ "$CUSTOMER" = "ppj_fvg4" ]; then
        copy_bin ${SOURCE_RPU_APP_BIN_1BB2} ${TARGET_RPU_APP_BIN_1BB2}
        copy_bin ${SOURCE_RPU_APP_BIN_2BB2} ${TARGET_RPU_APP_BIN_2BB2}
        copy_bin ${SOURCE_RPU_APP_BIN_2B_B_B1_SVC} ${TARGET_RPU_APP_BIN_2B_B_B1_SVC}
        copy_bin ${SOURCE_RPU_APP_BIN_2B_B_B2_SVC} ${TARGET_RPU_APP_BIN_2B_B_B2_SVC}        
    elif [ "$CUSTOMER" = "cpj_jetour" ]; then
        copy_bin ${SOURCE_RPU_APP_BIN_1BB2} ${TARGET_RPU_APP_BIN_1BB2}
    elif [ "$CUSTOMER" = "cpj_gwm" ]; then
        copy_bin ${SOURCE_RPU_APP_BIN_1BB2} ${TARGET_RPU_APP_BIN_1BB2}
    fi
    
    copy_bin ${SOURCE_RPU_APP_RECOVERY_BIN} ${TARGET_RPU_APP_RECOVERY_BIN}
    copy_bin ${SOURCE_RPU_APP_RECOVERY_BIN} ${TARGET_CUST_APP_RECOVERY_BIN}
    
    #copy sbl bin and pkg file which supports both 1box amd 2 box
    copy_bin ${SOURCE_RPU_SBL_BIN} ${TARGET_RPU_SBL_BIN}
    copy_bin ${SOURCE_RPU_SBL_BIN} ${TARGET_CUST_SBL_BIN}
    copy_bin ${SOURCE_RPU_SBL_PKG} ${TARGET_RPU_SBL_PKG}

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
