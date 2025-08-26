# @copyright 2023 Robert Bosch GmbH. All rights reserved.

# ---- Create Test ----

# Creates a target to build a test executable, and registers it with CTest.
# Expects a target named ara-per-test-${kind} to exist.
# E.g. if you call it as create_test(BT ...) then ara-per-bt must exist.
#
# Naming:
# - created target -> ara-per-test-${kind}-${name} (e.g. ara-per-bt-SomeExample)
# - executable name -> ${name} (e.g. SomeExample)
# - install directory -> ${CMAKE_INSTALL_TESTDIR}/VRTE_${KIND}/${name} (e.g. share/test/VRTE_BT/SomeExample)
#
# Hierarchy:
# - ara-per-test -> base custom target & component (build/install)
# - ara-per-test-${kind} -> custom target & component (build/install) for all tests of a specific kind
# - ara-per-test-${kind}-${name} -> executable target for a single test
#
# create_test(
#     BT|SCT|UT <name>
#     [INCLUDE <item>...]
#     [SOURCE <item>...]
#     [LINK <item>...]
# )
function(create_test)

    # setup what arguments we expect

    set(all_kinds "BT;SCT;UT")  # list of all kinds we can iterate over
    set(all_kinds_opt_msg "BT|SCT|UT")  # string to use in debug message

    cmake_parse_arguments(
        "ARG"
        ""
        "${all_kinds}"
        "INCLUDE;SOURCE;LINK"
        ${ARGN}
    )


    # check what test kinds are passed

    set(kind "")  # -> "bt"
    set(name "")  # -> value of "${ARG_BT}"
    # we turn 'kind' into a list so that we can check its length (but its length should be 1)
    # and name is just the last name we process
    foreach(ak IN LISTS all_kinds)
        # if(ARG_BT is a defined non-emtpy variable)
        if(ARG_${ak})
            string(TOLOWER ${ak} ak_lower)
            # kind.append(bt)
            # name = value of ${ARG_BT}
            list(APPEND kind "${ak_lower}")
            set(name "${ARG_${ak}}")
        endif()
    endforeach()

    # we need kind as upper-case later on for install path
    string(TOUPPER "${kind}" kind_uc)


    # validate arguments

    set(args_valid TRUE)
    set(LENGTH kind kinds_count)  # expected value is 1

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

    if(DEFINED ARG_UNPARSED_ARGUMENTS)
        message(WARNING "The following arguments were not recognised when invoking '${CMAKE_CURRENT_FUNCTION}': ${ARG_UNPARSED_ARGUMENTS}")
        set(args_valid FALSE)
    endif()

    if(NOT args_valid)
        message(FATAL_ERROR "Aborting '${CMAKE_CURRENT_FUNCTION}' due to invalid arguments")
    endif()


    # setup test target

    set(base_target ara-per-test)              # ara-per-test
    set(parent_target ${base_target}-${kind})  # ara-per-test-bt
    set(target ${parent_target}-${name})       # ara-per-test-bt-SomeExample

    if(NOT "${target}" MATCHES ${ARA_PER_CREATE_TEST_TARGETS_MATCHING})
        message(DEBUG "Skipping creation of test target ${target} (does not match ${ARA_PER_CREATE_TEST_TARGETS_MATCHING})")
        return()
    endif()

    add_executable(
        ${target}
        ${ARG_SOURCE}
    )

    target_include_directories(
        ${target}
        PRIVATE
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/include>"
        ${ARG_INCLUDE}
    )

    target_link_libraries(
        ${target}
        PRIVATE
        GTest::gtest
        GTest::gmock
        ${ARG_LINK}
    )

    set_target_properties(
        ${target} PROPERTIES
        OUTPUT_NAME "${name}"
    )

    target_compile_definitions(
        ${target}
        PRIVATE
        "ARA_PER_${kind_uc}"
    )

    # remove warnings about designated initializers from mock helpers
    if("${kind}" STREQUAL "ut" OR "${kind}" STREQUAL "sct")
        target_compile_options(
            ${target}
            PRIVATE
            "$<$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:QCC>>:-Wno-missing-field-initializers>"
        )
    endif()


    # setup install of test

    if(NOT CMAKE_SKIP_INSTALL_RULES)

        set(dest_dir "${CMAKE_INSTALL_TESTDIR}/VRTE_${kind_uc}/${name}")

        # install test binary as part of ara-per-test component
        install(
            TARGETS ${target}
            RUNTIME #
            DESTINATION "${dest_dir}"
            COMPONENT ara-per-test
            ${test_exclude_from_all}
        )

        # install test binary as part of ara-per-test-${kind} component
        install(
            TARGETS ${target}
            RUNTIME #
            DESTINATION "${dest_dir}"
            COMPONENT "ara-per-test-${kind}"
            EXCLUDE_FROM_ALL
        )


        # install run scripts and generated binaries if not UT

        if(NOT "${kind}" STREQUAL "ut")

            # install run.sh and test_common.sh.inc as part of ara-per-test component
            install(
                PROGRAMS
                    "${CMAKE_CURRENT_SOURCE_DIR}/run.sh"
                    "${PROJECT_BINARY_DIR}/scripts/test_common.sh.inc"
                DESTINATION "${dest_dir}"
                COMPONENT ara-per-test
                ${test_exclude_from_all}
            )

            # install run.sh and test_common.sh.inc as part of ara-per-test-${kind} component
            install(
                PROGRAMS
                    "${CMAKE_CURRENT_SOURCE_DIR}/run.sh"
                    "${PROJECT_BINARY_DIR}/scripts/test_common.sh.inc"
                DESTINATION "${dest_dir}"
                COMPONENT "ara-per-test-${kind}"
                EXCLUDE_FROM_ALL
            )

            # install generated binaries as part of ara-per-test component
            install(
                DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/gen" OPTIONAL
                DESTINATION "${dest_dir}"
                COMPONENT ara-per-test
                ${test_exclude_from_all}
            )

            # install generated binaries as part of ara-per-test-${kind} component
            install(
                DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/gen" OPTIONAL
                DESTINATION "${dest_dir}"
                COMPONENT "ara-per-test-${kind}"
                EXCLUDE_FROM_ALL
            )

        endif()

    endif()


    # register test with GTest/CTest and parent target

    # must be run in same directory scope as target
    gtest_add_tests(TARGET ${target})

    add_dependencies(${parent_target} ${target})

endfunction()


# Creates target ara-per-test-bt-<name> corresponding to BT test executable.
#
# data_vrte_bt(
#     NAME <name>
#     [SRC <item>...]
#     [INCLUDES <item>...]
#     [LINKS <item>...]
# )
function(data_vrte_bt)

    cmake_parse_arguments(
        "ARG"
        ""
        "NAME"
        "SRC;INCLUDES;LINKS"
        ${ARGN}
    )

    create_test(
        ${ARG_UNPARSED_ARGUMENTS}
        BT      ${ARG_NAME}
        INCLUDE
            "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/source>"  # TODO: remove once Defect WI #44206 is fixed
             ${ARG_INCLUDES}
        SOURCE ${ARG_SRC}
        LINK
            ara::per
            ${ARG_LINKS}
    )

endfunction()


# Creates target ara-per-test-sct-<name> corresponding to SCT test executable.
#
# data_vrte_sct(
#     NAME <name>
#     [SRC <item>...]
#     [INCLUDES <item>...]
#     [LINKS <item>...]
# )
function(data_vrte_sct)

    cmake_parse_arguments(
        "ARG"
        ""
        "NAME"
        "SRC;INCLUDES;LINKS"
        ${ARGN}
    )

    create_test(
        ${ARG_UNPARSED_ARGUMENTS}
        SCT    ${ARG_NAME}
        SOURCE ${ARG_SRC}
        INCLUDE
            "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/include/${ARA_VERSION_FOLDER}>"
            "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/${ARA_VERSION_FOLDER}>"
            "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/source>"
            "$<BUILD_INTERFACE:${CORE_TYPE_INCLUDE_DIRS}>"
            "$<BUILD_INTERFACE:${LOG_FRAMEWORK_IF_INCLUDE_DIRS}>"
            "$<BUILD_INTERFACE:${LOG_FRAMEWORK_IF_MOCK_INCLUDE_DIRS}>"
             ${ARG_INCLUDES}
        LINK
            "$<BUILD_INTERFACE:$<LINK_ONLY:${CORE_TYPES_LIBRARIES}>>"
             ${ARG_LINKS}
    )

endfunction()


# Creates target ara-per-test-ut-<name> corresponding to UT test executable.
#
# data_vrte_ut(
#     NAME <name>
#     [SRC <item>...]
#     [INCLUDES <item>...]
#     [LINKS <item>...]
#     [TESTED_FILES <path>...]
# )
function(data_vrte_ut)

    cmake_parse_arguments(
        "ARG"
        ""
        "NAME"
        "SRC;INCLUDES;LINKS;TESTED_FILES"
        ${ARGN}
    )

    create_test(
        ${ARG_UNPARSED_ARGUMENTS}
        UT     ${ARG_NAME}
        SOURCE ${ARG_SRC}
        INCLUDE
            "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/include/${ARA_VERSION_FOLDER}>"
            "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/${ARA_VERSION_FOLDER}>"
            "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/source>"
            "$<BUILD_INTERFACE:${CORE_TYPE_INCLUDES_DIRS}"
            "$<BUILD_INTERFACE:${LOG_FRAMEWORK_IF_INCLUDE_DIRS}>"
            "$<BUILD_INTERFACE:${LOG_FRAMEWORK_IF_MOCK_INCLUDE_DIRS}>"
             ${ARG_INCLUDES}
        LINK
            "$<BUILD_INTERFACE:$<LINK_ONLY:${CORE_TYPES_LIBRARIES}>>"
             ${ARG_LINKS}
    )

    # register tested files
    set_property(
        TARGET ara-per-test-ut
        APPEND PROPERTY TESTED_FILES "${ARG_TESTED_FILES}"
    )

    # instrumentation only available on QNX at the moment
    # attempt to instrument target, but only if it was created
    if("${CMAKE_SYSTEM_NAME}" MATCHES "QNX" AND TARGET ara-per-test-ut-${ARG_NAME})

        # make note that we've configured code coverage instrumentation for at least one UT
        set_property(
            TARGET ara-per-test-ut
            PROPERTY CODE_COVERAGE_CONFIGURED TRUE
        )

        # set compiler & linker options for code coverage instrumentation
        target_compile_options(
            ara-per-test-ut-${ARG_NAME}
            PRIVATE "-fprofile-arcs -ftest-coverage -fprofile-dir=."
        )
        target_link_options(
            ara-per-test-ut-${ARG_NAME}
            PRIVATE "-fprofile-arcs"
        )

        # instrument target with ctc code coverage
        vrteb_instrument_ctc(
            TARGETS ara-per-test-ut-${ARG_NAME}
            LANG "CXX"
            SYM  "_allInOne"
        )

        # manually link ctchota target because vrteb_instrument_ctc doesn't do it
        # we disabled automatic linking because they used old practices incompatible with modern CMake
        target_link_libraries(
            ara-per-test-ut-${ARG_NAME}
            PRIVATE ctchota
        )

    endif()

endfunction()


# Checks all cpp files in "/source" are listed in the TESTED_FILES option of at least one UT.
# Will cause a fatal error on failure unless NO_ABORT is passed.
#
# data_vrte_ut_assert_all_files_tested(
#     [NO_ABORT]
# )
function(data_vrte_ut_assert_all_files_tested)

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

    get_target_property(tested_files ara-per-test-ut TESTED_FILES)

    if("${tested_files}" STREQUAL "tested_files-NOTFOUND")
        set(tested_files "")
    else()
        # remove duplicates and non .c/.cpp files (we don't care about header files)
        list(FILTER tested_files INCLUDE REGEX "(\\.c|\\.cpp)$")
        list(REMOVE_DUPLICATES tested_files)
    endif()


    # source files

    get_target_property(raw_source_files ${target_name} SOURCES)
    set(source_files "")

    if("${raw_source_files}" STREQUAL "raw_source_files-NOTFOUND" OR NOT raw_source_files)
        # we probably got the wrong target name or property name
        message(FATAL_ERROR "Couldn't find source files for UT check")
    else()
        # remove duplicates and non .c/.cpp files (we don't care about header files)
        list(FILTER raw_source_files INCLUDE REGEX "(\\.c|\\.cpp)$")
        list(REMOVE_DUPLICATES raw_source_files)
        # difficult to properly escape paths for regex, so just use a loop
        foreach(rsf IN LISTS raw_source_files)
            string(FIND "${rsf}" "${PROJECT_SOURCE_DIR}/source/" index)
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
