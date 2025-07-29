#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        Apply_UT.cpp
        array_ref_UT.cpp
        CallbackDispatcher_UT.cpp
        ComErrcConverter_UT.cpp
        FixedCapacityData_UT.cpp
        FixedSizeQueue_UT.cpp
        HashFnv1a_UT.cpp
        Logger_UT.cpp
        Placeholder_UT.cpp
        Tags_UT.cpp
        ThreadPool_UT.cpp
)

target_link_include_directories(${THIS_TEST_NAME}
    com_utils
)

target_link_libraries(${THIS_TEST_NAME} PRIVATE
    ara_com
    com_test_common
)
