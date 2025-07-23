# @copyright 2022 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen/manifest1"
    TARGET
        BtUpdateRemoveStorage_config1
    HADL
        "manifest/${ARA_VERSION_FOLDER}/manifest1/persistency_application_design.hadl"
    ARXML
        "manifest/${ARA_VERSION_FOLDER}/manifest1/persistency_deployment.arxml"
    CONFIGURE_ARXML_WITH_NAME
        "BtUpdateRemoveStorage"
    PROCESS_NAME
        btupdateremovestorage
    SWCL_NAME
        SWCL_1
)

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen/manifest2"
    TARGET
        BtUpdateRemoveStorage_config2
    HADL
        "manifest/${ARA_VERSION_FOLDER}/manifest2/persistency_application_design.hadl"
    ARXML
        "manifest/${ARA_VERSION_FOLDER}/manifest2/persistency_deployment.arxml"
    CONFIGURE_ARXML_WITH_NAME
        "BtUpdateRemoveStorage"
    PROCESS_NAME
        btupdateremovestorage
    SWCL_NAME
        SWCL_1
)

data_vrte_bt(
    NAME
        BtUpdateRemoveStorage
    SRC
        BtUpdateRemoveStorage.cpp
    LINKS
        BtUpdateRemoveStorage_config1
        BtUpdateRemoveStorage_config2
)
