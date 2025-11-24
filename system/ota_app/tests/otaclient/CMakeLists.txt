# **************************************************************
# *                                                            *
# *    Bosch Global Software Technologies Company Limited      *
# *            Nguyen Huu Nghia (MS/EDS12-XC)                  *
# *                                                            *
# **************************************************************

set(TEST_TARGET FunctionManager_UT)

add_executable(${TEST_TARGET}
    FunctionManager_UT.cpp
    FunctionManager_UT.hpp
    FunctionManager_private_wrap.hpp
    FunctionManager_stubs.cpp
)

target_include_directories(${TEST_TARGET} BEFORE PRIVATE
    # ${CMAKE_CURRENT_SOURCE_DIR}/../mocks
    ${CMAKE_CURRENT_SOURCE_DIR}/../mocks/log
    # ${CMAKE_CURRENT_SOURCE_DIR}/../mocks/ara
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/app/otaclient/Common
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/utils/type
)

target_compile_definitions(${TEST_TARGET} PRIVATE FM_UT_ACCESS_PRIVATE FM_UT_MINIMAL)

find_package(GTest REQUIRED)

target_link_libraries(${TEST_TARGET}
    PRIVATE
        GTest::gtest
        GTest::gtest_main
)

add_test(NAME ${TEST_TARGET} COMMAND ${TEST_TARGET})
message(STATUS "otaclient_UT cmake done")
