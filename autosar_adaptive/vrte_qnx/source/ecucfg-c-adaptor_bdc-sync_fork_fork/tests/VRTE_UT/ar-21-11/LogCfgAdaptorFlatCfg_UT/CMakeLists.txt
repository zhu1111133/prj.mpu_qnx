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

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/${ARA_VERSION} ${CMAKE_CURRENT_SOURCE_DIR})

find_package(flatcfg-lib REQUIRED)

add_executable(${NAME}
    ${NAME}.cpp
)

add_test(${NAME} ${NAME})

target_include_directories(${NAME}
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

set_target_properties(${NAME}
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
)

target_link_libraries(${NAME}
    PRIVATE
        GTest::gtest_main
        GTest::gmock_main
        ${core-types_LIBRARIES}
        ${flatcfg-lib_LIBRARIES}
)

# UT should be built after log_cfg_afaptor. Because generated header is needed for UT build.
add_dependencies(${NAME} ${LIB_NAME})

if(DO_COVERAGE)
    coverage_instrument_targets(
        VERBOSE
        TARGETS ${NAME}
    )
endif()

install(TARGETS ${NAME}
        RUNTIME DESTINATION share/test/VRTE_UT/${PROJECT_NAME}
        COMPONENT UT
)
