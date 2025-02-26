#
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#

cmake_minimum_required(VERSION 3.13)

# This custom target can be used if you only want to build the VRTE UTs
add_custom_target(ut)

#[[.rst:
.. command::add_vrte_ut

    Adds a unit test.

        add_vrte_ut(<target_name> [VERBOSE]
            SOURCES_CPP <service_name>...
            INCLUDE_DIRS <service_name>...
        )

    ``SOURCES_CPP``
        A list of fully qualified cpp sources files to build the unit test.
    ``INCLUDE_DIRS``
        A list of fully qualified include dirs needed to build the unit test.
    ``VERBOSE``
        Prints additional status messages (for debugging the build process)
#]]
function(add_vrte_ut target_name)
    set(usage [[
Usage:
    add_vrte_ut(<target_name>
        SOURCES_CPP <source_file>...
        INCLUDE_DIRS <include_dir>...
    )
]])

    set(options VERBOSE)
    set(oneValueArgs)
    set(multiValueArgs SOURCES_CPP INCLUDE_DIRS)
    cmake_parse_arguments(PARSE_ARGV 1 ARGS
        "${options}"
        "${oneValueArgs}"
        "${multiValueArgs}"
    )
    if(DEFINED ARGS_UNPARSED_ARGUMENTS)
        message(WARNING "Unrecognized arguments: ${ARGS_UNPARSED_ARGUMENTS}\n${usage}")
    endif()

    if(ARGS_VERBOSE)
        message(STATUS "Adding VRTE UT ...")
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

    project(${target_name})

    add_executable(${target_name} EXCLUDE_FROM_ALL ${ARGS_SOURCES_CPP})
    target_sources(${target_name} PRIVATE ../sync/SyncStub.cpp)
    add_dependencies(ut ${target_name})

    if(${do_Coverage} STREQUAL "ctc")
        coverage_instrument_targets(
            VERBOSE TARGETS ${target_name}
        )
    elseif(${do_Coverage} STREQUAL "gcov")
        set_target_properties(${target_name}
            PROPERTIES
            LINK_FLAGS "-ftest-coverage -fprofile-arcs -fprofile-dir=./"
        )
        target_compile_options(${target_name} PUBLIC "-ftest-coverage" "-fprofile-arcs" "-fprofile-dir=tmp")
    endif()

    target_include_directories(${target_name} BEFORE PRIVATE ${ARGS_INCLUDE_DIRS})

    target_link_libraries(${target_name} PRIVATE
        GTest::gmock_main
        ${core-types_LIBRARIES}
    )

    # Treat warnings as errors
    target_compile_options(${target_name} PRIVATE
        $<$<OR:$<CXX_COMPILER_ID:QCC>,$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>>:
            -Werror>

        # Temporarily disable this warning for all compilers
        # TODO: fix and remove this work around
        $<$<OR:$<CXX_COMPILER_ID:QCC>,$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>>:
            -Wno-error=unknown-pragmas>
    )

    # Strip target after linking
    if(DO_STRIP)
        add_custom_command(TARGET ${target_name} POST_BUILD COMMAND ${CMAKE_STRIP} --strip-all $<TARGET_FILE:${target_name}>)
    endif()
endfunction(add_vrte_ut)
