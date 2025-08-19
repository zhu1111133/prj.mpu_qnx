# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        BtPeekChar_config
    HADL
        "manifest/${ARA_VERSION_FOLDER}/persistency_application_design.hadl"
    ARXML 
        "manifest/${ARA_VERSION_FOLDER}/persistency_deployment.arxml"
    CONFIGURE_ARXML_WITH_NAME
        "BtPeekChar"
    PROCESS_NAME
        btpeekchar
    SWCL_NAME
        SWCL_1
)

data_vrte_bt(
    NAME 
        BtPeekChar
    SRC
        BtPeekChar.cpp
    LINKS
        BtPeekChar_config
)
