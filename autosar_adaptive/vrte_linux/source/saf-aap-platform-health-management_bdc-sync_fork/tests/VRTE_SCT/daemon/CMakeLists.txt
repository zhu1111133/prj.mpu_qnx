#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

phm_sct(NAME Daemon_SCT
    SRC_FILES 
        Daemon_SCT.cpp
    INCLUDES
        ${log-framework-if_MOCK_INCLUDE_DIRS}
        ${phm_model_gen_dir}
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log/ara/log
    LINKS
        vrte::log-framework-if
        daemon
        factory
        ifexm
        ifappl_common
        ifappl_daemon
        ipc
        recovery_action_api
        supervision
        exm-database-client-stub
        exm-state-client-stub
    DEPENDS
        ct_factory_flatcfg_gen_binary # Reuses Factory_FlatCfg_SCT config files  
	)

# Logging to Console is enabled.
target_compile_definitions(Daemon_SCT PRIVATE -DLOG_TYPE=1)

