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

# Log is installed wrongly only in BT_InstanceSpecifierStability
set(SKIP_LOG ON)
setup_binary_test_base()

set(TEST_INCLUDE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_subdirectory(app1)
add_subdirectory(app2)
add_subdirectory(app3)

add_subdirectory(cfg_common)

add_subdirectory(BT_InstanceSpecifierStability_cfg_1)
add_subdirectory(BT_InstanceSpecifierStability_cfg_2)
add_subdirectory(BT_InstanceSpecifierStability_cfg_3)
add_subdirectory(BT_InstanceSpecifierStability_cfg_4)
