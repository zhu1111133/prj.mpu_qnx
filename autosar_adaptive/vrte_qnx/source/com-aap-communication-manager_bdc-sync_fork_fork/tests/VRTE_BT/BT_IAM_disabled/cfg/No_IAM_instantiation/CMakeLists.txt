#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2024 ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

set(BASE_TEST_NAME ${THIS_TEST_NAME}) 
set(THIS_TEST_NAME "${THIS_TEST_NAME}_cfg_No_IAM_instantiation")

set(INSTALL_FOLDER ${INSTALL_FOLDER}_cfg_No_IAM_instantiation)
set(GEN_FOLDER ${GEN_FOLDER}_cfg_No_IAM_instantiation)

set(ARXML_FILES
    "./AP_SWCL.arxml"
    "../common/BT_IAM_disabled_Service_Manifest.arxml"
    "../common/Deployment.arxml"
    "../common/ExecutionManifest.arxml"
    "./Machine_FS1.arxml"
    "../common/BT_IAM_disabled_Grants.arxml")

set(SWCL SWCL_1)

set(PROCS bt_iam_disabled_gtest bt_iam_disabled_app2)

install(
    TARGETS ${BASE_TEST_NAME}${GTEST_EXE}
    DESTINATION ${INSTALL_FOLDER}/bin/FS1
    COMPONENT ${BASE_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

install(
    TARGETS ${BASE_TEST_NAME}${GTEST_EXE}
    DESTINATION ${INSTALL_FOLDER}/bin/FS1
    COMPONENT COM_TEST_BT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

install(
    TARGETS ${BASE_TEST_NAME}_app2
    DESTINATION ${INSTALL_FOLDER}/bin/FS1
    COMPONENT ${BASE_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

install(
    TARGETS ${BASE_TEST_NAME}_app2
    DESTINATION ${INSTALL_FOLDER}/bin/FS1
    COMPONENT COM_TEST_BT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "true")
set(IAM_TEST "true")

set(SKIP_COMAPI "true")
set(SKIP_FLATCFG_DEPENDANCY "true")

setup_binary_test_gen()

add_dependencies(${BASE_TEST_NAME}${GTEST_EXE} ${THIS_TEST_NAME}_iam_flatcfg)
add_dependencies(${BASE_TEST_NAME}${GTEST_EXE} ${THIS_TEST_NAME}_client_flatcfg)
