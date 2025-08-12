add_executable(component_b ${CMAKE_CURRENT_SOURCE_DIR}/test/variant_unittest.cpp)

target_link_libraries(component_b PRIVATE
    variant_a
    GTest::gtest
    GTest::gtest_main)

set(test_component component_b)

include(${SCRIPTS_ROOT_DIR}/gTest/google_test.cmake)