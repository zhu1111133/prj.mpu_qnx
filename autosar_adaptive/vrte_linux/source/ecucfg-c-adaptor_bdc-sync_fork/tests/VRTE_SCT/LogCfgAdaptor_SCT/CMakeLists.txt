#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# (c) 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

file(RELATIVE_PATH SCT_NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_SCT/ ${CMAKE_CURRENT_SOURCE_DIR})

find_package(flatcfg-lib REQUIRED)

list(APPEND TEST ${SCT_NAME})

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
            LINK_FLAGS "-O0 -fprofile-arcs -ftest-coverage"
            CXX_STANDARD 14
    )

    target_link_libraries(${TEST_NAME}
        PRIVATE
            GTest::gtest_main
            GTest::gmock_main
            ${core-types_LIBRARIES}
            ${flatcfg-lib_LIBRARIES}
            ${LIB_NAME}
    )

    # SCT should be built after log_cfg_afaptor.
    add_dependencies(${TEST_NAME} ${LIB_NAME})

    install(TARGETS ${TEST_NAME}
            RUNTIME DESTINATION share/test/VRTE_SCT/${PROJECT_NAME}
            COMPONENT CT
    )
endforeach()
