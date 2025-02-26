# Specify test & executables
pipc_add_test(
    SUFFIX "BT"
    EXECUTABLES
        publisher_a
        publisher_b
        subscriber_c
        subscriber_d
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_publisher_a PRIVATE publisher_a.cpp)
target_sources(${CURRENT_TEST_NAME}_publisher_b PRIVATE publisher_b.cpp)
target_sources(${CURRENT_TEST_NAME}_subscriber_c PRIVATE subscriber_c.cpp)
target_sources(${CURRENT_TEST_NAME}_subscriber_d PRIVATE subscriber_d.cpp)
