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

# If you want to include the "PrivatePipeGoodCase" test, you will need to find
# a mechanism to build the child executable...
# Child_UT.cpp

target_sources(${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                FDS_Unit_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/fds/src/FileDescriptorServer.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/fds/src/ProcessFdInfo.cpp
                )


target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::FDS
    PRIVATE EXM::UTILS
    PRIVATE EXM::REP
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE test_support)
