# Add test executable & ctest
pipc_add_test_single(
    SUFFIX "BM"
    SOURCES
        uds_socket_BM.cpp
)

if (${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
    target_link_libraries(${CURRENT_TEST_NAME} socket)
endif()