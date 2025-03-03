#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

add_library(recoverynotify OBJECT
    Notification.cpp
    RecoveryProxyWrapper.cpp
)

target_include_directories(recoverynotify
    PUBLIC
        ${phm_model_gen_dir}/phm_model
        ${phm_model_gen_dir}/phmcore_model
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
)

target_link_libraries(recoverynotify
    PUBLIC
        recovery_action_api
)
