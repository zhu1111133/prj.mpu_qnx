set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    PROXIES
        "com/testing/ct/s2s/iappcts2s"
    SKELETONS
        "com/testing/ct/s2s/iappcts2s"
        "com/testing/ct/s2s/iappcts2s_2"
    ARXMLS
        "${ARA_HEADER}/IAppCTS2S_SerializationProps.arxml"
        "${ARA_HEADER}/Machine_FS1.arxml"
        "${ARA_HEADER}/Signals_Manifest.arxml"
        "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/CT_S2S_Service_Manifest.hadl"
    GEN_SRC
        ${GEN_FOLDER}
)
