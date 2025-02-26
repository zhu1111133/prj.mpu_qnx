# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen/manifest1"
    TARGET
        BtRegisterRecoveryReportCallback_config1
    ARXML
        "${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/manifest1/software_cluster.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/manifest1/machine_manifest.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/manifest1/execution_manifest.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/manifest1/persistency_application_design.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/manifest1/persistency_deployment.arxml"
    PROCESS_NAME
        btregisterrecoveryreportcallback
    SWCL_NAME
        SWCL_1
)

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen/manifest2"
    TARGET
        BtRegisterRecoveryReportCallback_config2
    ARXML
        "${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/manifest2/software_cluster.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/manifest2/machine_manifest.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/manifest2/execution_manifest.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/manifest2/persistency_application_design.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/manifest2/persistency_deployment.arxml"
    PROCESS_NAME
        btregisterrecoveryreportcallback
    SWCL_NAME
        SWCL_1
)

data_vrte_bt(
    NAME
        BtRegisterRecoveryReportCallback
    SRC
        BtRegisterRecoveryReportCallback.cpp
    LINKS
        BtRegisterRecoveryReportCallback_config1
        BtRegisterRecoveryReportCallback_config2
)
