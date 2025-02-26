#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

enable_testing()

# load testing cmake interface library
include(${PROJECT_SOURCE_DIR}/tests/VRTE_UT/tsync-testing.cmake)

if(WITH_TSYNC_UT)
	add_subdirectory(VRTE_UT)
endif()

if(WITH_TSYNC_QT)
    add_subdirectory(VRTE_BT)
    add_subdirectory(VRTE_CT)
endif()
