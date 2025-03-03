#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================


link_directories (${CMAKE_BINARY_DIR})

setup_component_test_base()

target_sources(gtest_${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                T_spawn_terminate_race.cpp
                )

add_custom_target(gtest_${THIS_TEST_NAME}_AUX)
add_dependencies(gtest_${THIS_TEST_NAME} gtest_${THIS_TEST_NAME}_AUX)

add_executable ( APPID_spawn_terminate_immediately app_terminate_immediately.cpp )

# the following includes are necessary because the test application uses the config header of PRD and utils
target_include_directories( gtest_${THIS_TEST_NAME}
    PUBLIC ${EM_APPL}/tests/common )
target_include_directories( APPID_spawn_terminate_immediately
    PUBLIC ${EM_APPL}/deliverables/src/prd_base/inc ${EM_APPL}/deliverables/src/utils/inc )

if (${TARGET} STREQUAL "QNX")
    target_link_libraries(gtest_${THIS_TEST_NAME}
        EXM::PRD
        ${GTEST_LIBS}
        EXM::TEST_COMMON
        EXM::TEST_SUPPORT
        EXM::TEST_SECPOL_IMPL
        )
    target_link_libraries( APPID_spawn_terminate_immediately test_support ${GTEST_LIBS} ${core-types_LIBRARIES})
else ()
    target_link_libraries(gtest_${THIS_TEST_NAME}
        EXM::PRD
        ${GTEST_LIBS}
        EXM::TEST_COMMON
        EXM::TEST_SUPPORT
        rt)
    target_link_libraries( APPID_spawn_terminate_immediately test_support ${GTEST_LIBS} rt ${core-types_LIBRARIES})
endif ()

add_dependencies(
  gtest_${THIS_TEST_NAME}_AUX  APPID_spawn_terminate_immediately
)

install (TARGETS APPID_spawn_terminate_immediately 
        DESTINATION tests/CT/prd_spawn_terminate_race 
        COMPONENT VRTE_CT
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        EXCLUDE_FROM_ALL)

#The following commands will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/CT/prd_spawn_terminate_race COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS APPID_spawn_terminate_immediately DESTINATION tests/CT/prd_spawn_terminate_race COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

install (FILES   ${log-framework-if_LIBRARIES} DESTINATION tests/CT/prd_spawn_terminate_race COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
