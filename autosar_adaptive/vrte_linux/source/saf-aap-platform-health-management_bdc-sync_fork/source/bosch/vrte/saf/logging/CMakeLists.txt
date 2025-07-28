#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# ###############################################
# Build all variants for internal logging library
# ###############################################

    # LOG_TYPE 0: Logging disabled
    # LOG_TYPE 1: Log to console (std::cout)
    # LOG_TYPE 2: Log to dlt

# Logging disabled library
add_library(logging-disabled OBJECT
    Logging_ISafetyLogger.cpp
)
target_compile_definitions(logging-disabled PRIVATE LOG_TYPE=0)
target_include_directories(logging-disabled
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# Logging to console library
add_library(logging-console OBJECT
    Logging_ISafetyLogger.cpp
    Logging_LogToConsole.cpp
)
target_compile_definitions(logging-console PRIVATE LOG_TYPE=1)
target_include_directories(logging-console
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# Logging to dlt library
add_library(logging-dlt OBJECT
    Logging_ISafetyLogger.cpp
    Logging_LogToDlt.cpp
    PhmLogger.cpp
)
target_compile_definitions(logging-dlt PRIVATE LOG_TYPE=2)
target_include_directories(logging-dlt
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/source
)
target_link_libraries(logging-dlt 
    PUBLIC 
        vrte::log-framework-if
)

# Select logging method
if(LOG_METHOD STREQUAL "disabled")
    add_library(logging ALIAS logging-disabled)
elseif(LOG_METHOD STREQUAL "console")
    add_library(logging ALIAS logging-console)
elseif(LOG_METHOD STREQUAL "dlt")
    add_library(logging ALIAS logging-dlt)
else()
    message(FATAL_ERROR "Invalid LOG_METHOD defined (disabled, console, dlt): " ${LOG_METHOD})
endif()
