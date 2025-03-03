# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

init_qt()

if(${CONFIG_TYPE} STREQUAL "FLATBUFFER")
    # for now the only thing that needs to be changed from QT to QT is the AXMLS list
    manifests_generation_2_0(
        SWCL SWCL_ExM_QT_A
        ARXMLS ${CMAKE_CURRENT_SOURCE_DIR}/arxml_A/FunctionGroupSets_FunctionGroupSet_0.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml_A/Instance_sm_ExecutionManifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml_A/Machines_Machine_0.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml_A/ModeDeclarationGroups_ModeDeclarationGroup_0.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml_A/Process_C_ExecutionManifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml_A/prp_class1_swcl.arxml
    )

    manifests_generation_2_0(
        SWCL SWCL_ExM_QT_B
        ARXMLS ${CMAKE_CURRENT_SOURCE_DIR}/arxml_B/FunctionGroupSets_FunctionGroupSet_0.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml_B/Instance_sm_ExecutionManifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml_B/Machines_Machine_0.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml_B/ModeDeclarationGroups_ModeDeclarationGroup_0.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml_B/Process_C_ExecutionManifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml_B/Process_A_ExecutionManifest.arxml
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml_B/prp_class1_swcl.arxml
    )

    # set(ARXML_PATH_A ${CMAKE_CURRENT_SOURCE_DIR}/arxml_A/)
    # set(ARXML_PATH_B ${CMAKE_CURRENT_SOURCE_DIR}/arxml_B/)

    # execute_process(COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs -b ${ARXML_PATH_A} -fp **.arxml ecucfg -o ${CMAKE_CURRENT_SOURCE_DIR}/gen_A RESULT_VARIABLE CMD_ERROR_1 OUTPUT_FILE CMD_OUTPUT_1)
    # execute_process(COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs -b ${ARXML_PATH_B} -fp **.arxml ecucfg -o ${CMAKE_CURRENT_SOURCE_DIR}/gen_B RESULT_VARIABLE CMD_ERROR_1 OUTPUT_FILE CMD_OUTPUT_1)

    # ##############################################################################################
    # install the artifacts
    # set(ECUCFG_DATA_A ${CMAKE_CURRENT_SOURCE_DIR}/gen_A/prp_class1_swcl/EXM__prp_class1_swcl_nodeData.ecucfg)
    # set(ECUCFG_DATA_B ${CMAKE_CURRENT_SOURCE_DIR}/gen_B/prp_class1_swcl/EXM__prp_class1_swcl_nodeData.ecucfg)

    # install (FILES     ${ECUCFG_STRUCT}                          DESTINATION tests/VRTE_QT/${THIS_TEST_NAME}/gen_A/config/ar-20-11)

    # install (FILES     ${ECUCFG_DATA_A}                          DESTINATION tests/VRTE_QT/${THIS_TEST_NAME}/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/ar-21-11)
    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${THIS_TEST_NAME}/exm__SWCL_ExM_QT_A_flatcfg.bin DESTINATION tests/VRTE_QT/${THIS_TEST_NAME}/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/ar-21-11)

    # install (FILES     ${ECUCFG_STRUCT}                          DESTINATION tests/VRTE_QT/${THIS_TEST_NAME}/gen_B/config/ar-20-11)

    # install (FILES     ${ECUCFG_DATA_B}                          DESTINATION tests/VRTE_QT/${THIS_TEST_NAME}/gen_B/config/ar-21-11)
    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${THIS_TEST_NAME}/exm__SWCL_ExM_QT_B_flatcfg.bin DESTINATION tests/VRTE_QT/${THIS_TEST_NAME}/gen_B/config/ar-21-11)

    # ##############################################################################################
    # Install common mocks
    if(NOT ${LOGGER_TYPE} STREQUAL "ARALOG")
        install(TARGETS mock_librb-aralog DESTINATION tests/VRTE_QT/${THIS_TEST_NAME} COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
    endif()

else()
    message(FATAL_ERROR "Unknown configuration type: ${CONFIG_TYPE}")
endif()

# #######################################################################################
set(EXM_ARA_EXEC_LIB "${CMAKE_SOURCE_DIR}/_bin/lib/librb-ara-exec.so")
message(STATUS "EXM_ARA_EXEC_LIB =         ${EXM_ARA_EXEC_LIB}")

# Create executable for test application - Process A
setup_qt_application(
    TARGET processA
    SOURCES process_A.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC UCMS::ucm-aap-ipc_cxx
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for test application - Process SM
setup_qt_application(
    TARGET Instance_SM
    SOURCES Instance_SM.cpp
    LIBRARIES ${GTEST_LIBS} EXM::LOG EXM::STATE_CLIENT EXM::UTILS EXM::ARA_EXEC UCMS::ucm-aap-ipc_cxx
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for test application - Process B
setup_qt_application(
    TARGET processB
    SOURCES process_B.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC UCMS::ucm-aap-ipc_cxx
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for test application - Process C
setup_qt_application(
    TARGET process_C
    SOURCES process_C.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC UCMS::ucm-aap-ipc_cxx
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Link rt and pthread libraries if the build environment is NOT QNX
if(NOT ${TARGET} STREQUAL "QNX")
    target_link_libraries(processA rt pthread)
    target_link_libraries(processB rt pthread)
    target_link_libraries(process_C rt pthread)
    target_link_libraries(Instance_SM rt pthread)
endif()

install(FILES ${EXM_ARA_EXEC_LIB} DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
