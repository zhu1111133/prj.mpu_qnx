#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

#TODO: can this include be removed with a lib include?
include_directories(${EM_APPL}/deliverables/inc)
setup_component_test_base()

target_sources(gtest_${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                T_PRD_FDS.cpp
                T_PRD_StateReporter.cpp
                T_PRD_StateReporter_FDS.cpp
                )

target_link_libraries(gtest_${THIS_TEST_NAME}
    EXM::PRD
    EXM::ARA_EXEC
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    test_support)
target_include_directories(gtest_${THIS_TEST_NAME} PUBLIC ${EM_APPL}/deliverables/inc/${AR_VERSION}/)

add_custom_target(gtest_${THIS_TEST_NAME}_AUX)
add_dependencies(gtest_${THIS_TEST_NAME} gtest_${THIS_TEST_NAME}_AUX)

add_executable (dummy_app_prd_reporter
                dummy_app.cpp
                )

target_link_libraries(dummy_app_prd_reporter
    EXM::ARA_EXEC
    EXM::TEST_COMMON
    test_support
    ${core-types_LIBRARIES})

target_include_directories(dummy_app_prd_reporter PUBLIC ${EM_APPL}/deliverables/inc/${AR_VERSION}/)


add_executable (dummy_app_not_reporting
                dummy_app_not_reporting.cpp
                )

target_link_libraries(dummy_app_not_reporting
    EXM::ARA_EXEC
    EXM::TEST_COMMON
    test_support
    ${core-types_LIBRARIES})
target_include_directories(dummy_app_not_reporting PUBLIC ${EM_APPL}/deliverables/inc/${AR_VERSION}/)

add_dependencies(
  gtest_${THIS_TEST_NAME}_AUX dummy_app_prd_reporter dummy_app_not_reporting
)

if (${TARGET} STREQUAL "QNX")
else ()
  target_link_libraries (dummy_app_prd_reporter rt pthread)
  target_link_libraries (dummy_app_prd_reporter rt pthread)
  target_link_libraries (dummy_app_not_reporting rt pthread)
endif ()


install (TARGETS dummy_app_prd_reporter DESTINATION tests/CT/prd_reporter COMPONENT VRTE_CT
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE EXCLUDE_FROM_ALL)
install (TARGETS dummy_app_not_reporting DESTINATION tests/CT/prd_reporter COMPONENT VRTE_CT
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE EXCLUDE_FROM_ALL)

#The following commands will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/CT/prd_reporter COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS dummy_app_prd_reporter DESTINATION tests/CT/prd_reporter COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS dummy_app_not_reporting DESTINATION tests/CT/prd_reporter COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
