cmake_minimum_required(VERSION 3.21)

add_library(persistency_manager_test STATIC 
    ${CMAKE_SOURCE_DIR}/system/persistency_manager/src/persistency.cpp
    ${CMAKE_CURRENT_LIST_DIR}/stubs/persistency_stubs.cpp
)

target_compile_definitions(persistency_manager_test PUBLIC UNIT_TEST)

target_include_directories(persistency_manager_test 
    PUBLIC
        ${CMAKE_SOURCE_DIR}/test/unittest/unittest_stub
)

add_gtest_rabbit(
    NAME "PersistencyManagerTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/src/persistency_unittest.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_SOURCE_DIR}/system/persistency_manager/src/persistency.cpp
    LIBRARIES
        persistency_manager_test
        int::unittest_settings
    GMOCK
)

add_dependencies(mpc4_mcu_app_all_unit_tests PersistencyManagerTest)
