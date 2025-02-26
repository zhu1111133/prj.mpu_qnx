# ==================================================================================
# C O P Y R I G H T
# ----------------------------------------------------------------------------------
# Copyright (c) 2020 - 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ==================================================================================

add_library(factory OBJECT
    FlatCfgFactory.cpp
    MachineConfigFactory.cpp
)

add_dependencies(factory phm_model_gen_flatcfg_header)

target_link_libraries(factory 
    PUBLIC
        recoverynotify
        vrte::flatcfg-lib
        vrte::exm-processstate-client-lib
)

target_include_directories(factory 
    PUBLIC
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
)

target_include_directories(factory 
    PUBLIC
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
)
