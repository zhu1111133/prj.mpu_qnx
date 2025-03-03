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

target_sources(${THIS_TEST_NAME}
    PRIVATE
        FlatCfgReader_CT.cpp
)

target_link_libraries(${THIS_TEST_NAME}
    gateway_config
)

add_subdirectory(cfg)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(test.json.in test.json @ONLY)
