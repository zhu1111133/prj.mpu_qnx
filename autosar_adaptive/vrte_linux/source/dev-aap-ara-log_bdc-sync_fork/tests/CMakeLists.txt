#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2020-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Helps execute all tests under subdirs using ctest - Do not move!
enable_testing()

include(log-testing.cmake)

add_subdirectory(VRTE_UT)
add_subdirectory(VRTE_SCT)
add_subdirectory(VRTE_ST)
add_subdirectory(VRTE_BT)

#add_subdirectory(feature)  TODO:  Migrate and automate execution of ara-log featureTest. See AZB 31039
#add_subdirectory(smoketest) TODO: Migrate and automate execution of aralog-smoketest. See AZB 31038
