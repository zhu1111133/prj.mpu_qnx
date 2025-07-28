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
                APW_Core_UT.cpp
                APW_Requests_UT.cpp
                APW_StartAndCancel_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_worker/src/ApplicationWorker.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_worker/src/ApplicationWorkerRequest.cpp
                )


target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::APW
    PRIVATE EXM::UTILS
    PRIVATE EXM::REP
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE test_support)
