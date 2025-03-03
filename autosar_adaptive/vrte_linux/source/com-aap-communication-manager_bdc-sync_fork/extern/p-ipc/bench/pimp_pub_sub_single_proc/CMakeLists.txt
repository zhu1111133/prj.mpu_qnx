# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "BM"
    SOURCES
        pimp_pub_sub_BM.cpp
)

target_link_libraries(${CURRENT_TEST_NAME} pipc)