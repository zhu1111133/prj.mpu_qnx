#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

cmake_minimum_required(VERSION 3.13)

# This custom target can be used if you only want to build the VRTE component tests
add_custom_target(vrte_cts)

# Add the target to the ct target
if(NOT TARGET ct)
    add_custom_target(ct)
endif()
add_dependencies(ct vrte_cts)

#[[.rst:
.. command::add_vrte_ct

    Adds a component test.

        add_vrte_ct(<target_name> [VERBOSE]
            COMPONENT <object library name>
            SOURCES_CPP <service_name>...
            INCLUDE_DIRS <service_name>...
        )
    ``COMPONENT``
        An already created cmake target which builds the object library currently under test.
    ``SOURCES_CPP``
        A list of fully qualified cpp sources files to build the component test.
    ``INCLUDE_DIRS``
        A list of fully qualified include dirs needed to build the component test.
    ``VERBOSE``
        Prints additional status messages (for debugging the build process)
#]]
function(add_vrte_ct target_name)
    set(usage [[
Usage:
    add_vrte_ct(<target_name>
        COMPONENT <cmake_object_library_target>
        SOURCES_CPP <source_file>...
        INCLUDE_DIRS <include_dir>...
    )
]])

    set(options VERBOSE)
    set(oneValueArgs)
    set(multiValueArgs COMPONENT SOURCES_CPP INCLUDE_DIRS)
    cmake_parse_arguments(PARSE_ARGV 1 ARGS
        "${options}"
        "${oneValueArgs}"
        "${multiValueArgs}"
    )
    if(DEFINED ARGS_UNPARSED_ARGUMENTS)
        message(WARNING "Unrecognized arguments: ${ARGS_UNPARSED_ARGUMENTS}\n${usage}")
    endif()

    if(ARGS_VERBOSE)
        message(STATUS "Adding VRTE CT ...")
        message(STATUS "Target name: ${target_name}")
        message(STATUS "Sources: ${ARGS_SOURCES_CPP}")
        message(STATUS "Include dirs: ${ARGS_INCLUDE_DIRS}")
    endif()

    # Check for required parameters
    if(NOT ARGS_SOURCES_CPP)
        message(FATAL_ERROR "Missing mandatory parameter SOURCES_CPP\n${usage}")
    elseif(NOT ARGS_INCLUDE_DIRS)
        message(FATAL_ERROR "Missing mandatory parameter INCLUDE_DIRS\n${usage}")
    endif()

    unset(component_src_list)
    if(ARGS_COMPONENT)
        # Check if the provided component is a cmake target.
        if(TARGET ${ARGS_COMPONENT})
            # Extract the source directory of target.
            get_target_property(COMPONENT_SRC_DIR ${ARGS_COMPONENT} SOURCE_DIR)
            # Extract source files built by the target.
            get_target_property(COMPONENT_SRCS    ${ARGS_COMPONENT} SOURCES)

            # Create absolute path for all the source files
            foreach(src IN LISTS COMPONENT_SRCS)
                get_filename_component(src "${src}"
                    ABSOLUTE BASE_DIR "${COMPONENT_SRC_DIR}"
                )
                # Build list of source files with absolute paths.
                list(APPEND component_src_list "${src}")
            endforeach()
        else()
            message(FATAL_ERROR "Provided component is not a cmake target --> ${ARGS_COMPONENT}")
        endif()
    endif()

    project(${target_name})

    add_executable(${target_name} EXCLUDE_FROM_ALL ${ARGS_SOURCES_CPP} ${component_src_list})
    add_dependencies(vrte_cts ${target_name})

    target_include_directories(${target_name} BEFORE PRIVATE ${ARGS_INCLUDE_DIRS})

    target_link_libraries(${target_name} PRIVATE GTest::gmock_main)

    # Component tests may use ara::core because it is essentially an extension of our std lib.
    target_include_directories(${target_name} PRIVATE
        ${core-types_INCLUDE_DIRS}
    )
    target_link_libraries(${target_name} PRIVATE
        ${core-types_LIBRARIES}
    )

    # Treat warnings as errors
    target_compile_options(${target_name} PRIVATE
        "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
    )

    # Strip target after linking
    if(DO_STRIP)
        add_custom_command(TARGET ${target_name} POST_BUILD COMMAND ${CMAKE_STRIP} --strip-all "$<TARGET_FILE:${target_name}>")
    endif()
endfunction(add_vrte_ct)
