# =====================================================================================
#  C O P Y R I G H T
# -------------------------------------------------------------------------------------
#  © 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
# 
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =====================================================================================

set(BASE_TEST_NAME ${THIS_TEST_NAME}) 
set(THIS_TEST_NAME "${THIS_TEST_NAME}_cfg_3")

set(INSTALL_FOLDER ${INSTALL_FOLDER}_cfg_3)
set(GEN_FOLDER ${GEN_FOLDER}_cfg_3)

set(ARXML_FILES
    "cfg_ipc_explicit_someip_remote/${ARA_HEADER}/ServiceDeployment/Example_RequiredServiceInstance.arxml"
    "cfg_ipc_explicit_someip_remote/${ARA_HEADER}/ServiceDeployment/Example_ProvidedServiceInstance.arxml"
    "cfg_ipc_explicit_someip_remote/${ARA_HEADER}/ServiceDeployment/Example_ServiceInterfaceDeployment.arxml"
    "../cfg_common/${ARA_HEADER}/AP_SWCL.arxml"
    "../cfg_common/${ARA_HEADER}/ApplicationDeployment/App1_Process.arxml"
    "../cfg_common/${ARA_HEADER}/ApplicationDeployment/App2_Process.arxml"
    "../cfg_common/${ARA_HEADER}/ApplicationDeployment/App3_Process.arxml"
    "../cfg_common/${ARA_HEADER}/ServiceDeployment/SDEventGroupTimingConfig.arxml"
    "../cfg_common/${ARA_HEADER}/MachineConfig/Machine_FS1.arxml"
    "../cfg_common/${ARA_HEADER}/MachineConfig/Machine_FS2.arxml"
    "../cfg_common/${ARA_HEADER}/ApplicationDesign/ApplicationDesign.arxml"
    "../cfg_common/${ARA_HEADER}/ApplicationDesign/App1_Executable.arxml"
    "../cfg_common/${ARA_HEADER}/ApplicationDesign/App2_Executable.arxml"
    "../cfg_common/${ARA_HEADER}/ApplicationDesign/App3_Executable.arxml"
)

set(DSOMEIP_FILES_FS1 "MachineDesign_FS1_someip.json")
set(DSOMEIP_FILES_FS2 "MachineDesign_FS2_someip.json")

comtest_add_test_controller_someip()
comtest_add_test_controller_explicit_ipc()

set(SWCL SWCL_1)

set(PROCS bt_instancespecifierstability_gtest bt_instancespecifierstability_app2 bt_instancespecifierstability_app3)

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
    DESTINATION ${INSTALL_FOLDER}/bin/FS2
    COMPONENT ${BASE_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

install(
    TARGETS ${BASE_TEST_NAME}_app2
    DESTINATION ${INSTALL_FOLDER}/bin/FS2
    COMPONENT COM_TEST_BT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

install(
    TARGETS ${BASE_TEST_NAME}_app3
    DESTINATION ${INSTALL_FOLDER}/bin/FS1
    COMPONENT ${BASE_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

install(
    TARGETS ${BASE_TEST_NAME}_app3
    DESTINATION ${INSTALL_FOLDER}/bin/FS1
    COMPONENT COM_TEST_BT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL)

set(SKIP_COMAPI "true")
set(SKIP_FLATCFG_DEPENDANCY "true")
setup_binary_test_gen()

add_dependencies(${BASE_TEST_NAME}${GTEST_EXE} ${THIS_TEST_NAME}_flatcfg)
add_dependencies(${BASE_TEST_NAME}${GTEST_EXE} ${THIS_TEST_NAME}_client_flatcfg)
add_dependencies(${BASE_TEST_NAME}${GTEST_EXE} ${THIS_TEST_NAME}_dsomeip)

# Workaround to reduce the no. of parallel vrte_fs_processor executions:
# Make dsomeip depend on ecucfg
add_dependencies(${THIS_TEST_NAME}_dsomeip ${THIS_TEST_NAME}_flatcfg)
