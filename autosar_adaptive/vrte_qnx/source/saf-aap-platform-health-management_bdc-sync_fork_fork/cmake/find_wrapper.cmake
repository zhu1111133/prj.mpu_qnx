#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Wrapper that can be used instead of find_package.
# The wrapper finds the package via find_package and assembles the individual exported variables
# into a cmake target that can be used with target_link_libraries call in case a target is not already exported.
# Currently known special cases for libraries that already export a target are Flatbuffers and com-communication-manager.
# The newly created target is named vrte::<target-name>
# Arguments:
# package_name : The name that would otherwise be passed to find_package(<package_name>)
macro(find_wrapper package_name)
    # Handle special cases.
    # Some libraries already export a target, in that case
    # we just add a common alias vrte:: for uniformity
    if(${package_name} MATCHES "com-communication-manager")
        find_package(com-communication-manager REQUIRED)
        add_library(vrte::com-communication-manager ALIAS COM::com-communication-manager)
    elseif(${package_name} MATCHES "pipc_sa")
        find_package(pipc_sa REQUIRED)
        add_library(vrte::pipc_sa ALIAS pipc_sa::pipc_sa)
    else()
        # For all dependencies that do not export a target,
        # we built our own target
        modern_find(TARGET_NAME ${package_name})
    endif()
endmacro()

# Helper macro that assembles the individual variables exported by cmake dependency into a target.
# For a <target-name> the following variables are expected to exist:
# * either TARGET_NAME_INCLUDE_DIRS TARGET_NAME_LIBRARIES}
# * or     target-name_INCLUDE_DIRS target-name_LIBRARIES}
# The newly created target is named vrte::<target-name>
macro(modern_find)
    set(options)
    set(oneValueArgs TARGET_NAME)
    set(multiValueArgs)
    cmake_parse_arguments(arg "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

    if(NOT TARGET ${arg_TARGET_NAME})
        find_package(${arg_TARGET_NAME} NAMES ${arg_TARGET_NAME} CONFIG REQUIRED)

        # Build the variable name that is exported by the ***Conifg.cmake file
        add_library(${arg_TARGET_NAME} IMPORTED INTERFACE)
        string(TOUPPER "${arg_TARGET_NAME}" LIB_NAME)
        string(REPLACE "-" "_" LIB_NAME "${LIB_NAME}")

        if(${LIB_NAME}_INCLUDE_DIRS OR ${LIB_NAME}_LIBRARIES)
            target_include_directories(${arg_TARGET_NAME} INTERFACE "${${LIB_NAME}_INCLUDE_DIRS}")
            target_link_libraries(${arg_TARGET_NAME} INTERFACE "${${LIB_NAME}_LIBRARIES}")
        elseif(${arg_TARGET_NAME}_INCLUDE_DIRS OR ${arg_TARGET_NAME}_LIBRARIES)
            target_include_directories(${arg_TARGET_NAME} INTERFACE "${${arg_TARGET_NAME}_INCLUDE_DIRS}")
            target_link_libraries(${arg_TARGET_NAME} INTERFACE "${${arg_TARGET_NAME}_LIBRARIES}")
        else()
            message(FATAL_ERROR "${arg_TARGET_NAME} cannot be built. Variables for include dirs and libraries cannot be found")
        endif()

        # Add namespace
        # Advantages:
        # * Easily differentiate external libraries from your own
        # * CMake will detect errors which would otherwise later result in linker errors
        add_library(vrte::${arg_TARGET_NAME} ALIAS ${arg_TARGET_NAME})
    endif()
endmacro()