# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        BtResetPersistency_config
    HADL
        "manifest/${ARA_VERSION_FOLDER}/persistency_application_design.hadl"
    ARXML
        "manifest/${ARA_VERSION_FOLDER}/persistency_deployment.arxml"
    CONFIGURE_ARXML_WITH_NAME
        "BtResetPersistency"
    PROCESS_NAME
        btresetpersistency
    SWCL_NAME
        SWCL_1
)

data_vrte_bt(
    NAME
        BtResetPersistency
    SRC
        BtResetPersistency.cpp
    LINKS
        BtResetPersistency_config
)
