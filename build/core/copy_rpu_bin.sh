#!/bin/bash
set -e
project_variant=$1

source ../../_build/mcu_bin_setup.sh

copy_rpu_bin () {
    ROOT_RPU_BIN_PATH="${ROOT_PATH}/mcubin"
    CUSTOMER=${RB_CUSTOMER_NAME}

    echo "rb_customer name is:$RB_CUSTOMER_NAME"
    echo "customer name is:$CUSTOMER"
    echo "DV_VARIANT option is: $DV_VARIANT"
    echo "Series option is: $SERIES"
    
    #choose the customer bin folder
    if [ "$DV_VARIANT" = "true" ]; then
        VEHICLE_RPU_BIN_PATH=$(echo "${CUSTOMER}_dv" | tr '[:upper:]' '[:lower:]')
        CONSUME_MCU_BINS_FROM_CONAN="False"
    elif [ "$SERIES" = "true" ]; then
        VEHICLE_RPU_BIN_PATH=$(echo "${CUSTOMER}_series" | tr '[:upper:]' '[:lower:]')
        CONSUME_MCU_BINS_FROM_CONAN="False"
    else
        VEHICLE_RPU_BIN_PATH=$(echo "${CUSTOMER}" | tr '[:upper:]' '[:lower:]')
    fi
    
    # Select project variant if customer has more than 1 variant: like cpj_nissan has three variants(l21c, pk2c, l42p)
    local prj_variant=${project_variant%%_*}
    local hw_variant=${project_variant##*_}
    if [ -z "$project_variant" ]; then 
        RPU_BIN_IMAGE_NAME=$(echo "rpu_${CUSTOMER}" | tr '[:upper:]' '[:lower:]')
    else
        if [ -z "$hw_variant" ]; then
            RPU_BIN_IMAGE_NAME=$(echo "rpu_${CUSTOMER}_${prj_variant}" | tr '[:upper:]' '[:lower:]')
        else
            RPU_BIN_IMAGE_NAME=$(echo "rpu_${CUSTOMER}_${project_variant}" | tr '[:upper:]' '[:lower:]')
        fi
    fi

    # List of source MCU bin files (input)
    if [[ "$CONSUME_MCU_BINS_FROM_CONAN" == "False" ]]; then
        # List of checked in MCU bin files
        SOURCE_RPU_APP_BIN_1B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_1b.bin"
        SOURCE_RPU_APP_BIN_2B="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2b.bin"
        SOURCE_RPU_APP_BIN_1BB2="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_1bb_b2.bin"
        SOURCE_RPU_APP_BIN_2BB2="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2bb_b2.bin"
        SOURCE_RPU_APP_BIN_1BC0="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_1bb_c0.bin"
        SOURCE_RPU_APP_BIN_2B_B_B1_SVC="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2bb_b1_svc.bin"
        SOURCE_RPU_APP_BIN_2B_B_B2_SVC="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2bb_b2_svc.bin"
        SOURCE_RPU_APP_BIN_2BB_C0="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_2bb_c0.bin"
        SOURCE_RPU_SBL_BIN="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_sbl.bin"
        SOURCE_RPU_SBL_PKG="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/sbl.pkg"
    else
        # List of Conan MCU bin files (input)
        SOURCE_RPU_APP_BIN_1B="${APP_1B_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin"
        SOURCE_RPU_APP_BIN_2B="${APP_2B_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin"
        SOURCE_RPU_SBL_BIN="${SBL_MCU_BIN_PATH}/rpu_mpc4_ghsarm_sbl.bin"
        SOURCE_RPU_SBL_PKG="${SBL_MCU_BIN_PATH}/sbl.pkg"
        SOURCE_RPU_APP_BIN_1BB2="${APP_1BB_B2_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin"
        SOURCE_RPU_APP_BIN_2BB2="${APP_2BB_B2_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin"
        SOURCE_RPU_APP_BIN_2B_B_B1_SVC="${APP_2BB_B1_SVC_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin"
        SOURCE_RPU_APP_BIN_2B_B_B2_SVC="${APP_2BB_B2_SVC_MCU_BIN_PATH}/rpu_mpc4_ghsarm_app.bin" 
    fi
    SOURCE_RPU_APP_RECOVERY_BIN="${ROOT_RPU_BIN_PATH}/${VEHICLE_RPU_BIN_PATH}/${RPU_BIN_IMAGE_NAME}_app_recovery.bin"

    # List of Target MCU bin files (output)
    TARGET_RPU_APP_BIN_1B=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_1B_B0_V1.0.bin
    TARGET_RPU_APP_BIN_2B=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_2B_B0_V1.0.bin
    TARGET_RPU_APP_BIN_1BB2=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_1BB_B2_V1.0.bin
    TARGET_RPU_APP_BIN_1BC0=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_1BB_C0_V1.0.bin
    TARGET_RPU_APP_BIN_2BB2=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_2BB_B2_V1.0.bin
    TARGET_RPU_APP_BIN_2B_B_B1_SVC=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_2B_B1_SVC_V1.0.bin
    TARGET_RPU_APP_BIN_2B_B_B2_SVC=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_2BB_B2_SVC_V1.0.bin
    TARGET_RPU_APP_RECOVERY_BIN=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6E_Midtrim_A_recovery.bin
    TARGET_RPU_SBL_BIN=${PF_SDK_ROOT}/hbbin/mcubin/sbl/${BUILD_TYPE}/J6_BootLoader_DEBUG.bin
    TARGET_RPU_SBL_PKG=${PF_SDK_ROOT}/hbbin/mcubin/sbl/${BUILD_TYPE}/sbl.pkg
    TARGET_RPU_APP_BIN_2BB2_CHERY=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_2BB_CHERY_V1.0.bin
    TARGET_RPU_APP_BIN_2BB_NISSAN_C0=${PF_SDK_ROOT}/hbbin/mcubin/mcu_product_${BUILD_TYPE}/J6B_MCU_MPC4_2BBC0_NISSAN_V1.0.bin 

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

    # Select the MCU binary corresponding to the project hardware.
    if [ "$CUSTOMER" = "ppj_fvg4" ]; then
        copy_bin ${SOURCE_RPU_APP_BIN_1BB2} ${TARGET_RPU_APP_BIN_1BB2}
        copy_bin ${SOURCE_RPU_APP_BIN_2BB2} ${TARGET_RPU_APP_BIN_2BB2}
        if [ "$DV_VARIANT" = "true" ]; then
            copy_bin ${SOURCE_RPU_APP_BIN_1BC0} ${TARGET_RPU_APP_BIN_1BC0}
        fi
        copy_bin ${SOURCE_RPU_APP_BIN_2B_B_B1_SVC} ${TARGET_RPU_APP_BIN_2B_B_B1_SVC}
        copy_bin ${SOURCE_RPU_APP_BIN_2B_B_B2_SVC} ${TARGET_RPU_APP_BIN_2B_B_B2_SVC}
    elif [ "${CUSTOMER}_${project_variant}" = "cpj_nissan_l42p" ]; then
        copy_bin ${SOURCE_RPU_APP_BIN_2BB2} ${TARGET_RPU_APP_BIN_2BB2}
        copy_bin ${SOURCE_RPU_APP_BIN_2B_B_B2_SVC} ${TARGET_RPU_APP_BIN_2B_B_B2_SVC}
        copy_bin ${SOURCE_RPU_APP_BIN_2BB_C0} ${TARGET_RPU_APP_BIN_2BB_NISSAN_C0}
    elif [ "${CUSTOMER}_${project_variant}" = "cpj_nissan_pk2c" ]; then
        copy_bin ${SOURCE_RPU_APP_BIN_1BB2} ${TARGET_RPU_APP_BIN_1BB2}
        copy_bin ${SOURCE_RPU_APP_BIN_1BC0} ${TARGET_RPU_APP_BIN_1BC0}
    elif [ "${CUSTOMER}_${project_variant}" = "cpj_chery_pf" ]; then
        copy_bin ${SOURCE_RPU_APP_BIN_2BB2} ${TARGET_RPU_APP_BIN_2BB2}
        copy_bin ${SOURCE_RPU_APP_BIN_2BB2} ${TARGET_RPU_APP_BIN_2BB2_CHERY}
    elif [ "${CUSTOMER}_${project_variant}" = "cpj_chery_e0va" ]; then
        copy_bin ${SOURCE_RPU_APP_BIN_2BB2} ${TARGET_RPU_APP_BIN_2BB2}
        copy_bin ${SOURCE_RPU_APP_BIN_2BB2} ${TARGET_RPU_APP_BIN_2BB2_CHERY}
    elif [ "${CUSTOMER}_${project_variant}" = "cpj_chery_t18d" ]; then
        copy_bin ${SOURCE_RPU_APP_BIN_2BB2} ${TARGET_RPU_APP_BIN_2BB2}
        copy_bin ${SOURCE_RPU_APP_BIN_2BB2} ${TARGET_RPU_APP_BIN_2BB2_CHERY}
    elif [ "$CUSTOMER" = "cpj_jetour" ]; then
        copy_bin ${SOURCE_RPU_APP_BIN_1BB2} ${TARGET_RPU_APP_BIN_1BB2}
    elif [ "$CUSTOMER" = "cpj_gwm" ]; then
        copy_bin ${SOURCE_RPU_APP_BIN_1BB2} ${TARGET_RPU_APP_BIN_1BB2}
    elif [ "$CUSTOMER" = "cpj_byd" ]; then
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
