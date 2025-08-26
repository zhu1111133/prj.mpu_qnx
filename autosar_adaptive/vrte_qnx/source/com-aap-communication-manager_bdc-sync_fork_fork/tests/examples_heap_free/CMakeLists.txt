# @copyright : 2022 Robert Bosch GmbH. All rights reserved.

# Custom cmake target for building all examples
add_custom_target(com_examples_heap_free)

# Following dependencies are only required internally
add_dependencies(com_examples_heap_free
    arapipcd
    someip_domain_gateway
    com-communication-manager
)

add_subdirectory(arapipcd)
add_subdirectory(e2e)
add_subdirectory(ipc)
add_subdirectory(s2s)
add_subdirectory(someip)
