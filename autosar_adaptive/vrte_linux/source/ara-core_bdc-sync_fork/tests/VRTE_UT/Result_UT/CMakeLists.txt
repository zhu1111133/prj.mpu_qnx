# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2019-2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

file(RELATIVE_PATH UT_NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_UT ${CMAKE_CURRENT_SOURCE_DIR})

list(APPEND TEST ${UT_NAME} ResultStorage_UT)

foreach(TEST_NAME ${TEST})
    coretypes_ut(NAME ${TEST_NAME}
        SRC
            ${TEST_NAME}.cpp
            ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
        )
endforeach()
