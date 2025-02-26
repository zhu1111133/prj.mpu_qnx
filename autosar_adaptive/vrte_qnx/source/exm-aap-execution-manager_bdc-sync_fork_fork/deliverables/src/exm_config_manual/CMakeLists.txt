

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

add_library(rb-exm-config
    src/Loader.cpp
)

add_library(EXM::CONFIGURATION ALIAS rb-exm-config)
target_link_libraries(rb-exm-config
    EXM::UTILS
    EXM::LDR)

target_include_directories(rb-exm-config BEFORE PRIVATE
    ./inc/
    ../ldr/inc
    ../utils/inc
)
