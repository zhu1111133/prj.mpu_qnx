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
                APL_Instance_UT.cpp
                APL_Launcher_UT.cpp
                APL_Operation_UT.cpp
                APL_PJIF_14622_UT.cpp
                APL_StartStop_UT.cpp
                APL_StartStop_Dependencies_UT.cpp
                APL_StartStop_Timeout_UT.cpp
                APL_Timeout_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/ApplicationInstance.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/ApplicationLauncher.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/Notifiers.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/Timeout.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/Operation.cpp
                )

add_test(COMPONENT.APL ${THIS_TEST_NAME})

set_tests_properties(COMPONENT.APL
        PROPERTIES
        TIMEOUT 120)
target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::APL
    PRIVATE EXM::LOG
    PRIVATE EXM::UTILS
    PRIVATE EXM::REP
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE test_support)
