#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © [2022-2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

file(RELATIVE_PATH UT_NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/${ARA_VERSION} ${CMAKE_CURRENT_SOURCE_DIR})

find_package(flatcfg-lib REQUIRED)

list(APPEND TEST ${UT_NAME} LogCfgAdaptor_Ext_UT LogCfgAdaptorParameterized_UT)

foreach(TEST_NAME ${TEST})
    add_executable(${TEST_NAME}
        ${TEST_NAME}.cpp
    )

    add_test(${TEST_NAME} ${TEST_NAME})

    target_include_directories(${TEST_NAME}
        PRIVATE
            ${flatcfg-lib_INCLUDE_DIRS}
            ${CMAKE_SOURCE_DIR}
            ${CMAKE_SOURCE_DIR}/src/core
            ${CMAKE_SOURCE_DIR}/include/bosch/vrte/${ARA_VERSION}
            ${CMAKE_BINARY_DIR}
            ${CMAKE_BINARY_DIR}/src/${ARA_VERSION}/gen_vrte_fs/flatcfg-gen/machine/flatc
            ${CMAKE_BINARY_DIR}/src/${ARA_VERSION}/gen_vrte_fs/flatcfg-gen/swcl/flatc
            ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/mocks/include/
            $<BUILD_INTERFACE:${GTEST_INCLUDE_DIR}>
    )

    set_target_properties(${TEST_NAME}
        PROPERTIES
            POSITION_INDEPENDENT_CODE ON
    )

    target_link_libraries(${TEST_NAME}
        PRIVATE
            GTest::gtest_main
            GTest::gmock_main
            ${core-types_LIBRARIES}
            ${flatcfg-lib_LIBRARIES}
    )

    target_compile_definitions(${TEST_NAME}
        PRIVATE
            CFG_GOOD=/tmp/etc/${TEST_NAME}/cfg_good/dltd
            CFG_WITHOUT_DAEMONCONFIG=/tmp/etc/${TEST_NAME}/cfg_without_daemonconfig/dltd
            CFG_WITHOUT_DAEMONSINK=/tmp/etc/${TEST_NAME}/cfg_without_daemonsink/dltd
            CFG_MISMATCH_SWCL_FCNAME=/tmp/etc/${TEST_NAME}/cfg_mismatch_swcl_fcname/dltd
            CFG_NO_LOGSINK=/tmp/etc/${TEST_NAME}/cfg_no_logsink/dltd
            CFG_DEFAULT=/tmp/etc/${TEST_NAME}/cfg_default/dltd
            CFG_MACHINE=/tmp/etc/${TEST_NAME}/cfg_machine/dltd
            CFG_MULTIPLE_PROCESSES=/tmp/etc/${TEST_NAME}/cfg_multiple_processes/dltd
            CFG_MULTIPLE_SWCL=/tmp/etc/${TEST_NAME}/cfg_multiple_swcl/dltd
            CFG_EMPTY_SWCL_CONFIG=/tmp/etc/${TEST_NAME}/cfg_empty_swcl_config/dltd
            CFG_MISMATCH_MACHINE_FCNAME=/tmp/etc/${TEST_NAME}/cfg_mismatch_machine_fcname/dltd
    )

    # UT should be built after log_cfg_afaptor. Because generated header is needed for UT build.
    add_dependencies(${TEST_NAME} ${LIB_NAME})

    if(DO_COVERAGE)
        coverage_instrument_targets(
            VERBOSE
            TARGETS ${TEST_NAME}
        )
    endif()

    install(TARGETS ${TEST_NAME}
            RUNTIME DESTINATION share/test/VRTE_UT/${PROJECT_NAME}
            COMPONENT UT
    )
endforeach()
