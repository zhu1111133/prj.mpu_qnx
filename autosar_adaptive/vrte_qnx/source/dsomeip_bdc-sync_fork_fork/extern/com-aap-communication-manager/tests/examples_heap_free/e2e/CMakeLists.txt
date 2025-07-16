# @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

# As an example using COM as external dependency, we need to use find_package
# find_package(com-communication-manager REQUIRED)

set(INSTALL_FOLDER "share/tests/examples_heap_free/com_example_e2e")
set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

# We use a custom target, which can be used to build the E2E example with all dependencies.
add_custom_target(com_example_e2e ALL)
add_dependencies(com_examples_heap_free
    com_example_e2e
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
