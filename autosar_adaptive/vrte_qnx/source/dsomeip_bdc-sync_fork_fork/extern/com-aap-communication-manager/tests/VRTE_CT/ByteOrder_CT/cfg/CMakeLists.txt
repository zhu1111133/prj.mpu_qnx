set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    PROXIES
        "com/testing/ct/byteorder/iappctbyteorderbytelittleendian"
        "com/testing/ct/byteorder/iappctbyteorderbytebigendian"
        "com/testing/ct/byteorder/iappctbyteorderbyteopaque"
        "com/testing/ct/byteorder/iappctnobyteorder"
    SKELETONS
        "com/testing/ct/byteorder/iappctbyteorderbytelittleendian"
        "com/testing/ct/byteorder/iappctbyteorderbytebigendian"
        "com/testing/ct/byteorder/iappctbyteorderbyteopaque"
        "com/testing/ct/byteorder/iappctnobyteorder"
    ARXMLS
        "${ARA_HEADER}/IAppCT_ByteOrderProps.arxml"
        "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/CT_ByteOrder_Service_Manifest.hadl"
    GEN_SRC
        ${GEN_FOLDER}
)
