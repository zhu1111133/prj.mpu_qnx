set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    PROXIES
        "com/testing/ct/ser_der/iappct"
    SKELETONS
        "com/testing/ct/ser_der/iappct"
    ARXMLS
        "${ARA_HEADER}/IAppCT_SerializationProps.arxml"
        "${ARA_HEADER}/Machine_FS1.arxml"
        "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/CT_Serialization_Deserialization_Service_Manifest.hadl"
        "${ARA_HEADER}/ManualCreatedTypes.arxml"
    GEN_SRC
        ${GEN_FOLDER}
)
