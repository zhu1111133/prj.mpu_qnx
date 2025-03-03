# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        BtGetAllKeysAndRemoveAllKeys_config
    ARXML
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/software_cluster.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/machine_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/execution_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/persistency_application_design.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/persistency_deployment.arxml
    PROCESS_NAME
        btgetallkeysandremoveallkeys
    SWCL_NAME
        SWCL_1
)

data_vrte_bt(
    NAME 
        BtGetAllKeysAndRemoveAllKeys
    SRC
        BtGetAllKeysAndRemoveAllKeys.cpp
    LINKS
        BtGetAllKeysAndRemoveAllKeys_config
)
