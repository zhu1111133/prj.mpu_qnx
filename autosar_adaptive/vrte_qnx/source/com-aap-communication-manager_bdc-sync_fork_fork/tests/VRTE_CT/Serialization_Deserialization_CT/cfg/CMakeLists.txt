set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    PROXIES
        "com/testing/ct/ser_der/iappct"
        "com/testing/ct/ser_der/iappcts2s"
        "com/testing/ct/ser_der/iappcts2s_2"
    SKELETONS
        "com/testing/ct/ser_der/iappct"
        "com/testing/ct/ser_der/iappcts2s"
        "com/testing/ct/ser_der/iappcts2s_2"
    ARXMLS
        "${ARA_HEADER}/AP_SWCL.arxml"
        "${ARA_HEADER}/IAppCT_SerializationProps.arxml"
        "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/CT_Serialization_Deserialization_Service_Manifest.hadl"
        "${ARA_HEADER}/ManualCreatedTypes.arxml"
        "${ARA_HEADER}/IAppCTS2S_SerializationProps.arxml"
        "${ARA_HEADER}/Machine_FS1.arxml"
        "${ARA_HEADER}/Signals_Manifest.arxml"
        "${TEST_COMMON_ARXMLS}"
    GEN_SRC
        ${GEN_FOLDER}
)
