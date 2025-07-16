# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        BtFsImplicitRecovery_config
    HADL
        "manifest/${ARA_VERSION_FOLDER}/persistency_application_design.hadl"
    ARXML
        "manifest/${ARA_VERSION_FOLDER}/persistency_deployment.arxml"
    PROCESS_NAME
        btfsimplicitrecovery
    SWCL_NAME
        SWCL_1
    CONFIGURE_ARXML_WITH_NAME
        "BtFsImplicitRecovery"
)

data_vrte_bt(
    NAME 
        BtFsImplicitRecovery
    SRC
        BtFsImplicitRecovery.cpp
    LINKS
        BtFsImplicitRecovery_config
)
