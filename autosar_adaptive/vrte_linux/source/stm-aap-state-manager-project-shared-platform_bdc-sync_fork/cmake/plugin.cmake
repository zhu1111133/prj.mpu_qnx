#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2022-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# We have three types of plugins:
#   1. STATIC library
#   2. SHARED library
#   3. DYNAMIC library
# When the option BUILD_STATIC_LIBS is set, all plugins will turn into STATIC libraries.

# add_plugin(
#   TARGET          rb-foo
#   SOURCES         foo.cpp
#   LIBRARIES       ${PROXY_LIB_NAME} ${SKELETON_LIB_NAME} araper core-types log-framework-if
#   INCLUDE_DIRS
#   TYPE            STATIC|SHARED|MODULE
#
#   FORCE_STATIC             ${BUILD_STATIC_LIBS}
#   FORCE_STATIC_LINK_TARGET ${DAEMON_BINARY_NAME}
#   GENERATE_MAPFILE         ${GENERATE_MAPFILE}
#)
function(add_plugin)
    cmake_parse_arguments(
        ARG        # Prefix
        ""         # Options
        "TARGET;TYPE;FORCE_STATIC_LINK_TARGET;FORCE_STATIC;GENERATE_MAPFILE" # Single-Value Args
        "SOURCES;INCLUDE_DIRS;LIBRARIES" # Multi-Val Args
        ${ARGN})

    set(LIBRARY_TYPE "${ARG_TYPE}")
    if(${ARG_FORCE_STATIC})
        message(STATUS "Forcing plugin into STATIC lib mode")
        set(LIBRARY_TYPE "STATIC")
    endif()

    add_library(${ARG_TARGET} ${LIBRARY_TYPE} ${ARG_SOURCES})

    target_include_directories(${ARG_TARGET} PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${ARG_INCLUDE_DIRS})

    target_link_libraries(${ARG_TARGET} PUBLIC
        stm-events
        stm-project
        ${ARG_LIBRARIES})

    if(NOT ${ARG_FORCE_STATIC})
        # Create map file
        if(${ARG_GENERATE_MAPFILE})
            set_target_properties(${ARG_TARGET} PROPERTIES LINK_FLAGS "-Wl,-Map=${ARG_TARGET}.map")
        endif()

        # Add fPIC for this library and all its dependencies.
        set_property(TARGET ${ARG_TARGET} PROPERTY POSITION_INDEPENDENT_CODE ON)
        foreach(DEPENDENCY ${ARG_LIBRARIES})
            set_property(TARGET ${DEPENDENCY} PROPERTY POSITION_INDEPENDENT_CODE ON)
        endforeach()
        install(TARGETS ${ARG_TARGET} LIBRARY DESTINATION "${PLUGIN_INSTALL_DIR}" OPTIONAL)
    endif()

    # Module type libraries are the real plugins and will be added to the
    # "stm-plugins" target collection. All other libraries are build or run-time
    # requirements to the stm-daemon and will therefore be added to the binary or
    # stm-daemon collection
    if(${LIBRARY_TYPE} STREQUAL "MODULE")
        add_dependencies(stm-plugins ${ARG_TARGET})
    elseif(${LIBRARY_TYPE} STREQUAL "SHARED")
        # add_dependencies(stm-daemon ${ARG_TARGET})
    elseif(${LIBRARY_TYPE} STREQUAL "STATIC")
        target_link_libraries(${ARG_FORCE_STATIC_LINK_TARGET} PRIVATE ${ARG_TARGET})
    else()
        message(FATAL_ERROR "Unknown library type: ${LIBRARY_TYPE}")
    endif()
endfunction()
