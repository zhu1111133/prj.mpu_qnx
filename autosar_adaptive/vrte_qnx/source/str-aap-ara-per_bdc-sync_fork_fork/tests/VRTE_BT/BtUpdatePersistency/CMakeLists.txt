# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen/manifest1"
    TARGET
        BtUpdatePersistency_config1
    HADL
        "manifest/${ARA_VERSION_FOLDER}/manifest1/persistency_application_design.hadl"
    ARXML
        "manifest/${ARA_VERSION_FOLDER}/manifest1/persistency_deployment.arxml"
    CONFIGURE_ARXML_WITH_NAME
        "BtUpdatePersistency"
    PROCESS_NAME
        btupdatepersistency
    SWCL_NAME
        SWCL_1
)

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen/manifest2"
    TARGET
        BtUpdatePersistency_config2
    HADL
        "manifest/${ARA_VERSION_FOLDER}/manifest2/persistency_application_design.hadl"
    ARXML
        "manifest/${ARA_VERSION_FOLDER}/manifest2/persistency_deployment.arxml"
    CONFIGURE_ARXML_WITH_NAME
        "BtUpdatePersistency"
    PROCESS_NAME
        btupdatepersistency
    SWCL_NAME
        SWCL_1
)

data_vrte_bt(
    NAME
        BtUpdatePersistency
    SRC
        BtUpdatePersistency.cpp
    LINKS
        BtUpdatePersistency_config1
        BtUpdatePersistency_config2
)
