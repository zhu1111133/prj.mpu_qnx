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
                T_PRD_MFE_FDS.cpp
                exm_config/src/ErrorHook.cpp
                exm_config/src/ExMConfig.cpp
                )
                

target_link_libraries(gtest_${THIS_TEST_NAME}
    EXM::MFE
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    test_support)
      
add_custom_target(gtest_${THIS_TEST_NAME}_AUX)
add_dependencies(gtest_${THIS_TEST_NAME} gtest_${THIS_TEST_NAME}_AUX)

add_executable (test_app_1
                test_app_1.cpp)
target_link_libraries(test_app_1
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    test_support
    ${core-types_LIBRARIES})
        
add_executable (test_app_reporting
                test_app_reporting.cpp)
target_link_libraries(test_app_reporting
    EXM::ARA_EXEC
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    test_support
    ${core-types_LIBRARIES})
target_include_directories(test_app_reporting PUBLIC ${EM_APPL}/deliverables/inc/${AR_VERSION}/)

add_dependencies(
  gtest_${THIS_TEST_NAME}_AUX test_app_1 test_app_reporting
)

if (${TARGET} STREQUAL "QNX")
  target_link_libraries (gtest_${THIS_TEST_NAME})
else ()
  target_link_libraries (gtest_${THIS_TEST_NAME} rt pthread)
endif ()


install (TARGETS test_app_1 DESTINATION tests/CT/prd_mfe_fds COMPONENT VRTE_CT
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE EXCLUDE_FROM_ALL)
install (TARGETS test_app_reporting DESTINATION tests/CT/prd_mfe_fds COMPONENT VRTE_CT
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE EXCLUDE_FROM_ALL)


#The following commands will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/CT/prd_mfe_fds COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS test_app_1 DESTINATION tests/CT/prd_mfe_fds COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS test_app_reporting DESTINATION tests/CT/prd_mfe_fds COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)