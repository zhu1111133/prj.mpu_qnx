# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "BM"
    SOURCES
        iox_socket_BM.cpp
)

target_link_libraries(${CURRENT_TEST_NAME} iceoryx_utils)