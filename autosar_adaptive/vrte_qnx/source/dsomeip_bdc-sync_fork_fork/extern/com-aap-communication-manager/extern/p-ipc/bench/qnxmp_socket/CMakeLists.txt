# Add test & executables
pipc_add_test(
    SUFFIX "BM"
    EXECUTABLES
        server
        client
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_server PRIVATE
    server.cpp)
target_link_libraries(${CURRENT_TEST_NAME}_server qnxmp_with_router)

target_sources(${CURRENT_TEST_NAME}_client PRIVATE
    client_BM.cpp)
target_link_libraries(${CURRENT_TEST_NAME}_client qnxmp_with_router)
