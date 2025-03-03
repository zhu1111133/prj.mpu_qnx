#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
init_qt()

# Additional linker flags required for this test, excludes all unwanted libraries
set (ADDITIONAL_LINKER_FLAGS "-nodefaultlibs -lc -lm") 

setup_qt_application(
  TARGET ExM_library_check_QT
  SOURCES main.cpp GetLibraries.cpp T_LibraryCheck.cpp
  LIBRARIES ${GTEST_LIBS}
)

set(EXM_ARA_EXEC_LIB           "${CMAKE_SOURCE_DIR}/_bin/lib/librb-ara-exec.so")
message(STATUS "EXM_ARA_EXEC_LIB =         ${EXM_ARA_EXEC_LIB}")

if((${AR_VERSION} STREQUAL "R1911") OR (${AR_VERSION} STREQUAL "R2011") OR (${AR_VERSION} STREQUAL "R2111"))
    set(EXM_ARA_EXEC_STATECLIENT "${CMAKE_SOURCE_DIR}/_bin/lib/librb-ara-exec-state-client.so")
    message(STATUS "EXM_ARA_EXEC_STATECLIENT =   ${EXM_ARA_EXEC_STATECLIENT}")
endif()

set(EXM_VRTE_STATECLIENT "${CMAKE_SOURCE_DIR}/_bin/lib/librb-state-client.so")
message(STATUS "EXM_VRTE_STATECLIENT =   ${EXM_VRTE_STATECLIENT}")
message(STATUS "SAFE_JSON_PARSER_LIB_LIBRARIES : ${SAFE_JSON_PARSER_LIB_LIBRARIES}")

# Create executable for test application
setup_qt_application(
  TARGET lib_check_test_app
  SOURCES lib_check_test_app.cpp
  LIBRARIES EXM::ARA_EXEC_SHARED EXM::STATE_CLIENT_SHARED EXM::UTILS
  INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for test application
setup_qt_application(
  TARGET Standalone_app
  SOURCES Standalone_app.cpp
  LIBRARIES EXM::ARA_EXEC_SHARED
)

if(${AR_VERSION} STREQUAL "R1810")
#Add linker flags for Standalone_app
set_target_properties(Standalone_app PROPERTIES LINK_FLAGS ${ADDITIONAL_LINKER_FLAGS})
endif()

# Link libraries for test application
if((${AR_VERSION} STREQUAL "R1911") OR (${AR_VERSION} STREQUAL "R2011") OR (${AR_VERSION} STREQUAL "R2111"))
    

  target_link_libraries(lib_check_test_app
        EXM::ARA_EXEC_STATE_CLIENT_SHARED)
endif()

# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (lib_check_test_app rt pthread)
  target_link_libraries (Standalone_app rt pthread)
endif ()

# install the test application
install (FILES     ${EXM_ARA_EXEC_LIB}     DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
if((${AR_VERSION} STREQUAL "R1911") OR (${AR_VERSION} STREQUAL "R2011") OR (${AR_VERSION} STREQUAL "R2111"))
    install (FILES   ${EXM_ARA_EXEC_STATECLIENT}               DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
endif()
install (FILES   ${EXM_VRTE_STATECLIENT}                   DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
install (FILES   ${SAFE_JSON_PARSER_LIB_LIBRARIES}             DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
install (FILES   ${ECUCFG_LIB_LIBRARIES} DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
install (FILES   ${ECUCFG_STRUCT}                          DESTINATION tests/VRTE_QT/${THIS_TEST_NAME}/config/ar-20-11)
install (FILES   ${ECUCFG_DATA}                            DESTINATION tests/VRTE_QT/${THIS_TEST_NAME}/config/ar-20-11)

