#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#==============================================================================
set(TARGET_NAME "${THIS_TEST_NAME}_app5")

add_component_test(
    EXECUTABLE_NAME
        ${TARGET_NAME}
    SOURCES
        Proxy_app5_CT.cpp
    LINK_LIBS
        GTest::gtest_main
        ${THIS_TEST_NAME}_comapi
        com_test_common
        pipc_tests_common
    DEPENDENCIES
        ${THIS_TEST_NAME}_client_flatcfg
)

target_link_include_directories(${TARGET_NAME} com_sd com_config)
