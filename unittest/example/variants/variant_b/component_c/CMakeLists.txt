add_library(variant_b src/variant_b.cpp)

add_executable(component_c ${CMAKE_CURRENT_SOURCE_DIR}/test/variant_unittest.cpp)

target_link_libraries(component_c PRIVATE
    variant_b
    GTest::gtest
    GTest::gtest_main)

include(${SCRIPTS_ROOT_DIR}/gTest/google_test.cmake)