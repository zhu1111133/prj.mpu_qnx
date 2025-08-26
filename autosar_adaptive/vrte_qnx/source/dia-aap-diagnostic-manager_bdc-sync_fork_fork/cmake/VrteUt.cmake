# @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

cmake_minimum_required(VERSION 3.13)

# This custom target can be used if you only want to build the VRTE UTs
add_custom_target(vrte_uts)

# Add the target to the ut target
if(NOT TARGET ut)
    add_custom_target(ut)
endif()
add_dependencies(ut vrte_uts)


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

    set(cpps_under_test ${ARGS_SOURCES_CPP})
    list(FILTER cpps_under_test EXCLUDE REGEX "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/.*")
    list(LENGTH cpps_under_test number_of_cpps_under_test)
    # TODO: This should be reduced to one if we remove the separate file for Impl classes or detect them properly.
    if(${number_of_cpps_under_test} GREATER 2)
        message(SEND_ERROR "UT ${target_name} has too many files under test")
    endif()

    set(includes_under_test ${ARGS_INCLUDE_DIRS})
    list(FILTER includes_under_test EXCLUDE REGEX "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/.*")

    set(includes_from_test ${ARGS_INCLUDE_DIRS})
    list(REMOVE_ITEM includes_from_test ${includes_under_test})

    add_executable(${target_name} EXCLUDE_FROM_ALL ${ARGS_SOURCES_CPP})
    add_dependencies(vrte_uts ${target_name})

    coverage_ctc_instrument_target(${target_name})
    if(${BUILD_COVERAGE} STREQUAL "gcov")
        set_target_properties(${target_name}
            PROPERTIES
            LINK_FLAGS "-ftest-coverage -fprofile-arcs -fprofile-dir=./"
        )
        target_compile_options(${target_name} PUBLIC "-ftest-coverage" "-fprofile-arcs" "-fprofile-dir=tmp")
    endif()

    # Make sure that headers for unit under test are discovered first if they are included using quotes
    foreach(include_under_test IN LISTS includes_under_test)
        target_compile_options(${target_name} PRIVATE "SHELL:-iquote \"${include_under_test}\"")
    endforeach()

    target_include_directories(${target_name} BEFORE PRIVATE ${includes_under_test})
    target_include_directories(${target_name} BEFORE PRIVATE "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mock_externals")
    target_include_directories(${target_name} BEFORE PRIVATE ${includes_from_test})

    target_link_libraries(${target_name}
        PRIVATE
            GTest::gmock_main
    )

    # Unit tests may use ara::core because it is essentially an extension of our std lib.
    target_include_directories(${target_name} PRIVATE
        ${core-types_INCLUDE_DIRS}
    )
    target_link_libraries(${target_name}
        PRIVATE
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
endfunction(add_vrte_ut)
