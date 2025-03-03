#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2020-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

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
        ${CMAKE_SOURCE_DIR}/tests/common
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

set(LCOV_COMMON --no-external)
add_custom_target(coverage
        COMMAND lcov ${LCOV_COMMON} -c -i -d ${CMAKE_BINARY_DIR} -b ${CMAKE_SOURCE_DIR} -o cov_before.info
        COMMAND ctest
        COMMAND lcov ${LCOV_COMMON} -c -d ${CMAKE_BINARY_DIR} -b ${CMAKE_SOURCE_DIR} -o cov_after.info
        COMMAND lcov ${LCOV_COMMON} -a cov_before.info -a cov_after.info -o cov.info
        COMMAND genhtml -o ${CMAKE_BINARY_DIR}/html cov.info
    )

# Adds CTC++ tool-specific annotations in the coverage report
if(UT_COVERAGE_ANNOTATION)
    add_compile_definitions(__CODE_COVERAGE_ANNOTATION__)
endif()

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
        )

    if (ADDRESS_SANITIZER)
        if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
            message(WARNING "The address sanitizer is not available under QNX")
        else()
            target_compile_options(${LOG_UT_NAME} PUBLIC -fsanitize=address -g -DSHA1DC_FORCE_ALIGNED_ACCESS) # -DSHA1DC_FORCE_ALIGNED_ACCESS is for libgit2 optimizations issue when address sanitizer is enable
            target_link_options(${LOG_UT_NAME} PRIVATE -fsanitize=address -DSHA1DC_FORCE_ALIGNED_ACCESS)
        endif()
    endif()

    if(THREAD_SANITIZER)
        if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
            message(WARNING "The thread sanitizer is not available under QNX")
        else()
            target_compile_options(${LOG_UT_NAME} PUBLIC -fsanitize=thread -g)
            target_link_options(${LOG_UT_NAME} PRIVATE -fsanitize=thread)
        endif()
    endif()

    if(LEAK_SANITIZER)
        if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
            message(WARNING "The leak sanitizer is not available under QNX")
        else()
            target_compile_options(${LOG_UT_NAME} PUBLIC -fsanitize=leak)
            target_link_options(${LOG_UT_NAME} PRIVATE -fsanitize=leak)
        endif()
    endif()

    if(UNDEFINED_SANITIZER)
        if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
            message(WARNING "The undefined sanitizer is not available under QNX")
        else()
            target_compile_options(${LOG_UT_NAME} PUBLIC -fsanitize=undefined)
            target_link_options(${LOG_UT_NAME} PRIVATE -fsanitize=undefined)
        endif()
    endif()

    # Include standard repository directories 'src' and 'include'
    # and additional directories specified by INCLUDES
    if (${LOG_UT_INCLUDE_GENERATED_HEADER})
        add_dependencies(${LOG_UT_NAME} log-cfg-model)
        target_include_directories(${LOG_UT_NAME}
            PRIVATE
                ${LOG_UT_INCLUDES}
                ${CMAKE_BINARY_DIR}/model   # NOTE: this will solve the issue of no such file or directory  #include "log_flatcfg_generated.h"
                ${CMAKE_SOURCE_DIR}/tests/
            )
    else()
        target_include_directories(${LOG_UT_NAME}
            PRIVATE
                ${LOG_UT_INCLUDES}
                ${CMAKE_SOURCE_DIR}/tests/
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

    # Link log::Tesing automatically
    target_link_libraries(${LOG_UT_NAME}
        PRIVATE
            log::Testing
            ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
        )

    if(STRIP_TEST)
        add_custom_command(TARGET ${LOG_UT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${LOG_UT_NAME}> ${CMAKE_CURRENT_BINARY_DIR}/${LOG_UT_NAME}.debug
            COMMAND ${CMAKE_OBJCOPY} --strip-debug $<TARGET_FILE:${LOG_UT_NAME}>
        )
    endif()

    # Add ctest support for Native Linux builds with the do_complete_linux_build.sh
    add_test(NAME ${LOG_UT_NAME} COMMAND ${LOG_UT_NAME})

    if(${LOG_UT_NAME} STREQUAL "receiver_thread_UT")
        set_tests_properties(${LOG_UT_NAME} PROPERTIES TIMEOUT 2)
    endif()

    if(DO_COVERAGE)
        coverage_instrument_targets(
            VERBOSE
            TARGETS ${LOG_UT_NAME}
        )
    endif()

    install(TARGETS ${LOG_UT_NAME}
			RUNTIME DESTINATION share/test/VRTE_UT/${PROJECT_NAME}
			COMPONENT UT
        )

    # Add the test as dependency to the build target
    add_dependencies(build_UT ${LOG_UT_NAME})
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
        GENERATE_CPP TRUE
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
            GENERATE_CPP TRUE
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
