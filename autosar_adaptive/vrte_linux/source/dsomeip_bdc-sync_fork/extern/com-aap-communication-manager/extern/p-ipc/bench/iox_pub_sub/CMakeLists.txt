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
target_link_libraries(${CURRENT_TEST_NAME}_publisher iceoryx_posh iceoryx_utils)

target_sources(${CURRENT_TEST_NAME}_subscriber PRIVATE
    subscriber.cpp)
target_link_libraries(${CURRENT_TEST_NAME}_subscriber iceoryx_posh iceoryx_utils)


# HINT: iox-roudi will be built, but must be started manually to make this test work
add_dependencies(${CURRENT_TEST_NAME}_publisher iox-roudi)
add_dependencies(${CURRENT_TEST_NAME}_subscriber iox-roudi)