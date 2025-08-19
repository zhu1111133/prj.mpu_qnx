set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    PROXIES
        "com/testing/ct/naming/lowercamelcaseservice"
        "com/testing/ct/naming/verifynamespace"
    SKELETONS
        "com/testing/ct/naming/uppercamelcaseservice"
        "com/testing/ct/naming/verifynamespace"
    ARXMLS
        "${ARA_HEADER}/CT_Naming_Service_Manifest.hadl"
    GEN_SRC
        ${GEN_FOLDER}
)
