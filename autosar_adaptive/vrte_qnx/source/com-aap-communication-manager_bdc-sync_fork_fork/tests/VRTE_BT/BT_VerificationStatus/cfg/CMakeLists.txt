# @copyright : 2022 Robert Bosch GmbH. All rights reserved.

############################################
# Set configuration parameters
############################################

set(PROXIES
    "ara/com/testing/test_verificationstatus")

set(SKELETONS
    "ara/com/testing/test_verificationstatus")

set(DSOMEIP_FILES_FS1
    "MachineDesign_0_someip.json"
    )

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/BT_VerificationStatus_ServiceManifest.arxml"
    "${ARA_HEADER}/Deployment.arxml"
    "${ARA_HEADER}/Machine_FS1.arxml"
    "${ARA_HEADER}/ExecutionManifest.arxml"
    "${ARA_HEADER}/com-communication-manager-secoc_deployment.arxml"
    "${ARA_HEADER}/com-communication-manager-verification_status_interfaces.arxml")

set(SWCL SWCL_1)

set(PROCS bt_verificationstatus_gtest)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_binary_test_gen()

#######################################################
# Install another test but with different configuration
#######################################################
set(BASE_TEST_NAME ${THIS_TEST_NAME}) 
set(THIS_TEST_NAME "${THIS_TEST_NAME}_cfg_IAM_enabled")

# Change only the install folder, and the gen add an extension one
set(INSTALL_FOLDER ${INSTALL_FOLDER}_cfg_IAM_enabled)
set(GEN_FOLDER_EX ${GEN_FOLDER}_cfg_IAM_enabled)

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL_IAM_MODULE.arxml"
    "${ARA_HEADER}/Machine_FS1_IAM_ON.arxml"
    "${ARA_HEADER}/BT_VerificationStatus_ServiceManifest.arxml"
    "${ARA_HEADER}/Deployment.arxml"
    "${ARA_HEADER}/ExecutionManifest.arxml"
    "${ARA_HEADER}/com-communication-manager-secoc_deployment.arxml"
    "${ARA_HEADER}/com-communication-manager-verification_status_interfaces.arxml"
    "${ARA_HEADER}/iam_grants.arxml"
    "${TEST_COMMON_ARXMLS}"
)

add_vrte_iam_proc_flatcfg_config(
    ${THIS_TEST_NAME}_iam_flatcfg
    SWCL
        ${SWCL}
    ARXMLS
        ${ARXML_FILES}
    GEN_DIR
        ${GEN_FOLDER}_cfg_IAM_enabled/flatcfg/arapipcd
    VERBOSE
)

install(
    DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../secoc
    DESTINATION ${INSTALL_FOLDER}
    COMPONENT ${BASE_TEST_NAME}
    EXCLUDE_FROM_ALL
    FILES_MATCHING PATTERN "*"
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

install(
    DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../secoc
    DESTINATION ${INSTALL_FOLDER}
    COMPONENT COM_TEST_BT
    EXCLUDE_FROM_ALL
    FILES_MATCHING PATTERN "*"
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
    
install_test_app(${BASE_TEST_NAME}${GTEST_EXE} FS1)
install_all_gen()

add_dependencies(${BASE_TEST_NAME} ${THIS_TEST_NAME}_iam_flatcfg)
