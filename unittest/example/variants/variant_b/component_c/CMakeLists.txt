add_library(variant_b src/variant_b.cpp)

add_gtest(
    NAME component_c_example
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/test/variant_unittest.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/src/variant_b.cpp
    INCLUDE_DIRS
        ${CMAKE_CURRENT_LIST_DIR}/include
    LIBRARIES
        variant_b
        GTest::gtest
        GTest::gtest_main
    BUILD_ONLY OFF
)