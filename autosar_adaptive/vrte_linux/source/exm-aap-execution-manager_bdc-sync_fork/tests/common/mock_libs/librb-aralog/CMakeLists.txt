#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

find_package(log-framework-if CONFIG REQUIRED)
add_library (mock_librb-aralog
            mock_librb-aralog.cpp 
            )
if(log-framework-if_FOUND)
    message(STATUS "log-framework-if was found")
    target_include_directories(mock_librb-aralog PRIVATE ${log-framework-if_INCLUDE_DIRS})
else()
    message(FATAL_ERROR "log-framework-if was not found!")
endif()

set_target_properties(mock_librb-aralog PROPERTIES OUTPUT_NAME "rb-aralog")

target_include_directories(mock_librb-aralog PUBLIC ${log-framework-if_MOCK_INCLUDE_DIRS})
