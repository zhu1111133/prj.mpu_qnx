# /*
# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018-2022. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# **********************************************************************************************************************
# */

# Helps execute all tests under subdirs using ctest - Do not move!
enable_testing()

# load testing cmake interface library
include(${PROJECT_SOURCE_DIR}/tests/VRTE_UT/coretypes-testing.cmake)

add_subdirectory(VRTE_BT)
add_subdirectory(VRTE_SCT)
add_subdirectory(VRTE_UT)
