# Specify test & executables
pipc_add_test(
    SUFFIX "BT"
    EXECUTABLES
        client_a
        client_b
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_client_a PRIVATE client_a.cpp)
target_sources(${CURRENT_TEST_NAME}_client_b PRIVATE client_b.cpp)
