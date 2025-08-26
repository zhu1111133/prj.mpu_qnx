# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

set(BT_RESULT_DIR "${CMAKE_SOURCE_DIR}/_test_reports/_bt_reports")

macro(Add_BT BT_NAME)
    add_subdirectory("${BT_NAME}")
    list(APPEND ALL_BIN_TESTS "${BT_NAME}")
endmacro()

Add_BT(Abort_BT)
Add_BT(InitDeinit_BT)
Add_BT(TestErrorDomain_BT)
