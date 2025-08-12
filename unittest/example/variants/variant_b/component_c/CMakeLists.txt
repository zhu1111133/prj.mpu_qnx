add_library(variant_b src/variant_b.cpp)

target_include_directories(variant_b PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(component_c ${CMAKE_CURRENT_SOURCE_DIR}/test/variant_unittest.cpp)

target_link_libraries(component_c PRIVATE
    variant_b
    GTest::gtest
    GTest::gtest_main)

set(test_component component_c)

include(${SCRIPTS_ROOT_DIR}/gTest/google_test.cmake)