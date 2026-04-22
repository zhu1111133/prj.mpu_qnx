#!/bin/bash

echo "Build VRTE package..."

. core-utils.sh

SUDO_CMD=()

init_privilege_mode()
{
    if [ "$(id -u)" -eq 0 ]; then
        SUDO_CMD=()
        return 0
    fi

    if sudo -n true 2>/dev/null; then
        SUDO_CMD=(sudo -n)
        return 0
    fi

    echo "ERROR: sudo non-interactive access is required for metadata-preserving install copy." >&2
    return 1
}

run_or_sudo()
{
    "${SUDO_CMD[@]}" "$@"
    return $?
}

ensure_dir()
{
    run_or_sudo mkdir -p "$1"
}

copy_any()
{
    local src="$1"
    local dst="$2"
    echo "Copying $src to $dst"
    # -a preserves mode, ownership, timestamps, links, and directories recursively.
    run_or_sudo cp -a -- "$src" "$dst"
}

copy_glob_any()
{
    local pattern="$1"
    local dst="$2"
    local matches=()

    shopt -s nullglob
    matches=( $pattern )
    shopt -u nullglob

    if [ ${#matches[@]} -eq 0 ]; then
        return 0
    fi

    for m in "${matches[@]}"; do
        copy_any "$m" "$dst"
    done
}

function install_package()
{
    ensure_dir "${TARGET_DEPLOY_DIR}/opt/vrte/etc"
    ensure_dir "${RB_INSTALL_PATH}/opt"
    copy_any "${ROOT_PROJECT_PATH}/buildinfo.txt" "${RB_INSTALL_PATH}/opt/"
    copy_any "$OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte" "${RB_INSTALL_PATH}/opt/."

    # copy ecu-cfg files of diag_app
    ensure_dir "${RB_INSTALL_PATH}/opt/app/diag_app/"
    copy_any "$OUT_DIR/_bin_$VRTEB_ARCH/opt/app/diag_app/." "${RB_INSTALL_PATH}/opt/app/diag_app/"
    # copy ecu-cfg files of ota_app
    ensure_dir "${RB_INSTALL_PATH}/opt/app/ota_app/"
    copy_any "$OUT_DIR/_bin_$VRTEB_ARCH/opt/app/ota_app/." "${RB_INSTALL_PATH}/opt/app/ota_app/"
    # copy ecu-cfg files of aracom_gateway
    ensure_dir "${RB_INSTALL_PATH}/opt/app/aracom_gateway/"
    copy_any "$OUT_DIR/_bin_$VRTEB_ARCH/opt/app/aracom_gateway/." "${RB_INSTALL_PATH}/opt/app/aracom_gateway/"
    # copy ecu-cfg files of persistency_manager
    ensure_dir "${RB_INSTALL_PATH}/opt/app/persistency_manager/"
    copy_any "$OUT_DIR/_bin_$VRTEB_ARCH/opt/app/persistency_manager/." "${RB_INSTALL_PATH}/opt/app/persistency_manager/"
    
    echo "End of Installing VRTE application target files to ${RB_INSTALL_PATH}/opt/vrte/"

    if [ [ "$RB_BUILD_TYPE" == "release" || "$RB_BUILD_TYPE" == "debug" ] ]; then
        copy_any "arch/$TARGET_ARCHITECTURE/release/startup.sh" "${RB_INSTALL_PATH}/opt/vrte/etc/startup.sh"
    # else
    #     copy_any "arch/$TARGET_ARCHITECTURE/startup.sh" "${RB_INSTALL_PATH}/opt/vrte/etc/startup.sh"
    fi
    
    if [ -f "arch/$TARGET_ARCHITECTURE/init_$RB_CUSTOMER_NAME.sh" ]; then
        copy_any "arch/$TARGET_ARCHITECTURE/init_$RB_CUSTOMER_NAME.sh" "${RB_INSTALL_PATH}/opt/init.sh"
    else
        copy_any "arch/$TARGET_ARCHITECTURE/init.sh" "${RB_INSTALL_PATH}/opt/init.sh"
    fi

    echo "copied startup.sh and init.sh to ${RB_INSTALL_PATH}/opt/vrte/etc/ and ${RB_INSTALL_PATH}/opt/ respectively"

    # if ip_config override files available?
    if [ -d "ip_config_override/$RB_CUSTOMER_NAME" ]; then
        if [ -d "ip_config_override/${RB_CUSTOMER_NAME}/${PROJECT_VARIANT}" ]; then
            echo "Customer $RB_CUSTOMER_NAME has special ip_config_override files, copy them to opt folder."
            copy_glob_any "ip_config_override/${RB_CUSTOMER_NAME}/${PROJECT_VARIANT}/*" "${RB_INSTALL_PATH}/opt/"
        else
            echo "Customer $RB_CUSTOMER_NAME has ip_config_override files, copy them to opt folder."
            copy_glob_any "ip_config_override/${RB_CUSTOMER_NAME}/*" "${RB_INSTALL_PATH}/opt/"
        fi
    fi
    echo "copied ip_config_override files to ${RB_INSTALL_PATH}/opt/"

    # copy "ip_config_override.txt" as how to
    if [ -f "ip_config_override/ip_config_override.txt" ]; then
        copy_any "ip_config_override/ip_config_override.txt" "${RB_INSTALL_PATH}/opt/ip_config_override.txt"
    fi

    #DV_ test variant overrides the init.sh
    if [ "$DV_TEST" = "y" ]; then
        if [ "$RB_CUSTOMER_NAME" = "cpj_chery" ]; then
            copy_any -f arch/$TARGET_ARCHITECTURE/init_dv.sh ${RB_INSTALL_PATH}/opt/init.sh
            ensure_dir -p ${RB_INSTALL_PATH}/opt/camera_dv_test/
            copy_any -rfP "${ROOT_PROJECT_PATH}/test/camera_dv_test_cpj_chery_e0va/." "${RB_INSTALL_PATH}/opt/camera_dv_test/"
        else
            copy_any -f arch/$TARGET_ARCHITECTURE/init_dv.sh ${RB_INSTALL_PATH}/opt/init.sh
            ensure_dir -p ${RB_INSTALL_PATH}/opt/camera_dv_test/
            copy_any -rfP "${ROOT_PROJECT_PATH}/test/camera_dv_test/." "${RB_INSTALL_PATH}/opt/camera_dv_test/"
        fi
    fi

    echo "End of Installing VRTE target files to ${RB_INSTALL_PATH}/opt/vrte/"
}

function update_software_version()
{   
    if [[ "$CONSUME_MCU_BINS_FROM_CONAN" == "False" ]]; then
        if [ "$DV_TEST" = "y" ]; then
            HEADER_FILE="../../../mcubin/${RB_CUSTOMER_NAME}_dv/build_version_info.h"
        elif [ "$SERIES" = "true" ]; then
            HEADER_FILE="../../../mcubin/${RB_CUSTOMER_NAME}_series/build_version_info.h"
        else
            HEADER_FILE="../../../mcubin/${RB_CUSTOMER_NAME}/build_version_info.h"
        fi
    else
        HEADER_FILE="${APP_1B_MCU_BIN_PATH}/vInfo.h"
    fi
    if [ -f "$HEADER_FILE" ]; then
        MCU_commit=$(grep "RBVINFO_BUILD_GIT_COMMIT_ID" "$HEADER_FILE" \
        | sed -E "s/.*\{(.*)\}.*/\1/" \
        | tr -d " ',")
    fi
    MPU_commit="${MPU_commit:-$(git rev-parse HEAD | cut -c1-12)}"
    # TODO Optimize the format of the software version number, "base version + commit id"
    ID_NAME=$(id -u -n)
    sw_version="$ID_NAME@$(hostname) "
    if [ -n "${SW_version}" ]; then
        sw_version="${SW_version}"
    fi
	version="$ID_NAME@$(hostname) ${HR_TARGET_MODE}"
	if [ -n "${TAG_NAME}" ]; then
		version="${TAG_NAME} ${HR_TARGET_MODE}"
	fi
    if [ "$qnx" = "y" ]; then
        if [ ! -d "${TARGET_DEPLOY_DIR}/opt" ]; then
            mkdir -p "${TARGET_DEPLOY_DIR}"/opt
        fi
        echo "SDK version:    ${version}"     > "${TARGET_DEPLOY_DIR}"/opt/version
        echo "SW_Version: ${sw_version}" >> "${TARGET_DEPLOY_DIR}"/opt/version
        echo "MCU_commit: ${MCU_commit}" >> "${TARGET_DEPLOY_DIR}"/opt/version
        echo "MPU_commit: ${MPU_commit}" >> "${TARGET_DEPLOY_DIR}"/opt/version
    fi    
}

function all()
{
    echo "Start building all ..."
    TARGET_ARCHITECTURE=$RB_TARGET_ARCHITECTURE

    ./do_build.sh

    if [ $? -eq 0 ]; then
        update_software_version
        install_package
    fi
}

function clean()
{
    echo "Clean the build ..."
    if [ -d $OUT_DIR ]; then
        rm -rf $OUT_DIR
    fi
    if [ -d ./_log ]; then
        rm -rf ./_log
    fi
}

cd $(dirname $0)

current_path=`pwd`
relative_path=${current_path#${ROOT_PATH}/}
export OUT_DIR="${OUTPUT_BUILD_DIR}/${relative_path}"
echo "${OUT_DIR} out of source build"
mkdir -p ${OUT_DIR}

echo "$HR_TOP_DIR/out/tmp_environment_variables.sh"


if [ -e $HR_TOP_DIR/out/tmp_environment_variables.sh ]; then
	echo "source tmp environment variables ..."
	source $HR_TOP_DIR/out/tmp_environment_variables.sh
fi

init_privilege_mode || exit 1


cmd=$1
if [ "$cmd" = "clean" ]; then
	echo "start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "start to vrte"
	all
fi


