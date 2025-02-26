#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

if (${CONFIG_TYPE} STREQUAL "ECUCFG" AND NOT(${AR_VERSION} STREQUAL "R1810" ))

  get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
  add_custom_target(${THIS_TEST_NAME}-aux)
  add_dependencies(
    VRTE_QT ${THIS_TEST_NAME}-aux
  )

  set(EXM_CONFIG_LIB_NAME "ExMConfig-${THIS_TEST_NAME}")
  set(ECUCFG_PATH   "${CONAN_ECUCFG-CONFIGURATION_ROOT}/etc")
  set(ECUCFG_STRUCT "${ECUCFG_PATH}/config/ar-20-11/EXM_nodeStructure.ecucfg")
  set(EXM_ARA_EXEC_LIBS     "${CMAKE_SOURCE_DIR}/_bin/lib/librb-ara-exec.so")
  set(EXM_STATE_CLIENT_LIBS "${CMAKE_SOURCE_DIR}/_bin/lib/librb-state-client.so")

  # Generate ecucfg & install the artifacts
    if((${AR_VERSION} STREQUAL "R2011") AND (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/arxml/ar-20-11))
        set(ARXML_PATH ${CMAKE_CURRENT_SOURCE_DIR}/arxml/ar-20-11/)
        MESSAGE(STATUS "ARXML_PATH - R2011 : ${ARXML_PATH}")
    elseif((${AR_VERSION} STREQUAL "R2111") AND (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/arxml/ar-21-11))
        set(ARXML_PATH ${CMAKE_CURRENT_SOURCE_DIR}/arxml/ar-21-11/)
        MESSAGE(STATUS "ARXML_PATH - R2111 : ${ARXML_PATH}")
    else()
        set(ARXML_PATH ${CMAKE_CURRENT_SOURCE_DIR}/arxml/)
        MESSAGE(STATUS "ARXML_PATH - Default : ${ARXML_PATH}")
    endif()

    execute_process(COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs -b ${ARXML_PATH} -fp **.arxml ecucfg -o ${CMAKE_CURRENT_SOURCE_DIR}/gen RESULT_VARIABLE CMD_ERROR_1 OUTPUT_FILE CMD_OUTPUT_1)

    MESSAGE(STATUS "VRTE_FS CMD_ERROR:" ${CMD_ERROR_1})
    MESSAGE(STATUS "VRTE_FS CMD_OUTPUT:" ${CMD_OUTPUT_1})
    set(ECUCFG_NODEDATA_PATH   "${ECUCFG_LIB_INCLUDE_DIR}/..")

    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/gen/EXM__nodeData.ecucfg")
        set(ECUCFG_DATA ${CMAKE_CURRENT_SOURCE_DIR}/gen/EXM___nodeData.ecucfg)
    else()
        set(ECUCFG_DATA ${CMAKE_CURRENT_SOURCE_DIR}/gen/prp_class1_swcl/EXM__prp_class1_swcl_nodeData.ecucfg)
    endif()

	  install (FILES   ${ECUCFG_AAP_ECU_CONFIGURATION_LIBRARIES} DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
	  
    if(${AR_VERSION} STREQUAL "R2011")
        install (FILES   ${ECUCFG_DATA}                          DESTINATION tests/VRTE_QT/${THIS_TEST_NAME}/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/ar-20-11)
    else()
        install (FILES   ${ECUCFG_DATA}                          DESTINATION tests/VRTE_QT/${THIS_TEST_NAME}/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/ar-21-11)
    endif()

  # build shared library for configuration
  #add_subdirectory(exm_config)

  add_library (${EXM_CONFIG_LIB_NAME} SHARED
                      src/ExMConfig.cpp
                      src/ErrorHook.cpp)

  set_target_properties(${EXM_CONFIG_LIB_NAME} PROPERTIES OUTPUT_NAME "ExMConfig")
  target_link_libraries(${EXM_CONFIG_LIB_NAME} EXM::LOG)

  target_include_directories(${EXM_CONFIG_LIB_NAME} PRIVATE ./src/)
  target_include_directories(${EXM_CONFIG_LIB_NAME} PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
  target_include_directories(${EXM_CONFIG_LIB_NAME} PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
  target_include_directories(${EXM_CONFIG_LIB_NAME} PRIVATE ${EM_APPL}/deliverables/src/utils/inc)
  target_include_directories(${EXM_CONFIG_LIB_NAME} PRIVATE ${EM_APPL}/deliverables/src/log/inc)


  # Create executable for dummy application
  setup_qt_application(
    TARGET some_app
    SOURCES src/some_app.cpp
    LIBRARIES EXM::ARA_EXEC EXM::UTILS EXM::LDR ${GTEST_LIBS}
  )

  # Link rt and pthread libraries if the build environment is NOT QNX
  if (NOT ${TARGET} STREQUAL "QNX")
    target_link_libraries (some_app rt pthread)
  endif ()

  # install both demo_state_manager and dummy application
  #if(${TESTING})
  add_dependencies(
    ${THIS_TEST_NAME}-aux ${EXM_CONFIG_LIB_NAME}
  )

  install (TARGETS   ${EXM_CONFIG_LIB_NAME}                    DESTINATION tests/VRTE_QT/${THIS_TEST_NAME} COMPONENT VRTE_QT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
  install (FILES     ${EXM_ARA_EXEC_LIBS}                      DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
  install (FILES     ${EXM_STATE_CLIENT_LIBS}                  DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
  install (FILES     ${ECUCFG_LIB_LIBRARIES} DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
  #endif()

endif()
