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
                APL_APW_FGM_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/ApplicationInstance.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/ApplicationLauncher.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/Notifiers.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/Timeout.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/Operation.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_worker/src/ApplicationWorker.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_worker/src/ApplicationWorkerRequest.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupManager.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroup.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupContainer.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/src/AppInstanceController.cpp
                )

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::FGM
    PRIVATE EXM::APW
    PRIVATE EXM::APL
    PRIVATE EXM::REP
    PRIVATE EXM::UTILS
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE test_support)
