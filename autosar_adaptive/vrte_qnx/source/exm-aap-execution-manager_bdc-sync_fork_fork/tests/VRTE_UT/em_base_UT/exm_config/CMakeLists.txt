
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

add_library (ExMConfig_em_base_ut SHARED
                src/ExMConfig.cpp
                src/ErrorHook.cpp
            )

set_target_properties(ExMConfig_em_base_ut PROPERTIES OUTPUT_NAME "ExMConfig") 

target_include_directories(ExMConfig_em_base_ut PRIVATE ./src/)
target_include_directories(ExMConfig_em_base_ut PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_em_base_ut PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_em_base_ut PRIVATE ${EM_APPL}/deliverables/src/utils/inc)              
                
target_link_libraries(ExMConfig_em_base_ut
    EXM::TEST_COMMON)
                
install (TARGETS ExMConfig_em_base_ut DESTINATION ${INSTALL_FOLDER_BASE}/${THIS_TEST_NAME}/UT/)
