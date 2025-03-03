

#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

add_library(log_printf
  src/PrintfLog.cpp
)

add_library(EXM::LOG_PRINTF ALIAS log_printf)

target_link_libraries(log_printf
  EXM::LOG)

# Make it position independent, because it is used in shared libraries.
set_target_properties(log_printf PROPERTIES POSITION_INDEPENDENT_CODE True)

target_include_directories(log_printf BEFORE PRIVATE
  ./inc/
  ../log/inc
)
