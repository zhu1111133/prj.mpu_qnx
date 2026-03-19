cmake_minimum_required(VERSION 3.21)

add_library(persistency_manager_test STATIC 
    ${CMAKE_SOURCE_DIR}/system/persistency_manager/src/persistency.cpp
    ${CMAKE_CURRENT_LIST_DIR}/stubs/persistency_stubs.cpp
)

# Compile persistency.cpp without inlining so Executable::PersistencyApp
# constructor, Init(), and Run() are emitted as linkable symbols.  Without
# this, -O3 inlines them entirely into main_ut and the test linker can't
# find them when PersistencyAppTest calls them through the header declaration.
set_source_files_properties(
    ${CMAKE_SOURCE_DIR}/system/persistency_manager/src/persistency.cpp
    TARGET_DIRECTORY persistency_manager_test
    PROPERTIES COMPILE_FLAGS "-O0 -fno-inline"
)

target_compile_definitions(persistency_manager_test PUBLIC UNIT_TEST)

target_include_directories(persistency_manager_test 
    PUBLIC
        ${CMAKE_SOURCE_DIR}/test/unittest/unittest_stub
        ${CMAKE_CURRENT_LIST_DIR}/inc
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
