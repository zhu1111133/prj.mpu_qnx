# Specify test & executables
pipc_add_test(
    SUFFIX "BT"
    EXECUTABLES
        server_a
        server_b
	    client_c
	    client_d
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_server_a PRIVATE server_a.cpp)
target_sources(${CURRENT_TEST_NAME}_server_b PRIVATE server_b.cpp)
target_sources(${CURRENT_TEST_NAME}_client_c PRIVATE client_c.cpp)
target_sources(${CURRENT_TEST_NAME}_client_d PRIVATE client_d.cpp)