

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

add_library(fds
   src/ProcessFdInfo.cpp
   src/FileDescriptorServer.cpp)

add_library(EXM::FDS ALIAS fds)

target_link_libraries(fds
   EXM::UTILS
   EXM::REP
)

target_include_directories(fds BEFORE PRIVATE
   ./inc/
   ../rep/inc
   ../utils/inc
)
