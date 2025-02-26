# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        persistency_multiple_open_test_ecucfg
    HADL
        "manifest/${ARA_VERSION_FOLDER}/persistency_application_design.hadl"
    ARXML
        "manifest/${ARA_VERSION_FOLDER}/persistency_deployment.arxml"
        "manifest/${ARA_VERSION_FOLDER}/execution_manifest.arxml"
        "manifest/${ARA_VERSION_FOLDER}/machine_manifest.arxml"
        "manifest/${ARA_VERSION_FOLDER}/software_cluster.arxml"
    PROCESS_NAME
        persistency_multiple_open
    SWCL_NAME
        SWCL_1
)

data_vrte_ct(
    NAME 
        persistency_multiple_open
    SRC
        "persistency_multiple_open.cpp"
    LINKS
        persistency_multiple_open_test_ecucfg
        ara::per # Should not be needed but unfortunately is
)
