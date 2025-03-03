#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

if((${BUILD_UT} MATCHES "TRUE") OR (${BUILD_CT} MATCHES "TRUE"))
    include(googletest)
    include(stm_unittest)
endif()

if(${BUILD_UT} MATCHES "TRUE")
    add_subdirectory(VRTE_UT)
endif()

if(${BUILD_CT} MATCHES "TRUE")
    add_subdirectory(VRTE_CT)
endif()
