include(CMakeParseArguments)

# Helper cmd to enable capabilities for certain tests
set(SETCAP_CMD_PATH ${PROJECT_SOURCE_DIR}/cmake/setcap.cmake)

# Add a test with multiple executables
macro(pipc_add_test)
    set(_OPTIONS_ARGS ENABLE_CAP_SETUID START_PIPC_DAEMON)
    set(_ONE_VALUE_ARGS SUFFIX)
    set(_MULTI_VALUE_ARGS EXECUTABLES)
    cmake_parse_arguments(_ARGS "${_OPTIONS_ARGS}" "${_ONE_VALUE_ARGS}" "${_MULTI_VALUE_ARGS}" ${ARGN})

    # Set the test name to "<folder>_<suffix>"
    get_filename_component(tmp ${CMAKE_CURRENT_SOURCE_DIR} NAME)
    set(CURRENT_TEST_NAME ${tmp}_${_ARGS_SUFFIX})

    # Add a custom target, which will build all executables
    add_custom_target(${CURRENT_TEST_NAME})

    # Create the list of executables
    set(EXECUTABLES ${_ARGS_EXECUTABLES})
    list(TRANSFORM EXECUTABLES PREPEND ${CURRENT_TEST_NAME}_)

    foreach(executable ${EXECUTABLES})
        add_executable(${executable})
        add_dependencies(${CURRENT_TEST_NAME} ${executable})

        if(PIPC_BUILD_NATIVE_LINUX)
            if(_ARGS_ENABLE_CAP_SETUID)
                add_custom_command(
                    TARGET ${executable} POST_BUILD
                    COMMAND cmake -P ${SETCAP_CMD_PATH} ${executable}
                    COMMENT "Enabling CAP_SETUID for ${executable}"
                )
            endif()
        endif()
    endforeach()

    if(_ARGS_START_PIPC_DAEMON)
        add_dependencies(${CURRENT_TEST_NAME} pipc_daemon)
    endif()
    if (${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
        set(EXECUTABLES_CMD ${EXECUTABLES})
        list(TRANSFORM EXECUTABLES_CMD PREPEND "./")

        if(_ARGS_START_PIPC_DAEMON)
            # Cleanup action for previously failed tests
            list(PREPEND EXECUTABLES_CMD "rm dev/shm/*")
            list(PREPEND EXECUTABLES_CMD "${CMAKE_BINARY_DIR}/src/daemon/pipcd")
            list(APPEND EXECUTABLES_CMD "sleep 3 && kill -s SIGINT `pidof pipcd`")
        endif()

        string(JOIN " & " EXECUTABLES_CMD ${EXECUTABLES_CMD})
        add_test(
            NAME ${CURRENT_TEST_NAME}
            COMMAND bash -c ${EXECUTABLES_CMD})
    endif()
    # Install of test executables required because only _bin is available in the pipeline
    if(NOT PIPC_BUILD_NATIVE_LINUX)
        install(
            TARGETS ${EXECUTABLES}
            DESTINATION tests/VRTE_${_ARGS_SUFFIX}/${CURRENT_TEST_NAME}
        )
    endif()
endmacro()

# Add a UT
macro(pipc_add_ut)
    set(_OPTIONS_ARGS ENABLE_CAP_SETUID)
    set(_ONE_VALUE_ARGS)
    set(_MULTI_VALUE_ARGS SOURCES LINK_LIBS)
    cmake_parse_arguments(_ARGS "${_OPTIONS_ARGS}" "${_ONE_VALUE_ARGS}" "${_MULTI_VALUE_ARGS}" ${ARGN})

    # Set the test and executable name to "<folder>_UT" and create an object lib for
    # localizing object symbols (required to make mockins work without linker issues)
    get_filename_component(tmp ${CMAKE_CURRENT_SOURCE_DIR} NAME)
    set(CURRENT_TEST_NAME ${tmp}_UT)
    set(CURRENT_TEST_NAME_LIB ${CURRENT_TEST_NAME}_lib)
    add_library(
        ${CURRENT_TEST_NAME_LIB} OBJECT EXCLUDE_FROM_ALL
        ${_ARGS_SOURCES}
    )
    target_link_libraries(${CURRENT_TEST_NAME_LIB} PRIVATE ${_ARGS_LINK_LIBS} )

    add_executable(${CURRENT_TEST_NAME})
    target_link_libraries(${CURRENT_TEST_NAME} PRIVATE ${CURRENT_TEST_NAME_LIB})
    add_custom_command(TARGET ${CURRENT_TEST_NAME} PRE_LINK
        COMMAND ${CMAKE_COMMAND} -DNM=${CMAKE_NM} -DOBJCOPY=${CMAKE_OBJCOPY} -DOBJECTS="$<TARGET_OBJECTS:${CURRENT_TEST_NAME_LIB}>" -P ${PROJECT_SOURCE_DIR}/cmake/LocalizeObjectSymbols.cmake
        COMMENT "Localizing object symbols for ${CURRENT_TEST_NAME}"
    )

    # Capability SETUID required for tests which alter their own UID
    if(PIPC_BUILD_NATIVE_LINUX)
        if(_ARGS_ENABLE_CAP_SETUID)
            add_custom_command(
                TARGET ${CURRENT_TEST_NAME} POST_BUILD
                COMMAND cmake -P ${SETCAP_CMD_PATH} ${CURRENT_TEST_NAME}
                COMMENT "Enabling CAP_SETUID for ${CURRENT_TEST_NAME}"
            )
        endif()
    endif()
    if (${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
        add_test(
            NAME ${CURRENT_TEST_NAME}
            COMMAND bash -c ./${CURRENT_TEST_NAME})
    endif()
    # Install only required to let the pipeline's test_runner find the UT
    if(NOT PIPC_BUILD_NATIVE_LINUX)
        install(
            TARGETS ${CURRENT_TEST_NAME}
            DESTINATION tests/VRTE_UT/${CURRENT_TEST_NAME}
            COMPONENT ${CURRENT_TEST_NAME}
            PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        )
    endif()

    if(PIPC_ENABLE_COVERAGE_CTC)
        # Workaround: Tons of "... style of line directive is a GCC extension" when instrumenting with Wpedantic
        target_compile_options(${CURRENT_TEST_NAME_LIB} PUBLIC "-Wno-pedantic")
        coverage_instrument_targets(
            TARGETS ${CURRENT_TEST_NAME_LIB}
        )
    endif()
endmacro()

# Add a test with a single executable
# TODO: Refactor to pipc_add_ct?
macro(pipc_add_test_single)
    set(_OPTIONS_ARGS ENABLE_CAP_SETUID)
    set(_ONE_VALUE_ARGS SUFFIX)
    set(_MULTI_VALUE_ARGS SOURCES)
    cmake_parse_arguments(_ARGS "${_OPTIONS_ARGS}" "${_ONE_VALUE_ARGS}" "${_MULTI_VALUE_ARGS}" ${ARGN})

    # Set the test and executable name to "<folder>_<suffix>"
    get_filename_component(tmp ${CMAKE_CURRENT_SOURCE_DIR} NAME)
    set(CURRENT_TEST_NAME ${tmp}_${_ARGS_SUFFIX})
    add_executable(${CURRENT_TEST_NAME} ${_ARGS_SOURCES})

    if(PIPC_BUILD_NATIVE_LINUX)
        if(_ARGS_ENABLE_CAP_SETUID)
            add_custom_command(
                TARGET ${CURRENT_TEST_NAME} POST_BUILD
                COMMAND cmake -P ${SETCAP_CMD_PATH} ${CURRENT_TEST_NAME}
                COMMENT "Enabling CAP_SETUID for ${CURRENT_TEST_NAME}"
            )
        endif()
    endif()
    if (${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
        add_test(
            NAME ${CURRENT_TEST_NAME}
            COMMAND bash -c ./${CURRENT_TEST_NAME})
    endif()
    # Install only required to let the pipeline's test_runner find the UT
    if(NOT PIPC_BUILD_NATIVE_LINUX)
        install(
            TARGETS ${CURRENT_TEST_NAME}
            DESTINATION tests/VRTE_${_ARGS_SUFFIX}/${CURRENT_TEST_NAME}
            COMPONENT ${CURRENT_TEST_NAME}
            PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        )
    endif()

    if(_ARGS_SUFFIX STREQUAL "UT" AND PIPC_ENABLE_COVERAGE_CTC)
        # Workaround: Tons of "... style of line directive is a GCC extension" when instrumenting with Wpedantic
        target_compile_options(${CURRENT_TEST_NAME} PUBLIC "-Wno-pedantic")
        coverage_instrument_targets(
            TARGETS ${CURRENT_TEST_NAME}
        )
    endif()
endmacro()
