# @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

set(INSTALL_FOLDER "share/tests/examples_heap_free/com_example_someip")
set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

# We use a custom target, which can be used to build the SOME/IP example with all dependencies.
add_custom_target(com_example_someip ALL)
add_dependencies(com_examples_heap_free
    com_example_someip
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
