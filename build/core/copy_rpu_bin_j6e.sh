#!/bin/bash
set -e
copy_rpu_bin () {
    if [[ $RB_CUSTOMER_NAME == *_qnx ]]; then
        ROOT_RPU_BIN_PATH="${ROOT_PATH}/mcubin_qnx"
        CUSTOMER=${RB_CUSTOMER_NAME%"_qnx"}
    else
        ROOT_RPU_BIN_PATH="${ROOT_PATH}/mcubin"
    fi
    if [[ $RB_CUSTOMER_NAME == "dongfeng" ]]; then
        CUSTOMER='df'
    fi
    echo "rb_customer name is:$RB_CUSTOMER_NAME"
    echo "customer name is:$CUSTOMER"
    VEHICLE_RPU_BIN_PATH=$(echo "${CUSTOMER}_${VEHICLE_TYPE}" | tr '[:upper:]' '[:lower:]')
    RPU_BIN_IMAGE_NAME=$(echo "rpu_${CUSTOMER}_${VEHICLE_TYPE}" | tr '[:upper:]' '[:lower:]')

    SOURCE_RPU_APP_BIN="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app.bin"
    SOURCE_RPU_APP_RECOVERY_BIN="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_recovery.bin"
    SOURCE_RPU_SBL_BIN="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_sbl.bin"
    TARGET_RPU_APP_BIN=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6E_Midtrim_A.bin
    TARGET_RPU_APP_RECOVERY_BIN=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6E_Midtrim_A_recovery.bin
    TARGET_RPU_SBL_BIN=${PF_SDK_ROOT}/hbbin/mcubin/sbl/${BUILD_TYPE}/middletrim_rpu_sbl.bin
    TARGET_CUST_APP_BIN=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/${RPU_BIN_IMAGE_NAME}_app.bin
    TARGET_CUST_APP_RECOVERY_BIN=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/${RPU_BIN_IMAGE_NAME}_app_recovery.bin
    TARGET_CUST_SBL_BIN=${PF_SDK_ROOT}/hbbin/mcubin/sbl/${BUILD_TYPE}/${RPU_BIN_IMAGE_NAME}_sbl.bin
    echo "root path is :${ROOT_PATH}"
    echo "CUSTOMER:${CUSTOMER}"
    echo "VEHICLE_TYPE:${VEHICLE_TYPE}"
    copy_bin ${SOURCE_RPU_APP_BIN} ${TARGET_RPU_APP_BIN}
    copy_bin ${SOURCE_RPU_APP_BIN} ${TARGET_CUST_APP_BIN}
    
    copy_bin ${SOURCE_RPU_APP_RECOVERY_BIN} ${TARGET_RPU_APP_RECOVERY_BIN}
    copy_bin ${SOURCE_RPU_APP_RECOVERY_BIN} ${TARGET_CUST_APP_RECOVERY_BIN}
    
    copy_bin ${SOURCE_RPU_SBL_BIN} ${TARGET_RPU_SBL_BIN}
    copy_bin ${SOURCE_RPU_SBL_BIN} ${TARGET_CUST_SBL_BIN}
    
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
