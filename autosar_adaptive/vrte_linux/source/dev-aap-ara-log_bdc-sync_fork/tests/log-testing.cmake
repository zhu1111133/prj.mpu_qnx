# ******************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# ******************************************************************************************************************

# Locate GTest and GMOCK
find_package(GTest REQUIRED)
find_library(GMOCK gmock)
if(GMOCK)
    message(STATUS "GMOCK was found")
else()
    message(FATAL_ERROR, "GMOCK was not found!")
endif()

# Locate Threads
find_package(Threads REQUIRED)

macro(vrte_display_generating target_name cmake_current_source_dir)
    message( STATUS "Generating ${target_name}: ${cmake_current_source_dir}" )
endmacro()

# setup interface library
add_library(log_test_if INTERFACE)

target_compile_definitions(log_test_if
    INTERFACE
        GTEST_OS_SOLARIS=0
        GTEST_HAS_GLOBAL_WSTRING=0
        GTEST_OS_LINUX=0
        GTEST_OS_WINDOWS=0
        GTEST_OS_WINDOWS_MOBILE=0
        GTEST_OS_WINDOWS_PHONE=0
        GTEST_OS_WINDOWS_RT=0
        GTEST_OS_WINDOWS_DESKTOP=0
        GTEST_OS_WINDOWS_MINGW=0
        GTEST_OS_SYMBIAN=0
        GTEST_OS_MAC=0
        GTEST_OS_HPUX=0
        GTEST_OS_AIX=0
        GTEST_OS_OPENBSD=0
        GTEST_OS_FUCHSIA=0
        GTEST_OS_LINUX_ANDROID=0
        GTEST_OS_CYGWIN=0
        GTEST_OS_SOLARIS=0
        GTEST_USES_PCRE=0
        GTEST_HAS_STD_WSTRING=0
        GTEST_HAS_ABSL=0
        GTEST_ENV_HAS_TR1_TUPLE_=0
        GTEST_HAS_DOWNCAST_=0
        GTEST_HAS_MUTEX_AND_THREAD_LOCAL_=0
        GTEST_HAS_NOTIFICATION_=0
        GTEST_DONT_DEFINE_FAIL=0
        GTEST_DONT_DEFINE_SUCCEED=0
        GTEST_DONT_DEFINE_ASSERT_EQ=0
        GTEST_DONT_DEFINE_ASSERT_NE=0
        GTEST_DONT_DEFINE_ASSERT_LE=0
        GTEST_DONT_DEFINE_ASSERT_LT=0
        GTEST_DONT_DEFINE_ASSERT_GE=0
        GTEST_DONT_DEFINE_ASSERT_GT=0
        GTEST_DONT_DEFINE_TEST=0
    )

set(BUILD_FLAGS "${CMAKE_CXX_FLAGS} -g -O0 -Wno-error -Wno-effc++ -fprofile-arcs -ftest-coverage")
set_target_properties(log_test_if PROPERTIES COMPILE_OPTIONS ${BUILD_FLAGS})

target_compile_options(log_test_if INTERFACE ${COMPILER_FLAGS})

get_filename_component(GMOCK_LIBRARY_DIR "${GTEST_LIBRARIES}" DIRECTORY)

target_include_directories(log_test_if SYSTEM
    INTERFACE
        ${core-types_INCLUDE_DIRS}
        ${CMAKE_SOURCE_DIR}/include/
        ${CMAKE_SOURCE_DIR}/include/${ARA_VERSION}
        ${CMAKE_SOURCE_DIR}/src/bosch/vrte/log
        ${CMAKE_SOURCE_DIR}/src/bosch/vrte/log/${ARA_VERSION}
        ${PROJECT_SOURCE_DIR}/tests/common/mocklib/include
        ${PROJECT_SOURCE_DIR}/tests/common/external_mock
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT
    )

target_link_libraries(log_test_if
    INTERFACE
		GTest::gtest_main
		GTest::gmock_main
        ${flatcfg-lib_LIBRARIES}
        ${CMAKE_THREAD_LIBS_INIT}
    )

# export log::Testing
add_library(log::Testing ALIAS log_test_if)

# interface library which holds the ctc targets as properties
add_library(ut-coverage INTERFACE)

set(LCOV_COMMON --no-external)
add_custom_target(coverage
        COMMAND lcov ${LCOV_COMMON} -c -i -d ${CMAKE_BINARY_DIR} -b ${CMAKE_SOURCE_DIR} -o cov_before.info
        COMMAND ctest
        COMMAND lcov ${LCOV_COMMON} -c -d ${CMAKE_BINARY_DIR} -b ${CMAKE_SOURCE_DIR} -o cov_after.info
        COMMAND lcov ${LCOV_COMMON} -a cov_before.info -a cov_after.info -o cov.info
        COMMAND genhtml -o ${CMAKE_BINARY_DIR}/html cov.info
    )

# Unit test function helper
function(log_ut)
    cmake_parse_arguments(LOG_UT
        "ADD_LOGMANAGER_CONFIG_MOCK;INCLUDE_GENERATED_HEADER" # Options
        "NAME"
        "SRC;INCLUDES;TEST_FILES"
        ${ARGN}
        )

    vrte_display_generating(${LOG_UT_NAME} ${CMAKE_CURRENT_SOURCE_DIR})

    # Add definition to use LogConfigMock
    if (${LOG_UT_ADD_LOGMANAGER_CONFIG_MOCK})
        message(STATUS "LogConfigMock is used")
        add_definitions(-DCONFIG_LOGMANAGER_MOCK)
    endif()

    # Add an executable with NAME using cpp files specified in SRC
    add_executable(${LOG_UT_NAME}
		    ${LOG_UT_SRC}
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/internal_log.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_level_conversion.cpp
        )

    # Include standard repository directories 'src' and 'include'
    # and additional directories specified by INCLUDES
    if (${LOG_UT_INCLUDE_GENERATED_HEADER})
        add_dependencies(${LOG_UT_NAME} log-cfg-model)
        target_include_directories(${LOG_UT_NAME}
            PRIVATE
                ${LOG_UT_INCLUDES}
                ${CMAKE_BINARY_DIR}/model   # NOTE: this will solve the issue of no such file or directory  #include "log_flatcfg_generated.h"
            )
    else()
        target_include_directories(${LOG_UT_NAME}
            PRIVATE
                ${LOG_UT_INCLUDES}
            )
    endif()

    # UT specific config settings
    if(${LOG_UT_NAME} STREQUAL "logmocks_UT")
        set_target_properties(${LOG_UT_NAME} PROPERTIES LINK_DEPENDS_NO_SHARED true)
    elseif(${LOG_UT_NAME} STREQUAL "logmanager_UT")
        if (DLT_IPC_FIFO)
            target_compile_definitions(${NAME} PUBLIC DLT_IPC_FIFO)
        else()
            target_compile_definitions(${NAME} PUBLIC DLT_IPC_UNIX)
        endif()
    endif()

    if(${LOG_UT_NAME} STREQUAL "log_config_flatcfg_UT")
        target_compile_definitions(${TEST_NAME}
            PRIVATE
                CFG_GOOD=/tmp/etc/${TEST_NAME}/cfg_good/dltd
                CFG_DEFAULT=/tmp/etc/${TEST_NAME}/cfg_default/dltd
                CFG_WRONG_VERSION=/tmp/etc/${TEST_NAME}/cfg_wrong_version/dltd
                CFG_EMPTY_USERCONFIG=/tmp/etc/${TEST_NAME}/cfg_empty_userconfig/dltd
                CFG_NO_DLTCONTEXT=/tmp/etc/${TEST_NAME}/cfg_no_dltcontext/dltd
                CFG_NO_DLTSINK=/tmp/etc/${TEST_NAME}/cfg_no_dltsink/dltd
                CFG_DUP_MODE=/tmp/etc/${TEST_NAME}/cfg_dup_mode/dltd
        )
    endif()

    # Link log::Tesing automatically
    target_link_libraries(${LOG_UT_NAME}
        PRIVATE
            log::Testing
            ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        )

    # add tested files to sources to be checked later
    target_sources(ut-coverage INTERFACE ${LOG_UT_TEST_FILES})

    # set CTC_TARGETS list and propagate
    set_property(TARGET ut-coverage
            APPEND
            PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${LOG_UT_NAME}"
        )

    if(STRIP_TEST)
        add_custom_command(TARGET ${LOG_UT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${LOG_UT_NAME}> ${CMAKE_CURRENT_BINARY_DIR}/${LOG_UT_NAME}.debug
            COMMAND ${CMAKE_OBJCOPY} --strip-debug $<TARGET_FILE:${LOG_UT_NAME}>
        )
    endif()

    if(REMOTE_TESTS)
        add_test(NAME ${LOG_UT_NAME} COMMAND ${REMOTE_RUN} ${REMOTE_HOST} ${REMOTE_PORT} ${REMOTE_PW} ${LOG_UT_NAME})
    else()
        add_test(NAME ${LOG_UT_NAME} COMMAND ${LOG_UT_NAME})
        if(${LOG_UT_NAME} STREQUAL "receiver_thread_UT")
            set_tests_properties(${LOG_UT_NAME} PROPERTIES TIMEOUT 2)
        endif()
    endif()

    install(TARGETS ${LOG_UT_NAME}
			RUNTIME DESTINATION share/test/VRTE_UT/${PROJECT_NAME}
			COMPONENT UT
        )

    # Add the test as dependency to the build target
    add_dependencies(build_UT ${LOG_UT_NAME})
endfunction()


# Check if UTs for the specified sources are available
# Parameters:
# - USED_SOURCES: All sources that need to have a test
# - ABORT (flag): If set, the build is aborted if not all sources have tests
# LOG_UT_CHECK_USED_SOURCES is a list containing all used sources
# LOG_UT_CHECK_ABORT is used to decide if we shall continue the build or not
#                    - if found that not all used sources are tested
function(log_ut_check_tested_sources)
    cmake_parse_arguments(LOG_UT_CHECK
        "ABORT" # Options
        ""      # One-Value Args
        "USED_SOURCES" # Multi-Value Args
        ${ARGN}
    )

    if (NOT LOG_UT_CHECK_USED_SOURCES)
        message(FATAL_ERROR "log_ut_check_tested_sources: No files given to check")
    endif()

    # Extract the tested sources from the UTs
    get_target_property(LOG_UT_CHECK_SUTS ut-coverage INTERFACE_SOURCES)
    get_target_property(LOG_UT_CHECK_UT_TARGETS ut-coverage INTERFACE_INCLUDE_DIRECTORIES)

    # Remove the generator expressions
    list(TRANSFORM LOG_UT_CHECK_USED_SOURCES GENEX_STRIP)
    list(TRANSFORM LOG_UT_CHECK_SUTS GENEX_STRIP)

    # Sort
    list(SORT LOG_UT_CHECK_USED_SOURCES)
    list(SORT LOG_UT_CHECK_SUTS)

    # Remove duplicates
    list(REMOVE_DUPLICATES LOG_UT_CHECK_USED_SOURCES)
    list(REMOVE_DUPLICATES LOG_UT_CHECK_SUTS)

    # strip base dir path to only retain filenames
    foreach(UT IN LISTS LOG_UT_CHECK_USED_SOURCES)
        get_filename_component(FILE_NAME ${UT} NAME)
        list(APPEND LOG_UT_SRCS_STRIPPED FILE_NAME)
    endforeach()
    foreach(UT IN LISTS LOG_UT_CHECK_SUTS)
        get_filename_component(FILE_NAME ${UT} NAME)
        list(APPEND LOG_UT_STRIPPED FILE_NAME)
    endforeach()

    # Copy the used sources to a new list, to filter that one afterwards
    list(APPEND LOG_UT_CHECK_UNTESTED ${LOG_UT_SRCS_STRIPPED})

    # Filter out the tested files
    list(REMOVE_ITEM LOG_UT_CHECK_UNTESTED ${LOG_UT_STRIPPED})

    list(LENGTH LOG_UT_CHECK_UT_TARGETS   NUM_TESTS)
    list(LENGTH LOG_UT_CHECK_USED_SOURCES NUM_USED)
    list(LENGTH LOG_UT_CHECK_SUTS         NUM_TESTED)
    list(LENGTH LOG_UT_CHECK_UNTESTED     NUM_UNTESTED)

    message(STATUS "=======================================")
    message(STATUS "Checking if all sources have unit tests")
    message(STATUS "=======================================")
    message(STATUS "UTs found:          ${NUM_TESTS}")
    message(STATUS "Used cpp-files:     ${NUM_USED}")
    message(STATUS "Tested cpp-files:   ${NUM_TESTED}")
    message(STATUS "Files without test: ${NUM_UNTESTED}")
    message(STATUS "=======================================")

    if (${NUM_UNTESTED} GREATER 0)
        message(STATUS "List of untested cpp-files:")

        foreach(UT IN LISTS LOG_UT_CHECK_UNTESTED)
            if (NOT(UT STREQUAL ""))
                message(STATUS " - ${UT}")
            endif()
        endforeach()

        if (${LOG_UT_CHECK_ABORT})
            message(FATAL_ERROR "Not all sources have unit tests - build is aborted!")
        endif()
    endif()
endfunction()


# flatcfg header and bin files generator helper
function(cfgs_generator)
    set(options OPTIONAL MACHINE_NAME)
    cmake_parse_arguments(CFG
        ${options}
        "NAME;ARXML_PATH;SWCL_NAME"
        ""
        ${ARGN}
    )

    message(STATUS ">>>> NAME:                 ${CFG_NAME}")
    message(STATUS ">>>> ARXML_PATH:           ${CFG_ARXML_PATH}")
    message(STATUS ">>>> SWCL_NAME:            ${CFG_SWCL_NAME}")
    message(STATUS ">>>> MACHINE_NAME:         ${CFG_MACHINE_NAME}")

    # load vrte_fs cmake library for ecucfg gen
    include(vrteb_fs_cli)

    file(GLOB ARXML_FILES ${CFG_ARXML_PATH}/*.arxml)
    set(VRTEB_DIR "${CMAKE_CURRENT_BINARY_DIR}/gen_vrte_fs/${CFG_NAME}")

    # variables for swcl config
    set(FC_NAME "log")
    set(FBS_BIN "${VRTEB_DIR}/swcl/${FC_NAME}_flatcfg.fbs")
    set(DSL_SWCL "${LOG_CFG_ADAPTOR_DSL_DIR}/LOG_SWCL.ecucfgdsl")

    string(TOLOWER ${CFG_NAME} NAME_LOWER)
    string(TOLOWER ${CFG_SWCL_NAME} SWCL_DIR)
    set(DLT_JSON "${VRTEB_DIR}/swcl/${SWCL_DIR}/${FC_NAME}_dltd__${CFG_SWCL_NAME}_flatcfg.json")
    set(PROCESS_JSON "${VRTEB_DIR}/swcl/${SWCL_DIR}/log_${NAME_LOWER}__${CFG_SWCL_NAME}_flatcfg.json")

    vrteb_generate_ecucfg(
        OUTDIR
            ${VRTEB_DIR}/swcl/
        ECUCFG_LIB
            ${CFG_NAME}_swcl_config
        ARXML
            ${ARXML_FILES}
        DSL
            ${DSL_SWCL}
        ECUCFG_COMMAND
            "flatbuffers"
        HEADER_SCHEMA
            ${FBS_BIN}
        BINARY_SCHEMA
            ${FBS_BIN}
        BINARY_JSON_DATA
            ${DLT_JSON}
            ${PROCESS_JSON}
    )

    # Libraries needed for the target
    target_include_directories(${CFG_NAME} PUBLIC ${flatcfg-lib_INCLUDE_DIRS})
    target_link_libraries(${CFG_NAME}
                    PUBLIC ${flatcfg-lib_LIBRARIES}
                    PRIVATE ${CFG_NAME}_swcl_config
    )

    add_dependencies(${CFG_NAME} ${CFG_NAME}_swcl_config)

    set(PROCESS_CFG_FILE "${VRTEB_DIR}/swcl/flatc/log_${NAME_LOWER}__${CFG_SWCL_NAME}_flatcfg.bin")
    install(FILES ${PROCESS_CFG_FILE}
        DESTINATION tests/etc/${CFG_NAME}/process
    )

    list(LENGTH CFG_MACHINE_NAME MACHINE_LENGTH)
    if (${MACHINE_LENGTH} GREATER 0)
        string(TOLOWER ${CFG_MACHINE_NAME} MACHINE_DIR)
        set(FC_MACHINE_NAME "dltd")
        set(MACHINE_FBS_BIN "${VRTEB_DIR}/machine/${FC_MACHINE_NAME}_flatcfg.fbs")
        set(DSL_MACHINE "${LOG_CFG_ADAPTOR_DSL_DIR}/LOG_MACHINE.ecucfgdsl")
        set(MACHINE_JSON_BIN "${VRTEB_DIR}/machine/${MACHINE_DIR}/${FC_MACHINE_NAME}__${CFG_MACHINE_NAME}_flatcfg.json")

        vrteb_generate_ecucfg(
            OUTDIR
                ${VRTEB_DIR}/machine
            ECUCFG_LIB
                ${CFG_NAME}_machine_config
            ARXML
                ${ARXML_FILES}
            DSL
                ${DSL_MACHINE}
            ECUCFG_COMMAND
                "flatbuffers"
            HEADER_SCHEMA
                ${MACHINE_FBS_BIN}
            BINARY_SCHEMA
                ${MACHINE_FBS_BIN}
            BINARY_JSON_DATA
                ${MACHINE_JSON_BIN}
        )

        target_link_libraries(${CFG_NAME}
                    PRIVATE ${CFG_NAME}_machine_config
        )

        add_dependencies(${CFG_NAME} ${CFG_NAME}_machine_config)

        set(DLT_MACHINE_CFG_FILE "${VRTEB_DIR}/machine/flatc/${FC_MACHINE_NAME}__${CFG_MACHINE_NAME}_flatcfg.bin")
        set(DLT_CFG_FILE "${VRTEB_DIR}/swcl/flatc/${FC_NAME}_dltd__${CFG_SWCL_NAME}_flatcfg.bin")

        install(
            FILES
                ${DLT_MACHINE_CFG_FILE}
                ${DLT_CFG_FILE}
            DESTINATION tests/etc/${CFG_NAME}/dltd
        )
    endif()
endfunction()
