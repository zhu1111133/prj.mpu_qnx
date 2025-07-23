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

target_sources(${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                ExecutionManagerBase_UT.cpp
                exm_config/src/ExMConfig.cpp
                exm_config/src/ErrorHook.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/execution_manager_base/src/ExecutionManagerBase.cpp
                )

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::EM_BASE
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE test_support)

add_subdirectory(exm_config)