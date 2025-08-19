
# Test configuration
get_filename_component(CURRENT_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
add_test(${CURRENT_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(test.json.in test.json)

# Test executables
add_executable(app1 app1.cpp)
add_executable(app2 app2.cpp)
