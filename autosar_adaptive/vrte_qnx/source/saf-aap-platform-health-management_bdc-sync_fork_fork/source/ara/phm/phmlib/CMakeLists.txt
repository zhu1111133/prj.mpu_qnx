# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

add_library(phm-lib OBJECT
    SupervisedEntityImplWrapper.cpp
    SupervisedEntityImpl.cpp
)

add_dependencies(phm-lib phm_model_gen_flatcfg_header)

target_include_directories(phm-lib 
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
        ${PROJECT_SOURCE_DIR}/source
        ${phm_model_gen_dir}/phm_model
        ${phm_model_gen_dir}/phmcore_model
)

target_link_libraries(phm-lib 
    PUBLIC
        vrte::flatcfg-lib
)
