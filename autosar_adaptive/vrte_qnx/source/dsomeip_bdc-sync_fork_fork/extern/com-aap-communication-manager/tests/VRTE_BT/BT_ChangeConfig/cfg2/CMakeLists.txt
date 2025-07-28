#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

############################################
# Set configuration parameters
############################################

set(DSOMEIP_FILES_FS1
    "MachineDesign_FS1_someip.json")

set(DSOMEIP_FILES_FS2
    "MachineDesign_FS2_someip.json")

set(ARXML_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/../cfg/${ARA_HEADER}/AP_SWCL.arxml"
    "${ARA_HEADER}/ServiceDeployment/ProvidedServiceInstance.arxml"
    "${ARA_HEADER}/ServiceDeployment/RequiredServiceInstance.arxml"
    "${ARA_HEADER}/MachineConfig/Machine_FS1.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../cfg/${ARA_HEADER}/ServiceDeployment/SDEventGroupTimingConfig.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../cfg/${ARA_HEADER}/ServiceDeployment/ServiceInterfaceDeployment.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../cfg/${ARA_HEADER}/ApplicationDeployment/App1_Process.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../cfg/${ARA_HEADER}/ApplicationDesign/ApplicationDesign.arxml"
    "${CMAKE_CURRENT_SOURCE_DIR}/../cfg/${ARA_HEADER}/ApplicationDesign/App1_Executable.arxml")

comtest_add_common_arxmls()

set(SWCL SWCL_1)

set(PROCS bt_changeconfig_fs1_gtest)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

set(GEN_FOLDER2 "${CMAKE_CURRENT_BINARY_DIR}/../_gen2")

############################################
# Add targets for generated files
############################################

add_vrte_flatcfg_config(${THIS_TEST_NAME}_flatcfg2
    ARXMLS
        ${ARXML_FILES}
    GEN_DIR
        ${GEN_FOLDER2}
    FC
        com
)

add_vrte_com_proc_flatcfg_config(${THIS_TEST_NAME}_client_flatcfg2
    SWCL
        ${SWCL}
    ARXMLS
        ${ARXML_FILES}
    PROCS
        ${PROCS}
    GEN_DIR
        ${GEN_FOLDER2}
)

add_vrte_dsomeip_config(${THIS_TEST_NAME}_dsomeip2
    OUTPUT_FILES
        ${DSOMEIP_FILES_FS2}
    ARXMLS
        ${ARXML_FILES}
    GEN_DIR
        ${GEN_FOLDER2}
)

##################################################################
# Set dependencies to ecucfg and dsomeip and the common log ecucfg
##################################################################

add_dependencies(${THIS_TEST_NAME}
    ${THIS_TEST_NAME}_flatcfg2)
add_dependencies(${THIS_TEST_NAME} 
    ${THIS_TEST_NAME}_client_flatcfg2)
add_dependencies(${THIS_TEST_NAME}
    ${THIS_TEST_NAME}_dsomeip2)
# Workaround to reduce the no. of parallel vrte_fs_processor executions:
# Make dsomeip depend on ecucfg
add_dependencies(${THIS_TEST_NAME}_dsomeip2
    ${THIS_TEST_NAME}_flatcfg2)

############################################
# Install the generated files
############################################

install(
    DIRECTORY "${GEN_FOLDER2}/"
    DESTINATION ${INSTALL_FOLDER}/bin/FS2/flatcfg
    COMPONENT ${THIS_TEST_NAME}
    EXCLUDE_FROM_ALL
    FILES_MATCHING PATTERN "*_flatcfg.bin"
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

install(
    DIRECTORY "${GEN_FOLDER2}/"
    DESTINATION ${INSTALL_FOLDER}/bin/FS2/flatcfg
    COMPONENT COM_TEST_BT
    EXCLUDE_FROM_ALL
    FILES_MATCHING PATTERN "*_flatcfg.bin"
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

list(TRANSFORM DSOMEIP_FILES_FS1
    PREPEND "${GEN_FOLDER2}/"
    OUTPUT_VARIABLE DSOMEIP_PATHS_FS1)

install(
    FILES ${DSOMEIP_PATHS_FS1}
    RENAME ${DSOMEIP_FILES_FS2}
    DESTINATION ${INSTALL_FOLDER}/bin/FS2/config/
    COMPONENT ${THIS_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE
    EXCLUDE_FROM_ALL)

install(
    FILES ${DSOMEIP_PATHS_FS1}
    RENAME ${DSOMEIP_FILES_FS2}
    DESTINATION ${INSTALL_FOLDER}/bin/FS2/config/
    COMPONENT COM_TEST_BT 
    PERMISSIONS OWNER_READ OWNER_WRITE
    EXCLUDE_FROM_ALL)
