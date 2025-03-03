
# ===================================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ===================================================================================
#
#  Here are all the ExMConfig configurations needed by different QTs and BT
#
# =============================================================================

add_subdirectory("default_config")
add_subdirectory("round_robin_sched")
add_subdirectory("fifo_sched")
add_subdirectory("other_sched")
if(${TARGET} STREQUAL "QNX")
    add_subdirectory("qnx_security_policy")
    add_subdirectory("qnx_security_policy_dummy")
endif()
