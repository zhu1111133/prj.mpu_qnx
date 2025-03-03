#!/bin/bash -e
cat << EOF
**********************************************************************************************************************
*                                                                                                                    *
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
* The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
* All rights reserved in the event of the grant of a patent, utility model or design.                                *
*                                                                                                                    *
**********************************************************************************************************************
EOF
set -eou pipefail
echo -e "Script:\t"    $0
echo -e "Date:\t"      $(date)
echo -e "Node:\t"      $(hostname)
echo -e "User:\t"      $(whoami)
echo

ROOT_DIR=$(pwd)
echo ROOT_DIR=${ROOT_DIR}

echo "Use environment variable exposed by conan"
chmod +x ./activate.sh
set +u
. activate.sh
set -u
export PATH=${VRTEB_FS_PROCESSOR_CLI_HOME}:${PATH}

ARXML_PATH=${ROOT_DIR}/_variant_info

function MachineManifest() {
    #echo "package files for"
    #MachineManifest
    mkdir -p _bin_gen/share/arxml_integration
    echo "copy arxml files for machine manifest"
    cp -fr ${ARXML_PATH}/* ${ROOT_DIR}/_bin_gen/share/arxml_integration

    echo "done MachineManifest"
}
function flatcfg-configuration(){
    #echo "package files for $1"
    echo "AR version $1"
    SW_CLUSTER_NAME=prp_class1_swcl
    SW_CLUSTER_NAME1=flexiblesafety
    AR_VERSION=$1

    ROOT_PATH=${ROOT_DIR}/_bin_gen
    mkdir -p ${ROOT_PATH}
    ECUCFG_CONFIG_GEN_DIR=${ROOT_DIR}/_bin_gen/_gen
    mkdir -p ${ECUCFG_CONFIG_GEN_DIR}

    PACKAGES_DIR_NODE_DATA_EXM=${ROOT_PATH}/exm-aap-execution-manager/etc/ecu-cfg
    echo ${PACKAGES_DIR_NODE_DATA_EXM}
    mkdir -p ${PACKAGES_DIR_NODE_DATA_EXM}
    PACKAGES_DIR_NODE_DATA_LOG=${ROOT_PATH}/dev-aap-dlt/etc/ecu-cfg
    mkdir -p ${PACKAGES_DIR_NODE_DATA_LOG}
    #PACKAGES_DIR_NODE_DATA_NM=${ROOT_PATH}/nm-network-manager/etc/ecu-cfg
    #mkdir -p ${PACKAGES_DIR_NODE_DATA_NM}
    # PACKAGES_DIR_NODE_DATA_IDSM=${ROOT_PATH}/idsm/etc/ecu-cfg
    # mkdir -p ${PACKAGES_DIR_NODE_DATA_IDSM}
    PACKAGES_DIR_NODE_DATA_STM=${ROOT_PATH}/stm-project/etc/ecu-cfg
    mkdir -p ${PACKAGES_DIR_NODE_DATA_STM}
    PACKAGES_DIR_NODE_DATA_CRYPTO=${ROOT_PATH}/crypto_daemon/etc/ecu-cfg
    mkdir -p ${PACKAGES_DIR_NODE_DATA_CRYPTO}
    PACKAGES_DIR_NODE_DATA_DIA=${ROOT_PATH}/dia-diagnostic-manager/etc/ecu-cfg
    mkdir -p ${PACKAGES_DIR_NODE_DATA_DIA}

    PACKAGES_DIR_NODE_DATA_DIA_TEST=${ROOT_PATH}/apps/RbdiagUdsservicesTestApp/bin
    mkdir -p ${PACKAGES_DIR_NODE_DATA_DIA_TEST}

    PACKAGES_DIR_NODE_DATA_COM=${ROOT_PATH}/rb-com/etc/ecu-cfg
    mkdir -p ${PACKAGES_DIR_NODE_DATA_COM}
    PACKAGES_DIR_NODE_DATA_SAF=${ROOT_PATH}/saf-aap-platform-health-management/etc/ecu-cfg
    mkdir -p ${PACKAGES_DIR_NODE_DATA_SAF}
    PACKAGES_DIR_NODE_DATA_STM_FG_APP=${ROOT_PATH}/share/dummy-fg-app/etc/ecu-cfg
    mkdir -p ${PACKAGES_DIR_NODE_DATA_STM_FG_APP}
    # PACKAGES_DIR_NODE_DATA_UCMS=${ROOT_PATH}/ucm-pkgmanager/etc/ecu-cfg
    # mkdir -p ${PACKAGES_DIR_NODE_DATA_UCMS}

    # PACKAGES_DIR_NODE_DATA_UCMM=${ROOT_PATH}/ucm-vpkgmanager/etc/ecu-cfg/
    # mkdir -p ${PACKAGES_DIR_NODE_DATA_UCMM}


    echo "Execution Model2Model transformation from ${ARXML_PATH}"
    set -x
    vrte_fs -v -b "${ARXML_PATH}" -fp "**.arxml" modelupdate -j "${ARXML_PATH}/m2m/src/generator/dia/CommunicationDeployment.java" -o "${ARXML_PATH}/m2m_gen"
    vrte_fs -v -b "${ARXML_PATH}" -fp "**.arxml" modelupdate -j "${ARXML_PATH}/m2m/src/xaap/phm/CommunicationDeployment.java" -o "${ARXML_PATH}/m2m_gen"
    set +x

    echo "Model2Model generated files at '${ARXML_PATH}/m2m_gen' (could be empty):"
    ls -1 "${ARXML_PATH}/m2m_gen" 2>/dev/null || echo "  No M2M files created"

    echo "generating flatcfg-configuration from ${ARXML_PATH}"

    set -x
    vrte_fs -v -b ${ARXML_PATH} -fp "**.arxml" flatbuffers -dsls ${ARXML_PATH}/studioartifacts/  -o ${ECUCFG_CONFIG_GEN_DIR}
    set +x
    if [ $? -eq 0 ]; then
        echo "generated flatbuffers flatcfg-configuration files successfully"
    else
        echo "ERROR: cannot generate flatbuffers generate-flatcfg files"
        exit 1
    fi

    set -x
    vrte_fs -v -b ${ARXML_PATH} -fp "**.arxml" dsomeip -o ${PACKAGES_DIR_NODE_DATA_COM}
    set +x
    if [ $? -eq 0 ]; then
        echo "generated DSOMEIP flatcfg-configuration files successfully"

    else
        echo "ERROR: cannot generate DSOMEIP flatcfg-configuration files"
        exit 1
    fi

    echo "done generating flatcfg-configuration"


    #copy gen files to arxml folder so that files are part of ossscan package also
    mkdir -p ${ROOT_DIR}/_gen
    cp -fr ${ECUCFG_CONFIG_GEN_DIR}/* ${ROOT_DIR}/_gen

    echo "generating .bin files"

    #EXM
    flatc -o ${PACKAGES_DIR_NODE_DATA_EXM} -b ${ECUCFG_CONFIG_GEN_DIR}/exm_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/exm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_EXM} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/log_dlt_daemon__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_EXM} -b ${ECUCFG_CONFIG_GEN_DIR}/phm_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/phm_rb_exmd__prp_class1_SWCL_flatcfg.json
    # flatc -o ${PACKAGES_DIR_NODE_DATA_EXM} -b ${ECUCFG_CONFIG_GEN_DIR}/ucmsipc_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/ucmsipc__prp_class1_SWCL_flatcfg.json

    #DIA
    flatc -o ${PACKAGES_DIR_NODE_DATA_DIA} -b ${ECUCFG_CONFIG_GEN_DIR}/aradiagd_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/aradiagd__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_DIA} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/log_rb_dm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_DIA} -b ${ECUCFG_CONFIG_GEN_DIR}/str_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/str_rb_dm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_DIA} -b ${ECUCFG_CONFIG_GEN_DIR}/comclient_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/comclient_rb_dm__prp_class1_SWCL_flatcfg.json

    #STM
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM} -b ${ECUCFG_CONFIG_GEN_DIR}/stm_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/stm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/log_rb_stm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM} -b ${ECUCFG_CONFIG_GEN_DIR}/phm_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/phm_rb_stm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM} -b ${ECUCFG_CONFIG_GEN_DIR}/str_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/str_rb_stm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM} -b ${ECUCFG_CONFIG_GEN_DIR}/libaradiag_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/libaradiag_rb_stm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_STM} -b ${ECUCFG_CONFIG_GEN_DIR}/comclient_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/comclient_rb_stm__prp_class1_SWCL_flatcfg.json

    #LOG
    flatc -o ${PACKAGES_DIR_NODE_DATA_LOG} -b ${ECUCFG_CONFIG_GEN_DIR}/dltd_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME1}/dltd__FlexibleSafety_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_LOG} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/log_dltd__prp_class1_SWCL_flatcfg.json

    #NM
    #flatc -o ${PACKAGES_DIR_NODE_DATA_NM} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/log_rb_nm__prp_class1_SWCL_flatcfg.json

    #IDSM
    # flatc -o ${PACKAGES_DIR_NODE_DATA_IDSM} -b ${ECUCFG_CONFIG_GEN_DIR}/idsm_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/idsm__prp_class1_SWCL_flatcfg.json
    # flatc -o ${PACKAGES_DIR_NODE_DATA_IDSM} -b ${ECUCFG_CONFIG_GEN_DIR}/str_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/str_idsm_daemon__prp_class1_SWCL_flatcfg.json

    #COM
    flatc -o ${PACKAGES_DIR_NODE_DATA_COM} -b ${ECUCFG_CONFIG_GEN_DIR}/com_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/com__SWCL_1_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_COM} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/log_someip_domain_gateway__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_COM} -b ${ECUCFG_CONFIG_GEN_DIR}/comclient_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/comclient_someip_domain_gateway__prp_class1_SWCL_flatcfg.json

    #SAF
    flatc -o ${PACKAGES_DIR_NODE_DATA_SAF} -b ${ECUCFG_CONFIG_GEN_DIR}/phm_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/phm__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_SAF} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/log_rb_phmd__prp_class1_SWCL_flatcfg.json
    flatc -o ${PACKAGES_DIR_NODE_DATA_SAF} -b ${ECUCFG_CONFIG_GEN_DIR}/phmcore_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/phmcore__prp_class1_SWCL_flatcfg.json
    #CRYPTO
    flatc -o ${PACKAGES_DIR_NODE_DATA_CRYPTO} -b ${ECUCFG_CONFIG_GEN_DIR}/crypto_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/crypto__prp_class1_SWCL_flatcfg.json

    #UCMS
    # flatc -o ${PACKAGES_DIR_NODE_DATA_UCMS} -b ${ECUCFG_CONFIG_GEN_DIR}/ucms_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/ucms__prp_class1_SWCL_flatcfg.json
    # flatc -o ${PACKAGES_DIR_NODE_DATA_UCMS} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/log_ucm_pkgmanager__prp_class1_SWCL_flatcfg.json
    # flatc -o ${PACKAGES_DIR_NODE_DATA_UCMS} -b ${ECUCFG_CONFIG_GEN_DIR}/comclient_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/comclient_ucm_pkgmanager__prp_class1_SWCL_flatcfg.json
    # #UCMM
    # flatc -o ${PACKAGES_DIR_NODE_DATA_UCMM} -b ${ECUCFG_CONFIG_GEN_DIR}/log_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/log_ucm_vpkgmanager__prp_class1_SWCL_flatcfg.json
    # flatc -o ${PACKAGES_DIR_NODE_DATA_UCMM} -b ${ECUCFG_CONFIG_GEN_DIR}/comclient_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/comclient_ucm_vpkgmanager__prp_class1_SWCL_flatcfg.json
    # flatc -o ${PACKAGES_DIR_NODE_DATA_UCMM} -b ${ECUCFG_CONFIG_GEN_DIR}/str_flatcfg.fbs ${ECUCFG_CONFIG_GEN_DIR}/${SW_CLUSTER_NAME}/str_ucm_vpkgmanager__prp_class1_SWCL_flatcfg.json

    echo "flatcfg .bins files are generated "

}


# main start here

package=$1
ar_ver=$2
case $package in "MachineManifest") echo "For $package"
                #calling MachineManifest function
                MachineManifest ;;

                "flatcfg-configuration") echo "For $package"
                #calling flatcfg-configuration function
                flatcfg-configuration $ar_ver;;

                *) echo "Sorry, I cannot get a $package ";;
esac
