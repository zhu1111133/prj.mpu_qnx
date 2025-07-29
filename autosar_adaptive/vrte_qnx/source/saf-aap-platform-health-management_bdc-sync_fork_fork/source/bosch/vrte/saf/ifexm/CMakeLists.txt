# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ================================================================================

add_library(ifexm OBJECT
    ProcessState.cpp
    ProcessStateReader.cpp
    ProcessCfg.cpp
)

target_link_libraries(ifexm 
    PUBLIC
        vrte::exm-processstate-client-lib
)

target_include_directories(ifexm 
    PUBLIC 
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
)
