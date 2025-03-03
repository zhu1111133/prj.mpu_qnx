#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_custom_target(stm-ut)
add_custom_target(stm-ct)
include(googletest)
include(stm_unittest)
enable_testing()

add_subdirectory(VRTE_UT)
add_subdirectory(VRTE_CT)
