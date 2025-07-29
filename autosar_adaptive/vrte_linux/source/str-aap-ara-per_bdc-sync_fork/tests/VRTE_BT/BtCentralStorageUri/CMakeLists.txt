# @copyright 2023 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen/S1_InstalledFileStorages"
    TARGET
        BtCentralStorageUri_config1
    ARXML
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/S1_InstalledFileStorages/software_cluster.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/S1_InstalledFileStorages/machine_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/S1_InstalledFileStorages/execution_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/S1_InstalledFileStorages/persistency_application_design.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/S1_InstalledFileStorages/persistency_deployment.arxml
    PROCESS_NAME
        btcentralstorageuri
    SWCL_NAME
        SWCL_1
)

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen/S2_InstalledKeyValueStorages"
    TARGET
        BtCentralStorageUri_config2
    ARXML
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/S2_InstalledKeyValueStorages/software_cluster.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/S2_InstalledKeyValueStorages/machine_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/S2_InstalledKeyValueStorages/execution_manifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/S2_InstalledKeyValueStorages/persistency_application_design.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/manifest/${ARA_VERSION_FOLDER}/S2_InstalledKeyValueStorages/persistency_deployment.arxml
    PROCESS_NAME
        btcentralstorageuri
    SWCL_NAME
        SWCL_1
)

data_vrte_bt(
    NAME
        BtCentralStorageUri
    SRC
        BtCentralStorageUri.cpp
    LINKS
        BtCentralStorageUri_config1
        BtCentralStorageUri_config2
)
