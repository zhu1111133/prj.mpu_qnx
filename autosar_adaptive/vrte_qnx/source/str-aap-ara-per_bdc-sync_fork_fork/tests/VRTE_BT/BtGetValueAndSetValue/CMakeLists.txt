# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        BtGetValueAndSetValue_config
    HADL
        "manifest/${ARA_VERSION_FOLDER}/persistency_application_design.hadl"
    ARXML
        "manifest/${ARA_VERSION_FOLDER}/persistency_deployment.arxml"
    CONFIGURE_ARXML_WITH_NAME
        "BtGetValueAndSetValue"
    PROCESS_NAME
        btgetvalueandsetvalue
    SWCL_NAME
        SWCL_1
)

data_vrte_bt(
    NAME 
        BtGetValueAndSetValue
    SRC
        BtGetValueAndSetValue.cpp
    LINKS
        BtGetValueAndSetValue_config
)
