# @copyright : 2022 Robert Bosch GmbH. All rights reserved.

# As an example using COM as external dependency, we need to use find_package
# find_package(com-communication-manager REQUIRED)

set(INSTALL_FOLDER "share/examples/com_example_ipc")

# We use a custom target, which can be used to build the IPC example with all dependencies.
add_custom_target(com_example_ipc ALL)
add_dependencies(com_examples
    com_example_ipc
)

# Common include files for both proxy and skeleton used for an easier overview of the
# actual differences in the proxy and skeleton apps.
include_directories(include)

# The configuration used in both proxy and skeleton
add_subdirectory(cfg)

# The proxy app
add_subdirectory(proxy)

# The skeleton app
add_subdirectory(skeleton)

# Internal test definition used by COM to verify that the example works
add_test(com_example_ipc ${TESTING_RUNNER_CMD})
configure_file(test.json.in test.json @ONLY)
