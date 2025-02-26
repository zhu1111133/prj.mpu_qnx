set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    PROXIES
        "com/testing/ct/cfg_mapping/iappct"
    SKELETONS
        "com/testing/ct/cfg_mapping/iappct"
    ARXMLS
        "${ARA_HEADER}/IAppCT_SerializationProps.arxml"
        "${ARA_HEADER}/IAppCTS2S_SerializationProps.arxml"
        "${ARA_HEADER}/Machine_FS1.arxml"
        "${ARA_HEADER}/Signals_Manifest.arxml"
        "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/CT_CfgMapping_Service_Manifest.hadl"
    GEN_SRC
        ${GEN_FOLDER}
)
