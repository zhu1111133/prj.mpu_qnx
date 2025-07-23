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

add_library(ExMConfig_Dummy SHARED
    src/ExMConfig.cpp
    src/ErrorHook.cpp
)

add_library(EXM::DUMMY_CONFIG ALIAS ExMConfig_Dummy)

target_include_directories(ExMConfig_Dummy BEFORE PRIVATE
    ./src
    ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/inc/
    ${PROJECT_SOURCE_DIR}/deliverables/src/rep/inc
    ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc
)

target_link_libraries(ExMConfig_Dummy PRIVATE
    EXM::REP
    EXM::UTILS
)

install(TARGETS ExMConfig_Dummy LIBRARY
        DESTINATION ${INSTALL_FOLDER_CT_LIBS}
        COMPONENT VRTE_CT
        OPTIONAL
)
