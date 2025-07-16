#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

stm_unittest(
    NAME
       shutdown_handler_UT
    SOURCES
       shutdown_handler_UT.cpp
    INCLUDE_DIRS
       ${PROJECT_SOURCE_DIR}
       ${PROJECT_SOURCE_DIR}/include
       ${PROJECT_SOURCE_DIR}/tests/VRTE_UT
       ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
       ${PER_LIB_INCLUDE_DIRS}
)
