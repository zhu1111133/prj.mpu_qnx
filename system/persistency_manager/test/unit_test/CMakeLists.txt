cmake_minimum_required(VERSION 3.21)

add_library(persistency_manager_test STATIC 
    ${CMAKE_SOURCE_DIR}/system/persistency_manager/src/persistency.cpp
    ${CMAKE_CURRENT_LIST_DIR}/src/persistency_stubs.cpp
)

target_include_directories(persistency_manager_test 
    PUBLIC
        ${CMAKE_SOURCE_DIR}/test/unittest/unittest_stub
        ${CMAKE_CURRENT_LIST_DIR}/inc
)

target_compile_definitions(persistency_manager_test PRIVATE UNIT_TEST)

# -fkeep-inline-functions forces GCC/Coco to emit out-of-line symbols for
# every inline function defined in persistency.cpp (including the inline
# PersistencyApp class methods).  Applied narrowly to persistency.cpp only
# so that the flag does not affect the stubs translation unit.
set_source_files_properties(
    ${CMAKE_SOURCE_DIR}/system/persistency_manager/src/persistency.cpp
    PROPERTIES COMPILE_FLAGS "-fkeep-inline-functions"
)

# -fkeep-inline-functions forces GCC to emit symbols for inline functions
# (such as PersistencyApp's methods defined inline in the class body inside
# persistency.cpp) even when they are not odr-used within that translation
# unit.  Without this flag, the symbols are absent under UNIT_TEST (because
# main() is excluded) and the linker cannot resolve calls from the test TU.
target_compile_options(persistency_manager_test PRIVATE -fkeep-inline-functions)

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
