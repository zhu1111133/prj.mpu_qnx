set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    PROXIES
        "com/testing/ct/byteorder/iappctbyteorderlengthfield1bytelittleendian"
        "com/testing/ct/byteorder/iappctbyteorderlengthfield2bytebigendian"
        "com/testing/ct/byteorder/iappctbyteorderlengthfield4byteundefendian"
        "com/testing/ct/byteorder/iappctbyteorderlengthfield4byteopaque"
        "com/testing/ct/byteorder/iappctbyteorderlengthfield2byteopaque"
    SKELETONS
        "com/testing/ct/byteorder/iappctbyteorderlengthfield1bytelittleendian"
        "com/testing/ct/byteorder/iappctbyteorderlengthfield2bytebigendian"
        "com/testing/ct/byteorder/iappctbyteorderlengthfield4byteundefendian"
        "com/testing/ct/byteorder/iappctbyteorderlengthfield4byteopaque"
        "com/testing/ct/byteorder/iappctbyteorderlengthfield2byteopaque"
    ARXMLS
        "${ARA_HEADER}/IAppCT_ByteOrderProps.arxml"
        "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/CT_ByteOrder_Service_Manifest.hadl"
    GEN_SRC
        ${GEN_FOLDER}
)
