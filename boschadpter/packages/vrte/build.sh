#!/bin/bash

echo "Build VRTE package..."

. core-utils.sh

function install_package()
{
    mkdir -p ${TARGET_DEPLOY_DIR}/opt/vrte/etc
    cp ${ROOT_PROJECT_PATH}/buildinfo.txt ${RB_INSTALL_PATH}/opt/
    mkdir -p ${RB_INSTALL_PATH}/opt/vrte/dev-aap-dlt/etc/
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/ara-timesync ${RB_INSTALL_PATH}/opt/vrte/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/crypto_daemon ${RB_INSTALL_PATH}/opt/vrte/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/dev-aap-dlt/bin ${RB_INSTALL_PATH}/opt/vrte/dev-aap-dlt/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/dev-aap-dlt/etc/ecu-cfg ${RB_INSTALL_PATH}/opt/vrte/dev-aap-dlt/etc/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/dev-aap-dlt/etc/dlt_message_filter.conf ${RB_INSTALL_PATH}/opt/vrte/dev-aap-dlt/etc/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/dev-aap-dlt/etc/dlt-qnx-system.conf ${RB_INSTALL_PATH}/opt/vrte/dev-aap-dlt/etc/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/dev-aap-dlt/etc/dlt.conf ${RB_INSTALL_PATH}/opt/vrte/dev-aap-dlt/etc/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/dev-aap-dlt/etc/dlt_gateway.conf ${RB_INSTALL_PATH}/opt/vrte/dev-aap-dlt/etc/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/dev-aap-dlt/etc/dlt-slog2ctxt.json ${RB_INSTALL_PATH}/opt/vrte/dev-aap-dlt/etc/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/dia-diagnostic-manager ${RB_INSTALL_PATH}/opt/vrte/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/etc ${RB_INSTALL_PATH}/opt/vrte/.
    mkdir -p ${RB_INSTALL_PATH}/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/exm-aap-execution-manager/bin                                                  ${RB_INSTALL_PATH}/opt/vrte/exm-aap-execution-manager/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/exm__prp_class1_SWCL_flatcfg.bin         ${RB_INSTALL_PATH}/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/log_rb_exmd__prp_class1_SWCL_flatcfg.bin ${RB_INSTALL_PATH}/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/phm_rb_exmd__prp_class1_SWCL_flatcfg.bin ${RB_INSTALL_PATH}/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/lib ${RB_INSTALL_PATH}/opt/vrte/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/nm-network-manager ${RB_INSTALL_PATH}/opt/vrte/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/prp-os-addons ${RB_INSTALL_PATH}/opt/vrte/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/rb-aptpd2 ${RB_INSTALL_PATH}/opt/vrte/.
    # commenting below line since the file is not generated
    # rm "$OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/rb-com/etc/ecu-cfg/someip_publisher_process__prp_class1_SWCL_flatcfg.bin"
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/rb-com ${RB_INSTALL_PATH}/opt/vrte/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/saf-aap-platform-health-management ${RB_INSTALL_PATH}/opt/vrte/.
    mkdir -p ${RB_INSTALL_PATH}/opt/vrte/stm-project/bin
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/stm-project/lib ${RB_INSTALL_PATH}/opt/vrte/stm-project/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/stm-project/etc ${RB_INSTALL_PATH}/opt/vrte/stm-project/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/stm-project/bin/rb-stm-shutdown-os ${RB_INSTALL_PATH}/opt/vrte/stm-project/bin/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/stm-project/bin/rb-stm ${RB_INSTALL_PATH}/opt/vrte/stm-project/bin/.
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/vrte/usr ${RB_INSTALL_PATH}/opt/vrte/.

    # copy ecu-cfg files of diag_app
    mkdir -p ${RB_INSTALL_PATH}/opt/app/diag_app/
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/app/diag_app/* ${RB_INSTALL_PATH}/opt/app/diag_app/
    # copy ecu-cfg files of ota_app
    mkdir -p ${RB_INSTALL_PATH}/opt/app/ota_app/
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/app/ota_app/* ${RB_INSTALL_PATH}/opt/app/ota_app/
    # copy ecu-cfg files of aracom_gateway
    mkdir -p ${RB_INSTALL_PATH}/opt/app/aracom_gateway/
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/app/aracom_gateway/* ${RB_INSTALL_PATH}/opt/app/aracom_gateway/
    # copy ecu-cfg files of persistency_manager
    mkdir -p ${RB_INSTALL_PATH}/opt/app/persistency_manager/
    cp -rfP $OUT_DIR/_bin_$VRTEB_ARCH/opt/app/persistency_manager/* ${RB_INSTALL_PATH}/opt/app/persistency_manager/

    cp -f arch/$TARGET_ARCHITECTURE/startup.sh ${RB_INSTALL_PATH}/opt/vrte/etc/startup.sh
    
    if [ -f "arch/$TARGET_ARCHITECTURE/init_$RB_CUSTOMER_NAME.sh" ]; then
        cp -f arch/$TARGET_ARCHITECTURE/init_$RB_CUSTOMER_NAME.sh ${RB_INSTALL_PATH}/opt/init.sh
    else
        cp -f arch/$TARGET_ARCHITECTURE/init.sh ${RB_INSTALL_PATH}/opt/init.sh
    fi

    # if ip_config override files available?
    if [ -d "ip_config_override/$RB_CUSTOMER_NAME" ]; then
        if [ -d "ip_config_override/${RB_CUSTOMER_NAME}/${PROJECT_VARIANT}" ]; then
            echo "Customer $RB_CUSTOMER_NAME has special ip_config_override files, copy them to opt folder."
            cp ip_config_override/${RB_CUSTOMER_NAME}/${PROJECT_VARIANT}/* ${RB_INSTALL_PATH}/opt/
        else
            echo "Customer $RB_CUSTOMER_NAME has ip_config_override files, copy them to opt folder."
            cp ip_config_override/${RB_CUSTOMER_NAME}/* ${RB_INSTALL_PATH}/opt/
        fi
    fi

    # copy "ip_config_override.txt" as how to
    if [ -f "ip_config_override/ip_config_override.txt" ]; then
        cp -f ip_config_override/ip_config_override.txt ${RB_INSTALL_PATH}/opt/ip_config_override.txt
    fi

    #DV_ test variant overrides the init.sh
    if [ "$DV_TEST" = "y" ]; then
        if [ "$RB_CUSTOMER_NAME" = "cpj_chery" ]; then
            cp -f arch/$TARGET_ARCHITECTURE/init_dv.sh ${RB_INSTALL_PATH}/opt/init.sh
            mkdir -p ${RB_INSTALL_PATH}/opt/camera_dv_test/
            cp -rfP "${ROOT_PROJECT_PATH}/chipcode/j6b_sdk/rb/test_sample/2_box/camera_dv_test_Chery/." "${RB_INSTALL_PATH}/opt/camera_dv_test/"
        else
            cp -f arch/$TARGET_ARCHITECTURE/init_dv.sh ${RB_INSTALL_PATH}/opt/init.sh
            mkdir -p ${RB_INSTALL_PATH}/opt/camera_dv_test/
            cp -rfP "${ROOT_PROJECT_PATH}/test/camera_dv_test/." "${RB_INSTALL_PATH}/opt/camera_dv_test/"
        fi
    fi
}

function update_software_version()
{   
    HEADER_FILE=""

    if [[ "${DV_VARIANT:-}" == "true" ]]; then
        for p in \
            "${DV_APP_1BB_B2_MCU_BIN_PATH:-}" \
            "${DV_APP_2BB_B2_MCU_BIN_PATH:-}"
        do
            if [[ -n "$p" && -f "$p/vInfo.h" ]]; then
                HEADER_FILE="$p/vInfo.h"
                break
            fi
        done

    elif [[ "${SERIES:-}" == "true" ]]; then
        for p in \
            "${SERIES_1BB_B2_MCU_BIN_PATH:-}" \
            "${SERIES_2BB_B2_MCU_BIN_PATH:-}"
        do
            if [[ -n "$p" && -f "$p/vInfo.h" ]]; then
                HEADER_FILE="$p/vInfo.h"
                break
            fi
        done

    else
        for p in \
            "${APP_1B_MCU_BIN_PATH:-}" \
            "${APP_2B_MCU_BIN_PATH:-}" \
            "${APP_1BB_B2_MCU_BIN_PATH:-}" \
            "${APP_2BB_B2_MCU_BIN_PATH:-}"
        do
            if [[ -n "$p" && -f "$p/vInfo.h" ]]; then
                HEADER_FILE="$p/vInfo.h"
                break
            fi
        done
    fi

    if [[ -z "$HEADER_FILE" ]]; then
        echo "[ERROR] vInfo.h not found in any Conan MCU bin path"
        exit 1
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

cmd=$1
if [ "$cmd" = "clean" ]; then
	echo "start to clean"
	clean
elif [ "$cmd" = "all" ]; then
	echo "start to vrte"
	all
fi


