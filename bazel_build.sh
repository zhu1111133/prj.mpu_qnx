#!/bin/bash
set -e
export ROOT_PATH=$(pwd)
export ROOT_BUILD_PATH=${ROOT_PATH}/build
export SERIES

source ${ROOT_BUILD_PATH}/core/bazel/early_common_init.sh

init_early_variables

#initialize parameters
initialize_parameters


print_usage () {
    echo -en "Build QNX image or application\n"
    echo -en "Use -c to delete the build folder\n"
    echo -en "Use -t to define the build type. debug/release (default: debug)\n"
    echo -en "Use -P to define the Customer Name. ppj_fvg4\n"
    echo -en "Use -m to define the build module.  all means overall build (default: all)\n"
    echo -en "Use -a to define the target architecture. aarch64/x86_64 (defalt: aarch64)\n"
    echo -en "Use -M to define compile modules only\n"
    echo -en "Use -l to list all modules\n"
    echo -en "Use -d to define dv_variant build. true/false (default: false)\n"
    echo -en "Use -b to define series build true/false (default: false)\n"
    echo -en "Use -v to define sw release version. FVG4_2512.4.1_J6B (default: develop)\n"
    echo -en "Use -O to define the HR OTA package type (default: false)\n"
    echo -en "Use -p to define the Bazel platform config. qnx_aarch64/linux_aarch64 (default: qnx_aarch64)\n"
    echo -en "Use -T to define the Bazel target label. e.g. //chipcode/j6b_sdk/external/cjson:cjson\n"
}

build_hr_ota_package()
{
    
    echo "Build horizon ota pkg based on images under : ${PRODUCT_IMAGE_DIR}"

    local build_type="$1"
    
    OTA_SCRIPT="${PRODUCT_IMAGE_DIR}/ota_tools/ota_pack_tool.sh"
    
    if [ -f "$OTA_SCRIPT" ]; then
        echo "Executing ota packaging tool with type: $build_type"
        
        case "$build_type" in
            full)
                bash "$OTA_SCRIPT" -c full -d "${PRODUCT_IMAGE_DIR}"
                ;;
            sys)
                bash "$OTA_SCRIPT" -c sys -d "${PRODUCT_IMAGE_DIR}"
                ;;
            full_signed)
                bash "$OTA_SCRIPT" -c full_signed -d "${PRODUCT_IMAGE_DIR}"
                ;;
            sys_signed)
                bash "$OTA_SCRIPT" -c sys_signed -d "${PRODUCT_IMAGE_DIR}"
                ;;
            asw)
                bash "$OTA_SCRIPT" -c asw -d "${PRODUCT_IMAGE_DIR}"
                ;;
            bsw)
                bash "$OTA_SCRIPT" -c bsw -d "${PRODUCT_IMAGE_DIR}"
                ;;
            asw_bsw)
                bash "$OTA_SCRIPT" -c asw_bsw -d "${PRODUCT_IMAGE_DIR}"
                ;;
            dataset)
                bash "$OTA_SCRIPT" -c dataset -d "${PRODUCT_IMAGE_DIR}"
                ;;
            mcu)
                bash "$OTA_SCRIPT" -c mcu -d "${PRODUCT_IMAGE_DIR}"
                ;;
            mcu_signed)
                bash "$OTA_SCRIPT" -c mcu_signed -d "${PRODUCT_IMAGE_DIR}"
                ;;
            *)
                echo "ERROR: Unknown ota package type: $build_type"
                echo "Available types: full, sys, full_signed, sys_signed, asw, bsw, asw_bsw, dataset, mcu, mcu_signed"
                return 1
                ;;
        esac
    else
        echo "ERROR: OTA script not found: $OTA_SCRIPT"
        return 1
    fi
}

post_build()
{
    FILE_NAME=$(basename "${GPT_CONFIG}")
    echo "gpt file name: ${FILE_NAME}"

    cp "${PRODUCT_IMAGE_DIR}/${FILE_NAME}" "${PRODUCT_IMAGE_DIR}/ota_tools/gpt.json"

    if [ "$BUILD_HR_OTAPKG" != false ]; then
        build_hr_ota_package "$BUILD_HR_OTAPKG"
    else
        echo "HR OTA package build is skipped."
    fi
}

function buildinfo(){
   cd ${ROOT_PATH}
   echo ${ROOT_PATH}
   ./tools-bosch-shared/buildinfo/gen_buildinfo.sh
   ./tools-bosch-shared/buildinfo/buildinfo.sh add BUILD_MODE "${BUILD_MODE}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add CUSTOMER "${CUSTOMER}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add CUSTOMER "${PROJECT_VARIANT}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add BUILD_TYPE "${BUILD_TYPE}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add BUILD_TAG "${BUILD_TAG}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add PROJECT_ID "${PROJECT_ID}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add RCORE_VERSION "${buildinfo_mcu}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add RCORE_TAG "${buildtag_mcu}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER "${VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER}"
   ./tools-bosch-shared/buildinfo/buildinfo.sh add SYSTEM_SUPPLIER_IDENTIFIER "${SYSTEM_SUPPLIER_IDENTIFIER}"
}

#opt
#echo $OPTIND
while getopts :t:P:v:m:a:p:T:d:s:b:hclM:O: OPT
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
        p)
            PLATFORM=$OPTARG
            ;;
        T)
            BAZEL_TARGET=$OPTARG
            ;;
        t)
            BUILD_TYPE=$OPTARG
            ;;
        P)
            CUSTOMER=$OPTARG
            ;;
        b)
            SERIES=$OPTARG
            ;;
        v)
            PROJECT_VARIANT=$OPTARG
            ;;
        m)
            MODULE_TYPE=$OPTARG
            ;;
        a)
            TARGET_ARCHITECTURE=$OPTARG
            ;;
        d)
            DV_VARIANT=$OPTARG
            ;;
        s)
            SW_VERSION=$OPTARG
            ;;
        M)
            BUILD_MODULES_ONLY=true
            ;;
        O)
            BUILD_HR_OTAPKG=$OPTARG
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

# Default Bazel platform config if not provided via -p
# Auto-detect from chipcode/j6b_sdk/out/.config
if [ -z "${PLATFORM}" ]; then
  _config_file="${ROOT_PATH}/chipcode/j6b_sdk/out/.config"
  _defconfig_dir="${ROOT_PATH}/chipcode/j6b_sdk/device/horizon/j6/defconfig"

  # Generate .config from defconfig if it doesn't exist
  if [ ! -f "$_config_file" ]; then
    if [ -z "${BUILD_TYPE}" ]; then
      BUILD_TYPE="debug"
    fi
    if [ "${DV_VARIANT}" = "true" ]; then
      _defconfig="j6b_mpc4_dvt_debug_defconfig"
    elif [ "${BUILD_TYPE}" = "release" ]; then
      _defconfig="j6b_mpc4_release_defconfig"
    else
      _defconfig="j6b_mpc4_debug_defconfig"
    fi
    if [ -f "${_defconfig_dir}/${_defconfig}" ]; then
      mkdir -p "$(dirname "$_config_file")"
      cp "${_defconfig_dir}/${_defconfig}" "$_config_file"
      echo "Generated .config from ${_defconfig}"
    fi
    unset _defconfig
  fi

  # Read platform from .config
  if [ -f "$_config_file" ]; then
    _qnx=$(grep -m1 '^export qnx=' "$_config_file" 2>/dev/null | cut -d= -f2)
    if [ "$_qnx" = "y" ]; then
      PLATFORM="qnx_aarch64"
    else
      PLATFORM="linux_aarch64"
    fi
    echo "Auto-detected PLATFORM=${PLATFORM} from $_config_file"
  else
    PLATFORM="qnx_aarch64"
    echo "Warning: $_config_file not found, defaulting to PLATFORM=${PLATFORM}"
  fi
  unset _config_file _defconfig_dir _qnx
fi


# Bazel target mapping.
# Extend support for new modules by adding one entry to each helper below.
infer_module_type() {
    local bazel_target="$1"

    case "${bazel_target}" in
        //chipcode/j6b_sdk/external*)
            echo "external"
            ;;
        //chipcode/j6b_sdk/hbbin*)
            echo "hbbin"
            ;;
        //chipcode/j6b_sdk/optee*)
            echo "optee"
            ;;
        //chipcode/j6b_sdk/uboot*)
            echo "uboot"
            ;;
        *)
            echo "all"
            ;;
    esac
}

get_default_bazel_target() {
    local module_type="$1"

    case "${module_type}" in
        all)
            echo "//chipcode/j6b_sdk:all_modules"
            ;;
        external)
            echo "//chipcode/j6b_sdk/external:external_module"
            ;;
        hbbin)
            echo "//chipcode/j6b_sdk/hbbin:hbbin_module"
            ;;
        optee)
            echo "//chipcode/j6b_sdk/optee:optee_module"
            ;;
        uboot)
            echo "//chipcode/j6b_sdk/uboot:uboot_module"
            ;;
        *)
            return 1
            ;;
    esac
}

# Infer MODULE_TYPE from the explicit Bazel target.
if [ -n "${BAZEL_TARGET}" ]; then
    MODULE_TYPE="$(infer_module_type "${BAZEL_TARGET}")"
fi

# Only set the default target when -T was not explicitly provided.
if [ -z "${BAZEL_TARGET}" ]; then
    if ! BAZEL_TARGET="$(get_default_bazel_target "${MODULE_TYPE}")"; then
        echo "ERROR: Unknown module '${MODULE_TYPE}'. Supported: all | external | hbbin | optee | uboot"
        exit 1
    fi
fi

# Set conan profile based on customer
set_conan_profile() {
    case "$CUSTOMER" in
        "ppj_fvg4")
            CONAN_PROFILE="ppj_fvg4_neutrino_armv8_qcc122_debug"
            ;;
        *)
            CONAN_PROFILE="neutrino_armv8_qcc122_debug"  # default profile
            echo "Warning: Using default conan profile for customer: $CUSTOMER"
            ;;
    esac
    echo "Using conan profile: $CONAN_PROFILE for customer: $CUSTOMER"
}

# Trigger conan step
setup_conan() {
    set_conan_profile
    echo "Installing conan dependencies with profile: $CONAN_PROFILE"
    conan install . -pr:h ./tools/conan/profiles/${CONAN_PROFILE} -of _build
    source _build/qnxsdp_setup.sh
    source _build/vrte_setup.sh
}

buildinfo
check_parameter_valid
if [ $? -ne 0 ]; then
    exit 1
fi

setup_conan

source ${ROOT_BUILD_PATH}/core/bazel/main_build.sh ${PLATFORM} ${BAZEL_TARGET} ${CUSTOMER} ${PROJECT_VARIANT}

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

if [ "${CLEAN}" != "true" ]; then
    post_build || { echo "ERROR: Failed to run post_build"; exit 1; }
fi

