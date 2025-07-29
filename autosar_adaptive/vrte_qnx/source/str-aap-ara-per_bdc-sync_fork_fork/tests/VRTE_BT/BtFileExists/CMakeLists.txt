# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        BtFileExists_config
    HADL
        "manifest/${ARA_VERSION_FOLDER}/persistency_application_design.hadl"
    ARXML
        "manifest/${ARA_VERSION_FOLDER}/persistency_deployment.arxml"
    PROCESS_NAME
        btfileexists
    SWCL_NAME
        SWCL_1
    CONFIGURE_ARXML_WITH_NAME
        "BtFileExists"
)

data_vrte_bt(
    NAME 
        BtFileExists
    SRC
        BtFileExists.cpp
    LINKS
        BtFileExists_config
)
