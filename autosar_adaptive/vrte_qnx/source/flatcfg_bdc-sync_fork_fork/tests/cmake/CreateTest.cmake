# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# ---- Create Test ----

# Creates a target to build a test executable, and registers it with CTest.
# Expects a target named ${test_target_name}-${kind} to exist.
# E.g. if you call it as create_test(BT ...) then ${test_target_name}-bt must exist.
#
# Naming:
# - created target -> ${test_target_name}-${kind}-${name} (e.g. ${test_target_name}-bt-SomeExample)
# - executable name -> ${name} (e.g. SomeExample)
# - install directory -> ${CMAKE_INSTALL_TESTDIR}/VRTE_${KIND}/${name} (e.g. share/test/VRTE_BT/SomeExample)
#
# Hierarchy:
# - ${test_target_name} -> base custom target & component (build/install)
# - ${test_target_name}-${kind} -> custom target & component (build/install) for all tests of a specific kind
# - ${test_target_name}-${kind}-${name} -> executable target for a single test
#
# _create_test(
#     BT|CT|UT <name>
#     [INCLUDE <item>...]
#     [SOURCE <item>...]
#     [LINK <item>...]
# )
function(_create_test)

    # setup what arguments we expect
    set(all_kinds "BT;CT;UT")  # list of all kinds we can iterate over
    set(all_kinds_opt_msg "BT|CT|UT")  # string to use in debug message

    cmake_parse_arguments(
        "ARG"
        ""
        "${all_kinds}"
        "INCLUDE;SOURCE;LINK"
        "${ARGN}"
    )

    # check what test kinds are passed

    set(kind "")  # -> "bt"
    set(name "")  # ->value of "${ARG_BT}"
    # we turn 'kind' into a list so that we can check its length (but its length should be 1)
    # and name is just the last name we process
    foreach (ak IN LISTS all_kinds)
        # if(ARG_BT is a defined non-empty variable)
        if(ARG_${ak})
            string(TOLOWER "${ak}" ak_lower)
            # kind.append(bt)
            # name = value of ${ARG_BT}
            list(APPEND kind "${ak_lower}")
            set(name "${ARG_${ak}}")
        endif()
    endforeach()

    # we need kind as upper-case later on for install path
    string(TOUPPER "${kind}" kind_uc)


    # validate arguments

    # setup
    set(args_valid TRUE)
    set(LENGTH kind kinds_count)  # expected value is 1

    # go through all possible issues with arguments
    if(kinds_count LESS 1)
        message(WARNING "'${all_kinds_opt_msg}' option must be specified when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    elseif(kinds_count GREATER 1)
        message(WARNING "Only a single '${all_kinds_opt_msg}' option may be specified when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    elseif(TARGET ${name})
        message(WARNING "Test name must not be an existing target when invoking '${CMAKE_CURRENT_FUNCTION}', was passed: ${name}")
        set(args_valid FALSE)
    elseif("${name}" STREQUAL "")
        message(WARNING "Test name must not be empty when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()

    # check there are no leftover arguments
    if(DEFINED ARG_UNPARSED_ARGUMENTS)
        message(WARNING "The following arguments were not recognised when invoking '${CMAKE_CURRENT_FUNCTION}': ${ARG_UNPARSED_ARGUMENTS}")
        set(args_valid FALSE)
    endif()

    # abort if validation failed
    if(NOT args_valid)
        message(FATAL_ERROR "Aborting '${CMAKE_CURRENT_FUNCTION}' due to invalid arguments")
    endif()


    # create test target

    # setup
    set(base_target ${test_target_name})         # ${test_target_name}
    set(parent_target "${base_target}-${kind}")  # ${test_target_name}-bt
    set(target "${parent_target}-${name}")       # ${test_target_name}-bt-SomeExample

    # check target name matches pattern
    if(NOT "${target}" MATCHES ${ARA_TEST_CREATE_TARGETS_MATCHING})
        message(DEBUG "Skipping creation of test target ${target} (does not match ${ARA_TEST_CREATE_TARGETS_MATCHING})")
        return()
    endif()

    # create target
    add_executable("${target}")

    # add sources to target
    target_sources(
        "${target}" PRIVATE
        "${ARG_SOURCE}"
    )

    # add include directories
    # include/ is added as part of ${test_target_name}-include target
    target_include_directories(
        "${target}" SYSTEM PRIVATE
        "${ARG_INCLUDE}"
    )

    # link dependencies (all tests use GTest framework)
    target_link_libraries(
        "${target}" PRIVATE
        GTest::gtest_main
        GTest::gmock_main
        ${test_target_name}-include
        ${test_target_name}-source
        "${ARG_LINK}"
    )

    # require C++14 as minimum
    target_compile_features(
        "${target}" PRIVATE
        cxx_std_14
    )

    # set binary name instead of using default
    set_target_properties(
        "${target}" PROPERTIES
        OUTPUT_NAME "${name}"
    )

    # set macro for cpp code to know which test kind it's part of
    target_compile_definitions(
        "${target}" PRIVATE
        "VRTE_FLATCFG_${kind_uc}"
    )


    # register test with GTest/CTest and parent target

    # must be run in same directory scope as target
    gtest_add_tests(
        TARGET "${target}"
        TEST_LIST added_tests
    )

    # add label to tests so ctest can run them by kind
    foreach(test IN LISTS added_tests)
        set_property(
            TEST "${test}"
            APPEND PROPERTY LABELS "${kind}"
        )
    endforeach()

    # set build dependencies
    add_dependencies("${parent_target}" "${target}")


    # setup install of target

    if(NOT CMAKE_SKIP_INSTALL_RULES)

        set(dest_dir "${CMAKE_INSTALL_TESTDIR}/VRTE_${kind_uc}/${name}")

        # install test binary as part of ${test_target_name} component
        install(
            TARGETS "${target}"
            RUNTIME #
            DESTINATION "${dest_dir}"
            COMPONENT "${test_target_name}"
            ${test_exclude_from_all}
        )

        # install test binary as part of ${test_target_name}-${kind} component
        install(
            TARGETS "${target}"
            RUNTIME #
            DESTINATION "${dest_dir}"
            COMPONENT "${test_target_name}-${kind}"
            EXCLUDE_FROM_ALL
        )

    endif()

endfunction()


# Creates target ${test_target_name}-bt-<name> corresponding to BT test executable.
#
# create_bt(
#     NAME <name>
#     [SRC <item>...]
#     [INCLUDES <item>...]
#     [LINKS <item>...]
# )
function(create_bt)

    cmake_parse_arguments(
        "ARG"
        ""
        "NAME"
        "SRC;INCLUDES;LINKS"
        "${ARGN}"
    )

    _create_test(
        "${ARG_UNPARSED_ARGUMENTS}"
        BT      "${ARG_NAME}"
        INCLUDE "${ARG_INCLUDES}"
        SOURCE  "${ARG_SRC}"
        LINK
            vrte::flatcfg
            "${ARG_LINKS}"
    )

endfunction()


# Creates target ${test_target_name}-ct-<name> corresponding to CT test executable.
#
# create_ct(
#     NAME <name>
#     [SRC <item>...]
#     [INCLUDES <item>...]
#     [LINKS <item>...]
# )
function(create_ct)

    cmake_parse_arguments(
        "ARG"
        ""
        "NAME"
        "SRC;INCLUDES;LINKS"
        "${ARGN}"
    )

    _create_test(
        "${ARG_UNPARSED_ARGUMENTS}"
        CT      "${ARG_NAME}"
        SOURCE  "${ARG_SRC}"
        INCLUDE
            "$<BUILD_INTERFACE:${VRTE_FLATCFG_BINARY_DIR}/include>"
            "$<BUILD_INTERFACE:${VRTE_FLATCFG_SOURCE_DIR}/include>"
            "$<BUILD_INTERFACE:${VRTE_FLATCFG_SOURCE_DIR}/source>"
            "${ARG_INCLUDES}"
        LINK
            ara::core
            vrte::flatbuffers
            "${ARG_LINKS}"
    )

endfunction()


# Create target ${test_target_name}-ut-<name> corresponding to UT test executable.
#
# create_ut(
#     NAME <name>
#     [SRC <item>...]
#     [INCLUDES <item>...]
#     [LINKS <item>...]
#     [TESTED_FILES <path>...]
# )
function(create_ut)

    cmake_parse_arguments(
        "ARG"
        ""
        "NAME"
        "SRC;INCLUDES;LINKS;TESTED_FILES"
        "${ARGN}"
    )

    _create_test(
        "${ARG_UNPARSED_ARGUMENTS}"
        UT      "${ARG_NAME}"
        SOURCE  "${ARG_SRC}"
        INCLUDE
            "$<BUILD_INTERFACE:${VRTE_FLATCFG_BINARY_DIR}/include>"
            "$<BUILD_INTERFACE:${VRTE_FLATCFG_SOURCE_DIR}/include>"
            "$<BUILD_INTERFACE:${VRTE_FLATCFG_SOURCE_DIR}/source>"
            "${ARG_INCLUDES}"
        LINK
            ara::core
            vrte::flatbuffers
            "${ARG_LINKS}"
    )

    # register tested files
    set_property(
        TARGET ${test_target_name}-ut
        APPEND PROPERTY TESTED_FILES "${ARG_TESTED_FILES}"
    )

    # setup coverage for target if created
    if(ARA_TEST_CTC_COVERAGE AND TARGET "${test_target_name}-ut-${ARG_NAME}")

        # get the coverage package
        find_package(coverage REQUIRED)

        # instrument target with ctc code coverage
        coverage_instrument_targets(
            TARGETS "${test_target_name}-ut-${ARG_NAME}"
        )

    endif()

endfunction()


# Checks all cpp files in "/source" are listed in the TESTED_FILES option of at least one UT.
# Will cause a fatal error on failure unless NO_ABORT is passed.
#
# assert_all_source_files_tested_in_ut(
#     [NO_ABORT]
# )
function(assert_all_source_files_tested_in_ut)

    # parse and validate arguments

    cmake_parse_arguments(
        "ARG"
        "NO_ABORT"
        ""
        ""
        ${ARGN}
    )

    if(ARG_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR "The following arguments were not recognised when invoking '${CMAKE_CURRENT_FUNCTION}': ${ARG_UNPARSED_ARGUMENTS}")
    endif()


    # tested files

    get_target_property(tested_files ${test_target_name}-ut TESTED_FILES)

    if(NOT tested_files)
        set(tested_files "")
    else()
        # remove duplicates and non .c/.cpp files (we don't care about header files)
        list(FILTER tested_files INCLUDE REGEX "(\\.c|\\.cpp)$")
        list(REMOVE_DUPLICATES tested_files)
    endif()


    # source files

    get_target_property(raw_source_files ${target_name} SOURCES)
    set(source_files "")

    if(NOT raw_source_files)
        # we probably got the wrong target name or property name
        message(FATAL_ERROR "Couldn't find source files for UT check")
    else()
        # remove duplicates and non .c/.cpp files (we don't care about header files)
        list(FILTER raw_source_files INCLUDE REGEX "(\\.c|\\.cpp)$")
        list(REMOVE_DUPLICATES raw_source_files)
        # difficult to properly escape paths for regex, so just use a loop
        foreach(rsf IN LISTS raw_source_files)
            string(FIND "${rsf}" "${VRTE_FLATCFG_SOURCE_DIR}/source/" index)
            if("${index}" EQUAL 0)
                list(APPEND source_files "${rsf}")
            endif()
        endforeach()
    endif()


    # untested files

    set(untested_files "")

    foreach(sf IN LISTS source_files)
        if(NOT "${sf}" IN_LIST tested_files)
            list(APPEND untested_files "${sf}")
        endif()
    endforeach()


    # output

    list(LENGTH untested_files untested_file_count)
    list(LENGTH source_files source_file_count)

    message(NOTICE "-- Untested source files: ${untested_file_count}/${source_file_count}")
    foreach(uf IN LISTS untested_files)
        message(NOTICE " - ${uf}")
    endforeach()

    if(NOT ARG_NO_ABORT AND NOT "${untested_file_count}" EQUAL 0)
        message(FATAL_ERROR "All source files must be tested by a UT")
    endif()

endfunction()
