# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

add_library(factory OBJECT
    FlatCfgFactory.cpp
    PhmEcuCfgTranslator.cpp
    MachineConfigFactory.cpp
)

add_dependencies(factory phm_model_gen_flatcfg_header)

target_link_libraries(factory 
    PUBLIC
        recoverynotify
        vrte::flatcfg-lib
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
