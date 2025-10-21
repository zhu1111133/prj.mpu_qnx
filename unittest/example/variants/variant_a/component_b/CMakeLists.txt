add_gtest(
    NAME component_b_example
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/test/variant_unittest.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/src/variant_a.cpp
    INCLUDE_DIRS
        ${CMAKE_CURRENT_LIST_DIR}/include
    LIBRARIES
        variant_a
        GTest::gtest
        GTest::gtest_main
    BUILD_ONLY OFF
)