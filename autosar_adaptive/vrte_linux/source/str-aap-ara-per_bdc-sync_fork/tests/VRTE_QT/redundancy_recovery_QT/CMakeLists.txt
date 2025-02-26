# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        redunrecov_ecucfg_lib
    ARXML 
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/str_test_app.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/software_cluster.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/machine_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/execution_manifest.arxml
    PROCESS_NAME
        proc_strtestapp
    SWCL_NAME
        SWCL_1
)

data_vrte_bt(
    NAME 
        redundancy_recovery_QT
    SRC
        redundancy_recovery_QT.cpp
    LINKS
        redunrecov_ecucfg_lib
)
