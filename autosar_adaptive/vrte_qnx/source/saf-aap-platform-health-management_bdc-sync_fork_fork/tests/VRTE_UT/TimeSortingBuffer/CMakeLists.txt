#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
cmake_minimum_required (VERSION 3.8.2)

phm_ut(NAME TimeSortingBuffer_UT
    SRC_FILE TimeSortingBuffer_UT.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/common/TimeSortingBuffer.hpp
    INCLUDES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/common
    )
