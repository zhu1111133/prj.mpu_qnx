# Specify test & executables
pipc_add_test(
    SUFFIX "BM"
    EXECUTABLES
        publisher
        subscriber
)

# Add test sources
target_sources(${CURRENT_TEST_NAME}_publisher PRIVATE
    publisher_BM.cpp)
target_link_libraries(${CURRENT_TEST_NAME}_publisher pipc)

target_sources(${CURRENT_TEST_NAME}_subscriber PRIVATE
    subscriber.cpp)
target_link_libraries(${CURRENT_TEST_NAME}_subscriber pipc)
