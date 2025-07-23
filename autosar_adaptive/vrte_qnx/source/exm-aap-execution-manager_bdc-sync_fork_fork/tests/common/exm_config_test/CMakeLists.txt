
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


add_library (ExMConfig_test_common SHARED
                src/ExMConfig.cpp
                src/ErrorHook.cpp
            )

set_target_properties(ExMConfig_test_common PROPERTIES OUTPUT_NAME "ExMConfig")

target_include_directories(ExMConfig_test_common PRIVATE ./src/)
target_include_directories(ExMConfig_test_common PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_test_common PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_test_common PRIVATE ${EM_APPL}/deliverables/src/utils/inc)
target_include_directories(ExMConfig_test_common PRIVATE ${EM_APPL}/deliverables/src/log/inc)
target_include_directories(ExMConfig_test_common PRIVATE ${EM_APPL}/deliverables/src/function_group_accessor/inc)
