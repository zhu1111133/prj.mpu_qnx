# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH and ETAS GmbH, 2022-2024. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/${ARA_VERSION} ${CMAKE_CURRENT_SOURCE_DIR})

find_package(flatcfg-lib REQUIRED)

list(APPEND TEST ${NAME} LogCfgAdaptorError_Ext_UT)

foreach(TEST_NAME ${TEST})
    add_executable(${TEST_NAME}
        ${TEST_NAME}.cpp
    )

    add_test(${TEST_NAME} ${TEST_NAME})

    target_include_directories(${TEST_NAME}
        PRIVATE
            ${CMAKE_SOURCE_DIR}/src/core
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
    )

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
