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

set(TARGET_NAME "${THIS_TEST_NAME}_app1")

add_component_test(
    EXECUTABLE_NAME
        ${TARGET_NAME}
    SOURCES
        GatewayFlatbufferReader_CT.cpp
    LINK_LIBS
        GTest::gtest_main
        gateway_config
    DEPENDENCIES
        ${THIS_TEST_NAME}_flatcfg
)

add_subdirectory(cfg)
