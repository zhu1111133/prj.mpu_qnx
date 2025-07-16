# @copyright 2023 Robert Bosch GmbH. All rights reserved.

# load testing cmake library
include(data-vrte-testing)
include(flatbuffers-gen)

add_subdirectory(VRTE_BT)
add_subdirectory(VRTE_SCT)
add_subdirectory(VRTE_UT)
