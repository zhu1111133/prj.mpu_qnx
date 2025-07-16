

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

add_library(fgctrl
    src/FuncGroupRequest.cpp
    src/FuncGroupRequestContainer.cpp
    src/FuncGroupController.cpp)

add_library(EXM::FGCTRL ALIAS fgctrl)

target_link_libraries(fgctrl EXM::FGM EXM::MSM EXM::UTILS)

target_include_directories(fgctrl BEFORE PRIVATE
    ./inc/
    ../log/inc
    ../utils/inc
    ../function_group_accessor/inc
    ../function_group_manager/inc
    ../rep/inc
    ../machine_state_manager/inc
    ../app_launcher/inc
    ../../inc
    ../process_state_notifier/inc # for unrecoverable state accessor
)
