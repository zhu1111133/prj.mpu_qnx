# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen/manifest1"
    TARGET
        BtRegisterRecoveryReportCallback_config1
    HADL
        "manifest/${ARA_VERSION_FOLDER}/manifest1/persistency_application_design.hadl"
    ARXML
        "manifest/${ARA_VERSION_FOLDER}/manifest1/persistency_deployment.arxml"
    CONFIGURE_ARXML_WITH_NAME
        "BtRegisterRecoveryReportCallback"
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
    HADL
        "manifest/${ARA_VERSION_FOLDER}/manifest2/persistency_application_design.hadl"
    ARXML
        "manifest/${ARA_VERSION_FOLDER}/manifest2/persistency_deployment.arxml"
    CONFIGURE_ARXML_WITH_NAME
        "BtRegisterRecoveryReportCallback"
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
