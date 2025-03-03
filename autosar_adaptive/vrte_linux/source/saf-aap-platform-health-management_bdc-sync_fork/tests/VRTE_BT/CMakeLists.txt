#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

if(BUILD_PACKAGE_TEST_BT)
    add_subdirectory(pytest/RecoveryNotification)
    add_subdirectory(test_application)
endif()

if(   BUILD_PACKAGE_LIB
   OR BUILD_PACKAGE_TEST_BT)
    add_subdirectory(manual_test)
endif()
