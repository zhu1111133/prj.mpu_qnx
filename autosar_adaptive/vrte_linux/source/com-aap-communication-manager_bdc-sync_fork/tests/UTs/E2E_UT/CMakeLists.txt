#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

if (gcov-coverage)
    message ("-- E2E_UT: generate test coverage")
    append_coverage_compiler_flags()
    setup_target_for_coverage(
        NAME ${THIS_TEST_NAME}_coverage
        EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${E2E_GTEST_RUNTIME_ARGS}
        EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
            "${CMAKE_SOURCE_DIR}/build/*"
            "${CMAKE_SOURCE_DIR}/extern/*"
            "${CMAKE_SOURCE_DIR}/source/ara/*"
            "${CMAKE_SOURCE_DIR}/source/binding_iox/*"
            "${CMAKE_SOURCE_DIR}/source/s2s/*"
            "${CMAKE_SOURCE_DIR}/source/serializer/*"
            "${CMAKE_SOURCE_DIR}/source/utils/*"
            "${CMAKE_SOURCE_DIR}/source/service_deployment/*"
            "${CMAKE_SOURCE_DIR}/tests/CTs/*"
            "${CMAKE_SOURCE_DIR}/tests/UTs/S2SEvents_UT/*"
            "${CMAKE_SOURCE_DIR}/tests/UTs/S2SLib_UT/*"
            "${CMAKE_SOURCE_DIR}/tests/common/*"
    )
endif()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        e2e_types_UT.cpp
        E2EFactory_UT.cpp
        Profile04_Common_UT.cpp
        Profile04_Checker_UT.cpp
        Profile04_Protector_UT.cpp
        Profile04m_Common_UT.cpp
        Profile04m_Checker_UT.cpp
        Profile04m_Protector_UT.cpp
        Profile05_Common_UT.cpp
        Profile05_Checker_UT.cpp
        Profile05_Protector_UT.cpp
        Profile06_Common_UT.cpp
        Profile06_Checker_UT.cpp
        Profile06_Protector_UT.cpp
        Profile07_Common_UT.cpp
        Profile07_Checker_UT.cpp
        Profile07_Protector_UT.cpp
        Profile11_Common_UT.cpp
        Profile11_Checker_UT.cpp
        Profile11_Protector_UT.cpp
        ProfileDisabled_Checker_UT.cpp
        ProfileDisabled_Protector_UT.cpp
        StateMachine_UT.cpp
        Crc_UT.cpp
)

# Enable access to private includes
target_link_include_directories(${THIS_TEST_NAME} com_e2e)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(${CMAKE_SOURCE_DIR}/tests/common/cfg/ut_common_test.json.in test.json)
