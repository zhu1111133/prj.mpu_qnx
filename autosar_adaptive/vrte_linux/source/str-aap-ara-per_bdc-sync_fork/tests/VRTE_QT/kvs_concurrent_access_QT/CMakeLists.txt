# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        kvs_concurrent_access_qt
    ARXML
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/software_cluster.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/machine_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/execution_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/persistency_application_design.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/persistency_deployment.arxml
    PROCESS_NAME
        persistency_demo
    SWCL_NAME
        SWCL_1
)

data_vrte_bt(
    NAME 
        kvs_concurrent_access_QT
    SRC
        kvs_concurrent_access_QT.cpp
        ${PROJECT_SOURCE_DIR}/tests/VRTE_QT/common/TestThreadHelper.cpp
    LINKS
        kvs_concurrent_access_qt
)
