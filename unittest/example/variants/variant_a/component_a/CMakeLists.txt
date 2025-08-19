add_library(variant_a src/variant_a.cpp)

target_include_directories(variant_a PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(component_a ${CMAKE_CURRENT_SOURCE_DIR}/test/variant_unittest.cpp)

target_link_libraries(component_a PRIVATE
    variant_a
    GTest::gtest
    GTest::gtest_main)

set(test_component component_a)

include(${SCRIPTS_ROOT_DIR}/gTest/google_test.cmake)