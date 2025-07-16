#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
setup_component_test_base()

target_sources(gtest_${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                T_FuncGroups_FGM.cpp)

target_link_libraries(gtest_${THIS_TEST_NAME}
    EXM::FGM
    EXM::APW
    EXM::FGCLT
    EXM::FGCTRL
    EXM::UTILS
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    EXM::TEST_SUPPORT)

add_custom_target(gtest_${THIS_TEST_NAME}_AUX)
add_dependencies(gtest_${THIS_TEST_NAME} gtest_${THIS_TEST_NAME}_AUX)

add_executable (gtest_StateClient
                gtest_main.cpp
                T_FuncGroups_StateClient.cpp)

target_include_directories(gtest_StateClient PRIVATE
                ${EM_APPL}/deliverables/src/state_client/inc/)

target_link_libraries(gtest_StateClient
    EXM::STATE_CLIENT
    EXM::UTILS
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    EXM::TEST_SUPPORT
    ${core-types_LIBRARIES})


add_dependencies(
  gtest_${THIS_TEST_NAME}_AUX gtest_StateClient
)

if (${TARGET} STREQUAL "QNX")
  target_link_libraries (gtest_${THIS_TEST_NAME})
else ()
  target_link_libraries (gtest_${THIS_TEST_NAME} rt pthread)
  target_link_libraries (gtest_StateClient rt pthread)
endif ()

install (TARGETS gtest_StateClient 
          DESTINATION tests/CT/state_client_process 
          COMPONENT VRTE_CT
          PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
          EXCLUDE_FROM_ALL)

#The following commands will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/CT/state_client_process COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS gtest_StateClient DESTINATION tests/CT/state_client_process COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
 