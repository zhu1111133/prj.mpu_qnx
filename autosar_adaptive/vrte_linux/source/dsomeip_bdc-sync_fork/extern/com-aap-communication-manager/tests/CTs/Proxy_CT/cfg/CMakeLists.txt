
add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    PROXIES
        "com/testing/ct/proxy/iproxyct"
    SKELETONS
        "com/testing/ct/proxy/iproxyct"
    ARXMLS
        "${ARA_HEADER}/Machine_FS1.arxml"
        "${ARA_HEADER}/Proxy_CT_Deployment.arxml"
        "${ARA_HEADER}/Proxy_CT_ExecutionManifest.arxml"
        "${ARA_HEADER}/Proxy_CT_Service_Manifest.hadl"
    GEN_SRC
        ${GEN_FOLDER}
)
