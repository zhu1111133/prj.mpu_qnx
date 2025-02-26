# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        fs_random_access_test_ecucfg
    ARXML
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/persistency_deployment.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/persistency_application_design.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/execution_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/machine_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/software_cluster.arxml
    PROCESS_NAME
        fs_random_access
    SWCL_NAME
        SWCL_1
)
    
data_vrte_sct(
    NAME 
        fs_randomaccess_CT
    SRC
        ${CMAKE_CURRENT_SOURCE_DIR}/fs_randomaccess.cpp
    LINKS
        fs_random_access_test_ecucfg
        ara::per # Should not be needed but unfortunately is
)
