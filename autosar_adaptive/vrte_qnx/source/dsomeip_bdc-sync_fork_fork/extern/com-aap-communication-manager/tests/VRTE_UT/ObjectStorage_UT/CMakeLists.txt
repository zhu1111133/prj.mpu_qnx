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
        ObjectStorage_UT.cpp
)

target_link_include_directories(${THIS_TEST_NAME}
    com_utils
)

target_link_libraries(${THIS_TEST_NAME} PRIVATE
    ara_com
)



