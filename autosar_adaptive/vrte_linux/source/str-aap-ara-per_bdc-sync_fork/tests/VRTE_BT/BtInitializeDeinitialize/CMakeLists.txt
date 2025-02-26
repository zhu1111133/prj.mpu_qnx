# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        BtInitializeDeinitialize_config
    ARXML
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/software_cluster.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/machine_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/execution_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/persistency_application_design.arxml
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
