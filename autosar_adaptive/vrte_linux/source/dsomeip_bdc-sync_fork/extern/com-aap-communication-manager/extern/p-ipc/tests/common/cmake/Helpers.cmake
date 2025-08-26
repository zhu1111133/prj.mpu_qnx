include(CMakeParseArguments)
include(${CMAKE_CURRENT_LIST_DIR}/Pete.cmake)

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

        if(NOT PIPC_ENABLE_VRTE_PIPELINE_BUILD)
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

    # Specify a PETE test json for QNX
    if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
        set(arg_pipc_daemon "")

        if(_ARGS_START_PIPC_DAEMON)
            set(arg_pipc_daemon "START_PIPC_DAEMON")
        endif()

        pipc_add_pete_test_json(
            NAME
                ${CURRENT_TEST_NAME}
            APPS
                ${EXECUTABLES}
            APPS_ATTRIBUTES
                gtest
            FILES
                ${CMAKE_BINARY_DIR}/src/libpipc.so /opt/lib
            ${arg_pipc_daemon}
        )
        add_test(${CURRENT_TEST_NAME} ${PETE_RUN_CMD})
    else()
        # Workaround for linux until pete is extended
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
    if(PIPC_ENABLE_VRTE_PIPELINE_BUILD)
        install(
            TARGETS ${EXECUTABLES}
            DESTINATION VRTE_${_ARGS_SUFFIX}/${CURRENT_TEST_NAME}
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
    target_link_libraries(${CURRENT_TEST_NAME_LIB} ${_ARGS_LINK_LIBS})

    add_executable(${CURRENT_TEST_NAME})
    target_link_libraries(${CURRENT_TEST_NAME} ${CURRENT_TEST_NAME_LIB})
    add_custom_command(TARGET ${CURRENT_TEST_NAME} PRE_LINK
        COMMAND ${CMAKE_COMMAND} -DNM=${CMAKE_NM} -DOBJCOPY=${CMAKE_OBJCOPY} -DOBJECTS="$<TARGET_OBJECTS:${CURRENT_TEST_NAME_LIB}>" -P ${PROJECT_SOURCE_DIR}/cmake/LocalizeObjectSymbols.cmake
        COMMENT "Localizing object symbols for ${CURRENT_TEST_NAME}"
    )

    # Capability SETUID required for tests which alter their own UID
    if(NOT PIPC_ENABLE_VRTE_PIPELINE_BUILD)
        if(_ARGS_ENABLE_CAP_SETUID)
            add_custom_command(
                TARGET ${CURRENT_TEST_NAME} POST_BUILD
                COMMAND cmake -P ${SETCAP_CMD_PATH} ${CURRENT_TEST_NAME}
                COMMENT "Enabling CAP_SETUID for ${CURRENT_TEST_NAME}"
            )
        endif()
    endif()

    # For QNX create a pete test config
    if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
        set(libctc "")

        if(PIPC_ENABLE_COVERAGE_CTC AND TARGET ctchota)
            set(libctc "${CMAKE_BINARY_DIR}/tests/libctchota.so" "/opt/lib")
        endif()

        pipc_add_pete_test_json(
            NAME
                ${CURRENT_TEST_NAME}
            APPS
                ${CURRENT_TEST_NAME}
            APPS_ATTRIBUTES
                gtest
            FILES
                ${CMAKE_BINARY_DIR}/src/libpipc.so /opt/lib
                ${libctc}
        )
        add_test(${CURRENT_TEST_NAME} ${PETE_RUN_CMD})

    # Workaround for linux until PETE is extended
    else()
        add_test(
            NAME ${CURRENT_TEST_NAME}
            COMMAND bash -c ./${CURRENT_TEST_NAME})
    endif()

    # Install only required to let the pipeline's test_runner find the UT
    if(PIPC_ENABLE_VRTE_PIPELINE_BUILD)
        install(
            TARGETS ${CURRENT_TEST_NAME}
            DESTINATION VRTE_UT/${CURRENT_TEST_NAME}
            COMPONENT ${CURRENT_TEST_NAME}
            PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        )
    endif()

    # Only instrument with CTC if the lib is available
    # For local builds we had exited with an error before,
    # for pipeline builds this excludes instrumentation if ctchota is not available properly
    # TODO: COM-like coverage instrumentation, try to instrument our libraries later
    if(PIPC_ENABLE_COVERAGE_CTC AND TARGET ctchota)
        # Workaround: Tons of "... style of line directive is a GCC extension" when instrumenting with Wpedantic
        target_compile_options(${CURRENT_TEST_NAME_LIB} PUBLIC "-Wno-pedantic")

        include(vrteb_instrument_ctc)
        vrteb_instrument_ctc(
            TARGETS ${CURRENT_TEST_NAME_LIB}
            SYM "_allInOne"

            # VERBOSE deactivated because it floats our logs in the pipeline
            # VERBOSE True
        )
        target_link_libraries(${CURRENT_TEST_NAME} ctchota)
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

    if(NOT PIPC_ENABLE_VRTE_PIPELINE_BUILD)
        if(_ARGS_ENABLE_CAP_SETUID)
            add_custom_command(
                TARGET ${CURRENT_TEST_NAME} POST_BUILD
                COMMAND cmake -P ${SETCAP_CMD_PATH} ${CURRENT_TEST_NAME}
                COMMENT "Enabling CAP_SETUID for ${CURRENT_TEST_NAME}"
            )
        endif()
    endif()

    # For QNX we support PETE integration
    if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
        set(libctc "")

        if(PIPC_ENABLE_COVERAGE_CTC AND TARGET ctchota)
            set(libctc "${CMAKE_BINARY_DIR}/tests/libctchota.so" "/opt/lib")
        endif()

        pipc_add_pete_test_json(
            NAME
                ${CURRENT_TEST_NAME}
            APPS
                ${CURRENT_TEST_NAME}
            APPS_ATTRIBUTES
                gtest
            FILES
                ${CMAKE_BINARY_DIR}/src/libpipc.so /opt/lib
                ${libctc}
        )
        add_test(${CURRENT_TEST_NAME} ${PETE_RUN_CMD})

    # Workaround for linux until PETE is extended
    else()
        add_test(
            NAME ${CURRENT_TEST_NAME}
            COMMAND bash -c ./${CURRENT_TEST_NAME})
    endif()

    # Install only required to let the pipeline's test_runner find the UT
    if(PIPC_ENABLE_VRTE_PIPELINE_BUILD)
        install(
            TARGETS ${CURRENT_TEST_NAME}
            DESTINATION VRTE_${_ARGS_SUFFIX}/${CURRENT_TEST_NAME}
            COMPONENT ${CURRENT_TEST_NAME}
            PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        )
    endif()

    # Only instrument UTs with CTC if the lib is available
    # For local builds we had exited with an error before,
    # for pipeline builds this excludes instrumentation if ctchota is not available properly
    # TODO: COM-like coverage instrumentation, try to instrument our libraries later
    if(_ARGS_SUFFIX STREQUAL "UT" AND PIPC_ENABLE_COVERAGE_CTC AND TARGET ctchota)
        # Workaround: Tons of "... style of line directive is a GCC extension" when instrumenting with Wpedantic
        target_compile_options(${CURRENT_TEST_NAME} PUBLIC "-Wno-pedantic")

        include(vrteb_instrument_ctc)
        vrteb_instrument_ctc(
            TARGETS ${CURRENT_TEST_NAME}
            SYM "_allInOne"

            # VERBOSE deactivated because it floats our logs in the pipeline
            # VERBOSE True
        )
        target_link_libraries(${CURRENT_TEST_NAME} ctchota)
    endif()
endmacro()
