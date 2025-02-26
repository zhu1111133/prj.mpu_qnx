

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
    EXM::LDR
    EXM::CFGLDR
    EXM::PSN)

target_include_directories(rb-exm-config BEFORE PUBLIC
    ${EM_APPL}/deliverables/src/exm_config_ecucfg/inc/
    ${EM_APPL}/deliverables/src/utils/inc
    ${EM_APPL}/deliverables/src/manifest_front_end/inc
    ${EM_APPL}/deliverables/src/config_loader/inc
    ${EM_APPL}/deliverables/src/execution_manager_base/inc
    ${EM_APPL}/deliverables/src/prd_base/inc
    ${EM_APPL}/deliverables/src/fds/inc
    ${EM_APPL}/deliverables/src/ldr/inc
    ${EM_APPL}/deliverables/src/app_launcher/inc
)

if("${TARGET}" STREQUAL "QNX")
    target_include_directories(rb-exm-config BEFORE PRIVATE
        ../prd_qnx/inc
    )
else()
    target_include_directories(rb-exm-config BEFORE PRIVATE
        ../prd_linux/inc
    )
endif()
