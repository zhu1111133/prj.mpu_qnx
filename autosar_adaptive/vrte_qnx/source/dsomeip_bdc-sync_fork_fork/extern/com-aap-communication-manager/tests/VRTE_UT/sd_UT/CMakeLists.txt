#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        Client_UT.cpp
        FindServiceDispatcher_UT.cpp
        FirstLevelRegistry_UT.cpp
        GatewayClient_UT.cpp
        Runtime_UT.cpp
        SecondLevelRegistry_UT.cpp
        Server_UT.cpp
        ServiceHandleFilter_UT.cpp
)

target_link_include_directories(${THIS_TEST_NAME} com_sd)

target_link_libraries(${THIS_TEST_NAME} PRIVATE
    com_test_common
    pipc_tests_common
    ara_com
)



