
add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    SKELETONS
        "com/testing/ct/iam_integration/servicea"
    ARXMLS
        "${ARA_HEADER}/Machine_FS1.arxml"
        "${ARA_HEADER}/IAM_Integration_CT_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/IAM_Integration_CT_Service_Manifest.hadl"
        "${ARA_HEADER}/IAM_Integration_CT_ExecutionManifest.arxml"
        "${ARA_HEADER}/IAM_Integration_Grants.arxml"
        "${TEST_COMMON_ARXMLS}"
    GEN_SRC
        ${GEN_FOLDER}
)

add_vrte_com_proc_flatcfg_config(
    ${THIS_TEST_NAME}_client_flatcfg
    SWCL
        "SWCL_1"
    ARXMLS
        "${ARA_HEADER}/AP_SWCL.arxml"
        "${ARA_HEADER}/Machine_FS1.arxml"
        "${ARA_HEADER}/IAM_Integration_CT_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/IAM_Integration_CT_Service_Manifest.hadl"
        "${ARA_HEADER}/IAM_Integration_CT_ExecutionManifest.arxml"
        "${ARA_HEADER}/IAM_Integration_Grants.arxml"
        "${TEST_COMMON_ARXMLS}"
    PROCS
        "iam_integration_ct_app1"
    GEN_DIR
        ${GEN_FOLDER}
)

install_flatbuffers(COM_TEST_CT ${GEN_FOLDER}/ ${INSTALL_FOLDER}/flatcfg)


set(IAM_ARXML 
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/Machine_FS1.arxml"
    "${ARA_HEADER}/IAM_Integration_CT_ServiceInstanceManifest.arxml"
    "${ARA_HEADER}/IAM_Integration_CT_Service_Manifest.hadl"
    "${ARA_HEADER}/IAM_Integration_CT_ExecutionManifest.arxml"
    "${ARA_HEADER}/IAM_Integration_Grants.arxml"
    "${TEST_COMMON_ARXMLS}"
)

add_vrte_iam_proc_flatcfg_config(${THIS_TEST_NAME}_iam_flatcfg
    SWCL
        "SWCL_1"
    ARXMLS
        ${IAM_ARXML}
    GEN_DIR
        ${GEN_FOLDER}
    VERBOSE
)

install(
    DIRECTORY ${GEN_FOLDER}
    DESTINATION ${INSTALL_FOLDER}/flatcfg/iam_integration_ct_app1
    COMPONENT ${THIS_TEST_NAME}
    EXCLUDE_FROM_ALL
    FILES_MATCHING PATTERN "iam__SWCL_1_flatcfg.bin"
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

install(
    DIRECTORY ${GEN_FOLDER}/
    DESTINATION ${INSTALL_FOLDER}/flatcfg/iam_integration_ct_app1
    COMPONENT COM_TEST_CT
    EXCLUDE_FROM_ALL
    FILES_MATCHING PATTERN "iam__SWCL_1_flatcfg.bin"
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
