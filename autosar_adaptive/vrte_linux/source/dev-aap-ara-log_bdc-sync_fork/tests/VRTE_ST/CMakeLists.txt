# C O P Y R I G H T
#-----------------------------------------------------------------------------
# @copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#==============================================================================

macro(log_st test_name)
    install(TARGETS ${test_name}
            RUNTIME DESTINATION share/test/VRTE_ST/${PROJECT_NAME}
            COMPONENT ST
    )

endmacro()

add_subdirectory(dltdStartStop_ST)
add_subdirectory(KillDaemon_ST)