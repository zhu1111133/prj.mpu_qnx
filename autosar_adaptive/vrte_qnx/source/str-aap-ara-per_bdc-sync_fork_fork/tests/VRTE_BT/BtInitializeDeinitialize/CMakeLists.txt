# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        BtInitializeDeinitialize_config
    HADL
        "${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/persistency_application_design.hadl"
    ARXML
        "${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/persistency_deployment.arxml"
    CONFIGURE_ARXML_WITH_NAME
        "BtInitializeDeinitialize"
    PROCESS_NAME
        btinitializedeinitialize
    SWCL_NAME
        SWCL_1
)

data_vrte_bt(
    NAME
        BtInitializeDeinitialize
    SRC
        BtInitializeDeinitialize.cpp
    LINKS
        BtInitializeDeinitialize_config
)
