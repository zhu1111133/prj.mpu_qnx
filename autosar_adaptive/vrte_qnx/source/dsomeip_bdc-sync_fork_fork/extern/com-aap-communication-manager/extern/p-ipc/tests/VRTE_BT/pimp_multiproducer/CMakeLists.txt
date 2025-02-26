link_libraries(pipc)

# Specify test & executables
pipc_add_test(
    SUFFIX "BT"
    EXECUTABLES
        producer_a
        producer_b
        producer_c
        consumer_a
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_producer_a PRIVATE producer_a.cpp)
target_sources(${CURRENT_TEST_NAME}_producer_b PRIVATE producer_b.cpp)
target_sources(${CURRENT_TEST_NAME}_producer_c PRIVATE producer_c.cpp)
target_sources(${CURRENT_TEST_NAME}_consumer_a PRIVATE consumer_a.cpp)
