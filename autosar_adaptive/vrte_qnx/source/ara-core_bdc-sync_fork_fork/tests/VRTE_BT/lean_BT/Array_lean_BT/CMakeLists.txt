#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_BT/lean_BT ${CMAKE_CURRENT_SOURCE_DIR})

Add_lean_BT(${NAME})

# Support ctest execution with native Linux build
# DO NOT move this inside the Add_lean_BT() macro - ctest requires relative test paths to glob all test bins,
# especially when replacing ${NAME} with the absolute path of the test binary in the command below.
add_test(${NAME} ${NAME})
