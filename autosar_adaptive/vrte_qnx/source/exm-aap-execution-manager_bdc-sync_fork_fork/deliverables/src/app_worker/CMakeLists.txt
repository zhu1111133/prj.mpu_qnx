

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

add_library(apw
    src/ApplicationWorker.cpp
    src/ApplicationWorkerRequest.cpp)

add_library(EXM::APW ALIAS apw)

target_link_libraries(apw EXM::UTILS EXM::APL)

target_include_directories(apw BEFORE PRIVATE
    ./inc/
    ../utils/inc
    ../rep/inc
    ../app_launcher/inc
    ../../inc
)
