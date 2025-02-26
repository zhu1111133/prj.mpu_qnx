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
                T_getAppId.cpp
                )

add_executable ( APPID_testapp testapp.cpp )

target_link_libraries(gtest_${THIS_TEST_NAME}
    EXM::PRD
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    test_support
    )
target_include_directories(gtest_${THIS_TEST_NAME} PRIVATE ${EM_APPL}/deliverables/src/prd_qnx/inc)

target_link_libraries(APPID_testapp
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    test_support
    ${core-types_LIBRARIES})

add_dependencies(
    gtest_${THIS_TEST_NAME} APPID_testapp
)

if (${TARGET} STREQUAL "QNX")
else ()
    target_link_libraries (gtest_${THIS_TEST_NAME} rt)
endif ()

install (TARGETS APPID_testapp 
        DESTINATION tests/CT/prd_getAppId 
        COMPONENT VRTE_CT 
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE 
        EXCLUDE_FROM_ALL)

#The following commands will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/CT/prd_getAppId COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS APPID_testapp DESTINATION tests/CT/prd_getAppId COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
