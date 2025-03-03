// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "log_cfg_adaptor_flatcfg.h"

static bosch::vrte::log::core::LogCfgAdaptorFlatcfg ConfigAdaptor;

void log_cfg_unload_daemon(LogCfgLogAndTraceInstantiation* logDaemonConfig) {
    ConfigAdaptor.UnloadDaemonConfig(logDaemonConfig);
}

LogCfgResult log_cfg_load_daemon(LogCfgLogAndTraceInstantiation* logDaemonConfig) {
    auto result = ConfigAdaptor.LoadDaemonConfig(logDaemonConfig);
    if (!result.HasValue()) {
        std::stringstream ss;
        ss << "LoadDaemonConfig() failed with error: " << result.Error().Message();
        ERROR_LOG(ss.str().c_str());
        return static_cast<LogCfgResult>(result.Error().Value());
    }

    return LogCfgResult::LOGCFG_RESULT_OK;
}

LogCfgResult log_cfg_load() {
    auto result = ConfigAdaptor.LoadFlatBuffer();
    if (!result.HasValue()) {
        std::stringstream ss;
        ss << "loadFlatBuffer() failed with error: " << result.Error().Message();
        ERROR_LOG(ss.str().c_str());
        return static_cast<LogCfgResult>(result.Error().Value());
    }

    return LogCfgResult::LOGCFG_RESULT_OK;
}
