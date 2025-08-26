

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

message(STATUS "log-framework-if_LIBRARIES    : ${log-framework-if_LIBRARIES}")
message(STATUS "log-framework-if_INCLUDE_DIRS : ${log-framework-if_INCLUDE_DIRS}")

add_library(log_aralog
  src/AraLog.cpp
)

add_library(EXM::LOG_ARALOG ALIAS log_aralog)

target_link_libraries(log_aralog
  EXM::LOG
  ${log-framework-if_LIBRARIES}
)

# Make it position independent, because it is used in shared libraries.
set_target_properties(log_aralog PROPERTIES POSITION_INDEPENDENT_CODE True)

target_include_directories(log_aralog BEFORE PRIVATE
  ./inc
  ../log/inc
  ../utils/inc
  ${log-framework-if_INCLUDE_DIRS}
)
