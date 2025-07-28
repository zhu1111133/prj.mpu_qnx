#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
if(${AR_VERSION} STREQUAL "R2111")

    set(THIS_TEST_NAME "state_client_r2111")
    set(EXM_CONFIG_LIB_NAME "ExMConfig-${THIS_TEST_NAME}")
    set(ECUCFG_PATH   "${ECUCFG_LIB_INCLUDE_DIR}/../etc")
    set(ECUCFG_STRUCT "${ECUCFG_PATH}/config/ar-20-11/EXM_nodeStructure.ecucfg")

    message(STATUS "THIS_TEST_NAME =      ${THIS_TEST_NAME}")
    message(STATUS "EXM_CONFIG_LIB_NAME = ${EXM_CONFIG_LIB_NAME}")
    message(STATUS "ECUCFG_PATH =         ${ECUCFG_PATH}")

    ###############################################################################################
    # Generate ecucfg
    set (VRTE_FS_COMMAND_1 $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs)
    set (VRTE_FS_ARG_1 -l loggingEcuCfg.txt -d -b ${CMAKE_CURRENT_SOURCE_DIR}/arxml/ -fp **.arxml)
    list(APPEND VRTE_FS_ARG_1 ecucfg)
    list(APPEND VRTE_FS_ARG_1 -o ${CMAKE_CURRENT_SOURCE_DIR}/gen)

    message(STATUS "VRTE_FS_COMMAND is: ${VRTE_FS_COMMAND_1}")
    message(STATUS "VRTE_FS_ARG is: ${VRTE_FS_ARG_1}")

    execute_process(COMMAND ${VRTE_FS_COMMAND_1} ${VRTE_FS_ARG_1}
    RESULT_VARIABLE CMD_ERROR_1
    OUTPUT_FILE CMD_OUTPUT_1)

    MESSAGE( STATUS "CMD_ERROR:" ${CMD_ERROR_1})
    MESSAGE( STATUS "CMD_OUTPUT:" ${CMD_OUTPUT_1})

    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/gen/EXM_nodeData.ecucfg")
        set(ECUCFG_DATA ${CMAKE_CURRENT_SOURCE_DIR}/gen/EXM_nodeData.ecucfg)
    else()                                                              
        set(ECUCFG_DATA ${CMAKE_CURRENT_SOURCE_DIR}/gen/prp_class1_swcl/EXM__prp_class1_swcl_nodeData.ecucfg)
    endif()
    MESSAGE( STATUS "ECUCFG_DATA:" ${ECUCFG_DATA})

    ###############################################################################################
    # Generate libs & executables

    setup_component_test_base()

    target_sources(gtest_${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                T_FunctionGroup.cpp
                T_FunctionGroupState.cpp
                T_SetState.cpp
                T_GetMachineState.cpp)

    target_include_directories(gtest_${THIS_TEST_NAME} PRIVATE
        ${EM_APPL}/deliverables/inc/${AR_VERSION}/
        ${EM_APPL}/deliverables/src/ara_exec_state_client/inc/)

    target_link_libraries(gtest_${THIS_TEST_NAME}
        ${GTEST_LIBS}
        EXM::TEST_SUPPORT
        EXM::TEST_COMMON
        EXM::ARA_EXEC
        EXM::STATE_CLIENT
        EXM::ARA_EXEC_STATE_CLIENT
        )

    add_custom_target(gtest_${THIS_TEST_NAME}_AUX)
    add_dependencies(gtest_${THIS_TEST_NAME} gtest_${THIS_TEST_NAME}_AUX)
        
    add_library (${EXM_CONFIG_LIB_NAME} SHARED
    exm_config/ExMConfig.cpp
    exm_config/ErrorHook.cpp)

    set_target_properties(${EXM_CONFIG_LIB_NAME} PROPERTIES OUTPUT_NAME "ExMConfig")

    add_dependencies(
        gtest_${THIS_TEST_NAME}_AUX ${EXM_CONFIG_LIB_NAME}
    )
    ##############################################################################
    # install all apps
    #The following command will no longer be used after the intoduction of conan recipe for building CT
    install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/CT/${THIS_TEST_NAME} COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
    
    install (FILES   ${ECUCFG_LIB_LIBRARIES} DESTINATION tests/CT/${THIS_TEST_NAME})

    #The following command will no longer be used after the intoduction of conan recipe for building CT
    install (TARGETS   ${EXM_CONFIG_LIB_NAME}                    DESTINATION tests/CT/${THIS_TEST_NAME} COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
   
    #install (FILES   ${ECUCFG_DATA}                            DESTINATION tests/CT/${THIS_TEST_NAME}/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/ar-20-11)
     
    install (TARGETS   ${EXM_CONFIG_LIB_NAME}                    
            DESTINATION tests/CT/${THIS_TEST_NAME} 
            COMPONENT VRTE_CT
            PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
            EXCLUDE_FROM_ALL)

endif()
