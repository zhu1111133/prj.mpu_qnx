# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        speed_measurement_test_ecucfg
    ARXML
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/persistency_deployment.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/persistency_application_design.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/execution_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/machine_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/software_cluster.arxml
    PROCESS_NAME
        speed_measurement
    SWCL_NAME
        SWCL_1
)

data_vrte_sct(
    NAME 
        speed_measurement_CT
    SRC
        ${CMAKE_CURRENT_SOURCE_DIR}/speed_measurement_CT.cpp
    LINKS
        speed_measurement_test_ecucfg
        ara::per # Should not be needed but unfortunately is
)
