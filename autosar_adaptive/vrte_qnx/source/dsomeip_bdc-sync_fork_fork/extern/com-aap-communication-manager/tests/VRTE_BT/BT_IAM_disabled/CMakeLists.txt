# =====================================================================================
#  C O P Y R I G H T
# -------------------------------------------------------------------------------------
#  @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
# 
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =====================================================================================

set(SKIP_LOG "true")
setup_binary_test_base()

# Required to get RootlessExecution.hpp
link_libraries(pipc_tests_common)

set(TEST_INCLUDE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_subdirectory(app1)
add_subdirectory(app2)

add_subdirectory(cfg/common)

add_subdirectory(cfg/IAM_disabled)
add_subdirectory(cfg/No_IAM_instantiation)
