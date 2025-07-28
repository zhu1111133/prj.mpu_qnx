# @copyright : 2022 Robert Bosch GmbH. All rights reserved.

# Custom cmake target for building all examples
add_custom_target(com_examples)

# Following dependencies are only required internally
add_dependencies(com_examples
    arapipcd
    someip_domain_gateway
    com-communication-manager
)

add_subdirectory(ipc)
