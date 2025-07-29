# @copyright 2020 Robert Bosch GmbH. All rights reserved.

# load testing cmake library
include(data-vrte-testing)

# Binary tests
add_subdirectory(VRTE_BT)
# Software component tests
# No SCT in this project for now
#add_subdirectory(VRTE_SCT)
# Unit (class) tests
add_subdirectory(VRTE_UT)
