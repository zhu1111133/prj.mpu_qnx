#!/bin/bash -e
cat << EOF
**********************************************************************************************************************
*                                                                                                                    *
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                  *
* The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
* All rights reserved in the event of the grant of a patent, utility model or design.                                *
*                                                                                                                    *
**********************************************************************************************************************
EOF
echo -e "Script:\t"    $0
echo -e "Date:\t"      $(date)
echo -e "Node:\t"      $(hostname)
echo -e "User:\t"      $USER
echo

domain=$1
PROJECT_PATH=$2
ROOT_DIR=$(pwd)
echo ROOT_DIR=${ROOT_DIR}

echo "Use environment variable exposed by conan"
chmod +x ./activate.sh
. activate.sh
export PATH=${VRTEB_FS_PROCESSOR_CLI_HOME}:${PATH}

if [ ${domain} == "VRTEonQNX" ]; then
    arxml_folder="arxml_class1_qemu_qnx_ar-21-11"
elif [ ${domain} == "VRTEonLinux" ]; then
    arxml_folder="arxml_class1_qemu_linux_ar-21-11"
else
    echo "ERROR: cannot find arxml folder"
    exit 1
fi

GENERATE_LOG_CHANNEL_PYTHON_SCRIPT=${PROJECT_PATH}/tests/VRTE_QT/scripts/do_generate_log_channel_test_app_json.py
ARXML_PATH=${PROJECT_PATH}/tests/VRTE_QT/config/$domain/$arxml_folder
ROOT_PATH=${ROOT_DIR}/_qt_flatcfg/_gen_bin
ECUCFG_CONFIG_GEN_DIR=${ROOT_DIR}/_qt_flatcfg/_gen_cfg
EXAMPLE_APP_LOG_JSON="log_ara_exampleapp__prp_class1_SWCL_flatcfg.json"
DIAG_MOCKAPP_LOG_JSON="log_ara_diagapp__prp_class1_SWCL_flatcfg.json"
DIAGMONITOR_MOCKAPP_LOG_JSON="log_ara_diagmonapp__prp_class1_SWCL_flatcfg.json"
PHMRECOVERY_MOCKAPP_LOG_JSON="log_ara_phmapp__prp_class1_SWCL_flatcfg.json"
ECURESETCLIENT_MOCKAPP_LOG_JSON="log_ara_ecureqapp__prp_class1_SWCL_flatcfg.json"
UPDATEREQUEST_MOCKAPP_LOG_JSON="log_ara_urproxyapp__prp_class1_SWCL_flatcfg.json"

rm -rf ${ROOT_DIR}/_qt_flatcfg ${ROOT_PATH}

function flatcfg-configuration(){
    SW_CLUSTER_NAME=prp_class1_swcl

    PACKAGES_DIR_NODE_DATA_EXM=${ROOT_PATH}/exm-aap-execution-manager/etc/ecu-cfg
    mkdir -p ${PACKAGES_DIR_NODE_DATA_EXM}
    PACKAGES_DIR_NODE_DATA_STM=${ROOT_PATH}/stm-project/etc/ecu-cfg
    mkdir -p ${PACKAGES_DIR_NODE_DATA_STM}

    PACKAGES_DIR_NODE_DATA_STM_TEST_APP=${ROOT_PATH}/stm-test-apps/etc/ecu-cfg
    mkdir -p ${PACKAGES_DIR_NODE_DATA_STM_TEST_APP}

    PACKAGES_DIR_NODE_DATA_DLT=${ROOT_PATH}/dev-aap-dlt/etc/ecu-cfg
    mkdir -p ${PACKAGES_DIR_NODE_DATA_DLT}

    PACKAGES_DIR_NODE_DATA_PHM=${ROOT_PATH}/saf-aap-platform-health-management/etc/ecu-cfg
    mkdir -p ${PACKAGES_DIR_NODE_DATA_PHM}

    PACKAGES_DIR_NODE_DATA_COM=${ROOT_PATH}/rb-com/etc/ecu-cfg
    mkdir -p ${PACKAGES_DIR_NODE_DATA_COM}

    ECUCFG_DSLS_DIR=${ROOT_DIR}/_qt_tools/ecucfgdsl/dsls
    mkdir -p ${ECUCFG_DSLS_DIR}

    echo "Generating flatcfg-configuration from ${ARXML_PATH}"
    mkdir -p ${ECUCFG_CONFIG_GEN_DIR}

    echo "Copying all dependencies's DSL files into local location to use as inputs for vrte_fs tool"
    dependencies_list=("log-ecucfg-adaptor" "exm-executionclient-lib" "phm-lib" "com-communication-manager" "dia-diagnostic-manager" "per-lib")
    dsls_path=()
    for fc in ${dependencies_list[@]}; do
        fc_dir=${ROOT_DIR}/_qt_tools/$fc/
        dsls_path+=(`find $fc_dir -name "*.ecucfgdsl"`)
        if [ -d "$fc_dir" ]; then
            echo "'$fc_dir' found, please wait ..."
        else
            echo "Warning: '$fc_dir' NOT found."
        fi
    done

    for dsl_file in ${dsls_path[@]}; do
        echo "Copying $dsl_file to $ECUCFG_DSLS_DIR"
        cp $dsl_file ${ECUCFG_DSLS_DIR}
    done
    stm_dsl=${PROJECT_PATH}/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl
    echo "Copying $stm_dsl to $ECUCFG_DSLS_DIR"
    cp $stm_dsl ${ECUCFG_DSLS_DIR}

    vrte_fs -v -b ${ARXML_PATH} -fp "**.arxml" flatbuffers -dsls ${ECUCFG_DSLS_DIR} -o ${ECUCFG_CONFIG_GEN_DIR}
    if [ $? -eq 0 ]; then
        echo "generated flatcfg-configuration files successfully"
    else
        echo "ERROR: cannot generate generate-flatcfg files"
        exit 1
    fi

    echo "Generating SOMEIP configuration - FlexibleSafety_MD_someip.json"
    vrte_fs -v -b ${ARXML_PATH} -fp "**.arxml" dsomeip -o ${ECUCFG_CONFIG_GEN_DIR}
    if [ $? -eq 0 ]; then
        echo "generated SOMEIP json file successfully"
    else
        echo "ERROR: cannot generate SOMEIP json file"
        exit 1
    fi

    echo "generating .json files of STM test apps'"
    python3 ${GENERATE_LOG_CHANNEL_PYTHON_SCRIPT} 'ara_exampleapp' 'EAPP' ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}
    python3 ${GENERATE_LOG_CHANNEL_PYTHON_SCRIPT} 'ara_diagapp' 'DIAC' ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}
    python3 ${GENERATE_LOG_CHANNEL_PYTHON_SCRIPT} 'ara_diagmonapp' 'DIAM' ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}
    python3 ${GENERATE_LOG_CHANNEL_PYTHON_SCRIPT} 'ara_phmapp' 'PHMR' ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}
    python3 ${GENERATE_LOG_CHANNEL_PYTHON_SCRIPT} 'ara_ecureqapp' 'ECUR' ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}
    python3 ${GENERATE_LOG_CHANNEL_PYTHON_SCRIPT} 'ara_urproxyapp' 'UPRP' ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}

    echo "generating .bin files"
    #EXM
    flatc -o ${PACKAGES_DIR_NODE_DATA_EXM} -b ${ECUCFG_CONFIG_GEN_DIR}/exm_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/exm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_EXM} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/log_rb_exmd__prp_class1_SWCL_flatcfg.json

    #STM
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM} -b ${ECUCFG_CONFIG_GEN_DIR}/stm_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/stm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/log_rb_stm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM} -b ${ECUCFG_CONFIG_GEN_DIR}/phm_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/phm_rb_stm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM} -b ${ECUCFG_CONFIG_GEN_DIR}/str_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/str_rb_stm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM} -b ${ECUCFG_CONFIG_GEN_DIR}/libaradiag_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/libaradiag_rb_stm__prp_class1_SWCL_flatcfg.json

    # STM Test Apps
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM_TEST_APP} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/${EXAMPLE_APP_LOG_JSON}
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM_TEST_APP} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/${DIAG_MOCKAPP_LOG_JSON}
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM_TEST_APP} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/${DIAGMONITOR_MOCKAPP_LOG_JSON}
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM_TEST_APP} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/${PHMRECOVERY_MOCKAPP_LOG_JSON}
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM_TEST_APP} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/${ECURESETCLIENT_MOCKAPP_LOG_JSON}
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM_TEST_APP} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/${UPDATEREQUEST_MOCKAPP_LOG_JSON}

    #DLT
    flatc -o ${PACKAGES_DIR_NODE_DATA_DLT} -b ${ECUCFG_CONFIG_GEN_DIR}/dltd_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/flexiblesafety/dltd__FlexibleSafety_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_DLT} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/log_dltd__prp_class1_SWCL_flatcfg.json

    #COM/SOME-IP
    flatc -o ${PACKAGES_DIR_NODE_DATA_COM} -b ${ECUCFG_CONFIG_GEN_DIR}/com_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/com__SWCL_1_flatcfg.json

    #PHM
    flatc -o ${PACKAGES_DIR_NODE_DATA_PHM} -b ${ECUCFG_CONFIG_GEN_DIR}/phm_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/phm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_PHM} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs --vrte-extension ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/log_rb_phmd__prp_class1_SWCL_flatcfg.json

    echo "flatcfg .bins files are genarated "
}

# main start here
flatcfg-configuration $domain
