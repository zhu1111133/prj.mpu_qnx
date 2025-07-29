# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen/ecucfg1"
    TARGET
        backup_test_ecucfg1_qt
    ARXML 
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/install/deployment1.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/install/application_design1.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/execution_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/machine_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/install/software_cluster1.arxml
    PROCESS_NAME
        update_backup_operations
    SWCL_NAME
        SWCL_1
)

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen/ecucfg2"
    TARGET
        backup_test_ecucfg2_qt
    ARXML 
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/create_backup/deployment2.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/create_backup/application_design2.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/execution_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/machine_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/create_backup/software_cluster2.arxml
    PROCESS_NAME
        update_backup_operations
    SWCL_NAME
        SWCL_1
)

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen/ecucfg3"
    TARGET
        backup_test_ecucfg3_qt
    ARXML 
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/restore_backup/deployment3.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/restore_backup/application_design3.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/execution_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/machine_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/restore_backup/software_cluster3.arxml
    PROCESS_NAME
        update_backup_operations
    SWCL_NAME
        SWCL_1
)

data_vrte_bt(
    NAME 
        update_backup_operations_QT
    SRC
        update_backup_operations_QT.cpp
    INCLUDES
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/source>"  # do NOT carry this over when reworking into BT
    LINKS
        backup_test_ecucfg1_qt
        backup_test_ecucfg2_qt
        backup_test_ecucfg3_qt
)
