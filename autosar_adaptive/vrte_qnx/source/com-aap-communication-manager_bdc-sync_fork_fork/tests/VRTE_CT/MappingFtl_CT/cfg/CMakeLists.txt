set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    PROXIES
        "com/testing/ct/cfg_mapping/iappct"
        "com/testing/ct/cfg_mapping/iappcts2s"
        "com/testing/ct/cfg_mapping/testinferfaceipc"
        "com/testing/ct/cfg_mapping/interface1/verifyeventmethodfieldordering"
    SKELETONS
        "com/testing/ct/cfg_mapping/iappct"
        "com/testing/ct/cfg_mapping/iappcts2s"
        "com/testing/ct/cfg_mapping/testinferfaceipc"
        "com/testing/ct/cfg_mapping/interface1/verifyeventmethodfieldordering"
    ARXMLS
        "${ARA_HEADER}/AP_SWCL.arxml"
        "${ARA_HEADER}/IAppCT_SerializationProps.arxml"
        "${ARA_HEADER}/IAppCTS2S_SerializationProps.arxml"
        "${ARA_HEADER}/Machine_FS1.arxml"
        "${ARA_HEADER}/Signals_Manifest.arxml"
        "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/ExecutionManifest.arxml"
        "${ARA_HEADER}/CT_CfgMapping_Service_Manifest.hadl"
        "${TEST_COMMON_ARXMLS}"
    GEN_SRC
        ${GEN_FOLDER}
)
