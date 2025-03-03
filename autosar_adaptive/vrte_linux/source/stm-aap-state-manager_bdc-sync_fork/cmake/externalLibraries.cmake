#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

if(USE_EXM_THREADS)
    # exm-executionclient-lib
    find_package(EXM_EXECUTIONCLIENT_LIB NAMES exm-executionclient-lib CONFIG REQUIRED)
    if(!EXM_EXECUTIONCLIENT_LIB_FOUND)
        message(FATAL_ERROR "External library \"exm-executionclient-lib\" not found")
    endif()
endif()
