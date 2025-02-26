#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                StartupStateStarter_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/execution_manager_full/src/StartupStateStarter.cpp
                )

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::EM
    PRIVATE EXM::TEST_COMMON
    PRIVATE test_support)
