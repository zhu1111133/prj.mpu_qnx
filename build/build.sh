#!/bin/bash
set -e

source ${ROOT_PATH}/.devcontainer/post-start-command.sh

export ROOT_PATH=$(pwd)
export ROOT_BUILD_PATH=${ROOT_PATH}/build

source ${ROOT_BUILD_PATH}/core/early_common_init.sh

print_usage () {
    echo -en "BUild Linux/QNX image or application\n"
    echo -en "Use -c to delete the build folder\n"
    echo -en "Use -t to define the build type. debug/release (default: debug)\n"
    echo -en "Use -P to define the vendor. bjev/jetour\n"
    echo -en "Use -v to define the vehicle variant which you want to build. D01/D02 (default: D01)\n"
    echo -en "Use -b to define the hardware type. A0/B0 release (default: A0)\n"
    echo -en "Use -s to define the scenario type. standard/dv/pv/pmt/demo/getk release (default: standard)\n"
    echo -en "Use -m to define the build module.  all means overall build (default: all)\n"
    echo -en "Use -a to define the target architecture. aarch64/x86_64 (defalt: aarch64)\n"
    echo -en "Use -O to define whether build OTA package\n"
    echo -en "Use -D to define whether build disk image\n"
    echo -en "Use -R to define whether build recovery image\n"
    echo -en "Use -U to define whether build ufs image\n"
    echo -en "Use -M to define compile modules only\n"
    echo -en "Use -l to list all modules\n"
    echo -en "Use -F to defile whether build firmware image"
    echo -en "Use -p to define the pincode of smartcard.\n"
    echo -en "Use -H to define whether build on host(without docker) environment.\n"
    echo -en "Use -Q to define whether enable/disable QTD (default:disable)\n"
    echo -en "Use -A to build appsdk.7z\n"
}

post_build()
{
    FILE_NAME=$(basename "${GPT_CONFIG}")
    echo "gpt file name: ${FILE_NAME}"

    cp "${PRODUCT_IMAGE_DIR}/${FILE_NAME}" "${PRODUCT_IMAGE_DIR}/ota_tools/gpt.json"

    if [ "$BUILD_FIRMWARE" = true ]; then
         
         echo "BUILD_FIRMWARE is  true, do firmware update."
         ESM_CUSTOMER=${RB_CUSTOMER_NAME%"_qnx"}
         SWITCH_BIN_PATH=$(echo "${ESM_CUSTOMER}_${VEHICLE_TYPE}" | tr '[:upper:]' '[:lower:]')
         SWITCH_FIRMWARE_DIR=" ${ROOT_PATH}/3rdparty/firmware/eth_switch/${SWITCH_BIN_PATH}/release"
         echo "SWITCH_FIRMWARE_DIR: ${SWITCH_FIRMWARE_DIR}"
         if [[ $RB_CUSTOMER_NAME == *_qnx ]]; then
            echo "qnx"
            cd ${ROOT_PATH}/tools_qnx/package_generate
            ./update_backupfs.sh -I ${PRODUCT_IMAGE_DIR} -E ${SWITCH_FIRMWARE_DIR} -T ${ROOT_PATH}/chipcode/j6e_sdk_qnx/build_tools/Compiler/qnx800/qnxsdp-env.sh
         elif [[ -d "${ROOT_PATH}/tools_linux" ]]; then
            echo "linux"
            cd ${ROOT_PATH}/tools_linux/package_generate
            ./update_backupfs.sh -I ${PRODUCT_IMAGE_DIR} -E ${SWITCH_FIRMWARE_DIR}
         else
            echo "linux"
            cd ${ROOT_PATH}/tools/package_generate
            ./update_backupfs.sh -I ${PRODUCT_IMAGE_DIR} -E ${SWITCH_FIRMWARE_DIR}
         fi
    else
        echo "BUILD_FIRMWARE is not true, skipping firmware update."
        exit 0
    fi
}

init_early_variables

#initialize parameters
initialize_parameters

function buildinfo(){
   cd ${ROOT_PATH}
   echo ${ROOT_PATH}
   ./tools-bosch-shared/buildinfo/gen_buildinfo.sh
   ./tools-bosch-shared/buildinfo/buildinfo.sh add BUILD_MODE "${BUILD_MODE}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add CUSTOMER "${CUSTOMER}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add BUILD_TYPE "${BUILD_TYPE}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add VEHICLE_TYPE "${VEHICLE_TYPE}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add HARDWARE_TYPE "${HARDWARE_TYPE}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add BUILD_TAG "${BUILD_TAG}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add PROJECT_ID "${PROJECT_ID}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add RCORE_VERSION "${buildinfo_mcu}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add RCORE_TAG "${buildtag_mcu}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER "${VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add SYSTEM_SUPPLIER_IDENTIFIER "${SYSTEM_SUPPLIER_IDENTIFIER}"
   
    if [ -n "${PART_BUILD_WITH_KMS_KEYS_IN}" ] && [ "${PART_BUILD_WITH_KMS_KEYS_IN}" = "y" ]; then
      ./tools-bosch-shared/buildinfo/buildinfo.sh add PART_BUILD_WITH_KMS_KEYS "TRUE"
      else
      ./tools-bosch-shared/buildinfo/buildinfo.sh add PART_BUILD_WITH_KMS_KEYS "FALSE"
    fi

    if [ -n "${QTD_STATUS}" ] && [ "${QTD_STATUS}" = "enable" ]; then
      ./tools-bosch-shared/buildinfo/buildinfo.sh add QTD_ENABLE "yes"
    else
      ./tools-bosch-shared/buildinfo/buildinfo.sh add QTD_ENABLE "no"
    fi
}

#opt
#echo $OPTIND
while getopts :t:P:v:b:s:m:a:Q:AhclODMFRUHp: OPT
do
    case $OPT in
        h)
            print_usage
            exit 0
            ;;
        c)
            CLEAN=true
            ;;
        l)
            LIST=true
            ;;
        t)
            BUILD_TYPE=$OPTARG
            ;;
        P)
            CUSTOMER=$OPTARG
            ;;
        v)
            VEHICLE_TYPE=$OPTARG
            ;;
        b)
            HARDWARE_TYPE=$OPTARG
            ;;
        s)
            SCENARIO_TYPE=$OPTARG
            ;;
        m)
            MODULE_TYPE=$OPTARG
            ;;
        a)
            TARGET_ARCHITECTURE=$OPTARG
            ;;
        O)
            BUILD_HR_OTAPKG=true
            ;;
        D)
            BUILD_DISK_IMG=true
            ;;
        M)
            BUILD_MODULES_ONLY=true
            ;;
        F)
            BUILD_FIRMWARE=true
            ;;
        R)
            BUILD_RECOVERY_IMG=true
            ;;
        U)
            BUILD_UFS_IMG=true
            ;;
        p)
            PART_BUILD_WITH_KMS_KEYS_IN="y"
            ;;
        H)
            BUILD_WITH_DOCKER=false
            ;;
        Q)
            QTD_STATUS=$OPTARG
            ;;
        A)
            BUILD_APPSDK_TAR=true
        ;;
        ?)
            echo "ERROR: unknown parameter \"$OPT\""
            exit 1
            ;;
    esac
done
# seting parameter VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER
if [ -z "${VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER}" ]; then
  VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER="00.00.00"
fi

#setting parameter SYSTEM_SUPPLIER_IDENTIFIER
if [ -z "${SYSTEM_SUPPLIER_IDENTIFIER}" ]; then
  SYSTEM_SUPPLIER_IDENTIFIER="1ME"
fi
buildinfo
check_parameter_valid
if [ $? -ne 0 ]; then
    exit 1
fi

#copy rpu bin


source ${ROOT_BUILD_PATH}/core/main_build.sh

main_setup
if [ $? -ne 0 ]; then
    echo "Setup build environment failed."
    exit 1
fi

main_build
if [ $? -ne 0 ]; then
    echo "Build is failed."
    exit 1
else
    echo "Build is completed successfully."
fi

post_build || { echo "ERROR: Failed to run post_build"; exit 1; }



