# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_generate_flatcfg(
    OUTDIR
        "${CMAKE_CURRENT_BINARY_DIR}/gen"
    TARGET
        file_trunc_test_ecucfg
    HADL
        "manifest/${ARA_VERSION_FOLDER}/persistency_application_design.hadl"
    ARXML
        "manifest/${ARA_VERSION_FOLDER}/persistency_deployment.arxml"
        "manifest/${ARA_VERSION_FOLDER}/execution_manifest.arxml"
        "manifest/${ARA_VERSION_FOLDER}/machine_manifest.arxml"
        "manifest/${ARA_VERSION_FOLDER}/software_cluster.arxml"
    PROCESS_NAME
        file_truncation
    SWCL_NAME
        SWCL_1
)

data_vrte_ct(
    NAME
        FileTrunc
    SRC
        "FileTrunc.cpp"
    LINKS
        file_trunc_test_ecucfg
        ara::per # Should not be needed but unfortunately is
)
