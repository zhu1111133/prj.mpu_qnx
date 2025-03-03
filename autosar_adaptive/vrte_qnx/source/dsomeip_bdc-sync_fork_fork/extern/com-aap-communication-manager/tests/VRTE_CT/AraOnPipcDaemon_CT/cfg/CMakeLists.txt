
add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    SKELETONS
        "com/testing/ct/araonpipcdaemon/servicea"
    ARXMLS
        "${ARA_HEADER}/Machine_FS1.arxml"
        "${ARA_HEADER}/AraOnPipcDaemon_CT_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/AraOnPipcDaemon_CT_Service_Manifest.hadl"
        "${ARA_HEADER}/AraOnPipcDaemon_CT_ExecutionManifest.arxml"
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
        "${ARA_HEADER}/AraOnPipcDaemon_CT_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/AraOnPipcDaemon_CT_Service_Manifest.hadl"
        "${ARA_HEADER}/AraOnPipcDaemon_CT_ExecutionManifest.arxml"
        "${TEST_COMMON_ARXMLS}"
    PROCS
        "araonpipcdaemon_ct_app1"
    GEN_DIR
        ${GEN_FOLDER}
)

install_flatbuffers(COM_TEST_CT ${GEN_FOLDER}/ ${INSTALL_FOLDER}/flatcfg)
