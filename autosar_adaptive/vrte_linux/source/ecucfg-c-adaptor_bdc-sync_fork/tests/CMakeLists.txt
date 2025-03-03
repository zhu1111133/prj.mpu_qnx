# /*
# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# **********************************************************************************************************************
# */

# Helps execute all tests under subdirs using ctest - Do not move!
enable_testing()

# Locate GTest
find_package(GTest REQUIRED)

# add test sub-directories
add_subdirectory(VRTE_UT)
add_subdirectory(VRTE_BT)
add_subdirectory(VRTE_SCT)

# Linux native build
add_custom_target(coverage
    COMMAND lcov -c -i -d ${CMAKE_BINARY_DIR} -b ${CMAKE_SOURCE_DIR} --no-external -o cov_before.info
    COMMAND ctest
    COMMAND lcov -c -d ${CMAKE_BINARY_DIR} -b ${CMAKE_SOURCE_DIR} --no-external -o cov_after.info
    COMMAND lcov -a cov_before.info -a cov_after.info -o cov.info
    COMMAND genhtml -o ${CMAKE_BINARY_DIR}/html cov.info
)
