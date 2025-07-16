
add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    SKELETONS
        "com/testing/ct/skeleton/ifield"
        "com/testing/ct/skeleton/ifieldnonotifier"
        "com/testing/ct/skeleton/ifieldjustgetter"
        "com/testing/ct/skeleton/ifieldjustsetter"
        "com/testing/ct/skeleton/ifieldjustnotifier"
        "com/testing/ct/skeleton/ifieldmixed"
        "com/testing/ct/skeleton/imethods"
        "com/testing/ct/skeleton/isimpleservice"
        "com/testing/ct/skeleton/ipcsimpleservice"
        "com/testing/ct/skeleton/ipc/testinferfaceipc"
        "com/testing/ct/skeleton/someip/testinferfacesomeip"
        "com/testing/ct/skeleton/testapperrors"
    ARXMLS
        "${ARA_HEADER}/Machine_FS1.arxml"
        "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/Skeleton_CT_Service_Manifest.hadl"
        "${ARA_HEADER}/Skeleton_CT_ExecutionManifest.arxml"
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
        "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
        "${ARA_HEADER}/Skeleton_CT_Service_Manifest.hadl"
        "${ARA_HEADER}/Skeleton_CT_ExecutionManifest.arxml"
        "${TEST_COMMON_ARXMLS}"
    PROCS
        "skeleton_ct_app1"
        "skeleton_ct_app2"
        "skeleton_ct_app3"
    GEN_DIR
        ${GEN_FOLDER}
)

install_flatbuffers(COM_TEST_CT ${GEN_FOLDER}/ ${INSTALL_FOLDER}/flatcfg)
