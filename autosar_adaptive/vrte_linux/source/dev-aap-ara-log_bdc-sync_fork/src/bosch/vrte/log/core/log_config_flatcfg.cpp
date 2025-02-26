//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "core/log_config_flatcfg.h"

#include <sstream>

#include "ara/core/core_error_domain.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "core/internal_log.h"
#include "core/log_channel_config_flatcfg.h"
#include "flatcfg/flatcfg.h"
#include "log_flatcfg_generated.h"

using ara::core::CoreErrc;
using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;
using ara::log::LogMode;

namespace bosch {
namespace vrte {
namespace log {
namespace core {

bool LogConfigFlatcfg::LoadFlatBuffer() {
    flatcfg::FlatCfg fcfg(flatbuffers::vrte::LOG{});

    auto res = fcfg.getSwClusterList();
    if (!res.HasValue()) {
        std::stringstream ss;
        ss << "FlatCfg::getSwClusterList failed, cannot load config. Error: " << res.Error().Message();
        ERROR_LOG(ss.str());
        return false;
    }
    auto swc_list = res.Value();

    if (swc_list.empty()) {
        WARN_LOG("FlatCfg::getSwClusterList is empty, default configuration is used");
        return false;
    }

    // Always choosing the first available cluster here.
    auto swc = swc_list.at(0U);

    auto buf_res = fcfg.load(swc);
    if (!buf_res.HasValue()) {
        std::stringstream ss;
        ss << "FlatCfg::load failed, cannot load config, Error: " << flatcfg::global::g_flatcfgErrorDomain.Message((buf_res.Error().Value()));
        ERROR_LOG(ss.str());
        return false;
    }

    buffer_ = buf_res.Value();
    return true;
}

// NOTE: This function is useful if there exists two logchannels with same mode and ctid
void LogConfigFlatcfg::UpdateExistingLogChannel(std::shared_ptr<ILogChannelConfig>& existing_channel,
                                                const std::shared_ptr<ILogChannelConfig>& new_channel) {
    // Helper function to get the log level of a log channel
    auto GetLogLevel = [](const std::shared_ptr<ILogChannelConfig>& channel) {
        return channel->GetDefaultLogLevel().ValueOr(kLogDefaultChannelLogLevel);
    };

    // Helper function to update the log channel if the new log channel has a higher log level
    auto UpdateIfHigherLogLevel = [&](std::shared_ptr<ILogChannelConfig>& existing_channel,
                                      const std::shared_ptr<ILogChannelConfig>& new_channel) {
        if (GetLogLevel(new_channel) > GetLogLevel(existing_channel)) {
            existing_channel = new_channel;
        }
    };

    UpdateIfHigherLogLevel(existing_channel, new_channel);
}

void LogConfigFlatcfg::UpdateLogChannelMap(const ara::core::String& ctid, ara::log::LogMode mode,
                                           const std::shared_ptr<ILogChannelConfig>& cfg_lc) {
    // Check if the context id already exists in the map
    auto ctx_it = ctx_mode_channels_map_.find(ctid);
    if (ctx_it != ctx_mode_channels_map_.end()) {
        std::stringstream ss;
        if (ctid.empty()) {
            ss << "Multiple DLT-LOG-SINKS defined without context-id";
            WARN_LOG(ss.str());
        }
#ifdef DEBUG_FLATCFG
        else {
            ss << "Multiple DLT-LOG-SINKS defined with id=" << ctid;
            INFO_LOG(ss.str());
        }
#endif

        // Look for the log mode and its log channel
        auto& mode_channels_map = ctx_it->second;
        auto mode_it = mode_channels_map.find(mode);
        if (mode_it != mode_channels_map.end()) {
            // If the log mode already exists, check the log level of the existing and new log channels
            // Update the existing log channel if the new log channel has a higher log level
            UpdateExistingLogChannel(mode_it->second, cfg_lc);
        } else {
            // If a log channel with the same mode does not exist
            (void)mode_channels_map.emplace(mode, cfg_lc);
            ctx_it->second = mode_channels_map;
        }
    } else {
        // If a log channel with the same context id does not exist
        std::unordered_map<LogMode, std::shared_ptr<ILogChannelConfig>> logmode_logchannel;
        (void)logmode_logchannel.emplace(mode, cfg_lc);
        (void)ctx_mode_channels_map_.emplace(ctid, logmode_logchannel);
    }
}

bool LogConfigFlatcfg::ProcessFlatBuffer() {
    auto log_cfg = LOGFlatBuffer::GetLOGEcuCfg(buffer_.get());
    if (log_cfg == nullptr) {
        ERROR_LOG("Could not parse flatbuffer");
        return false;
    }

    auto user_config = log_cfg->userConfig();
    if (user_config == nullptr) {
        std::stringstream ss;
        ss << "User Configuration is missing.";
        ERROR_LOG(ss.str());
        return false;
    }

    auto num_cfgs = user_config->size();
    if (num_cfgs != 1U) {
        std::stringstream ss;
        ss << "Expected exactly one userConfig, got " << num_cfgs << ", using defaults.";
        ERROR_LOG(ss.str());
        return false;
    }

    cfg_ = user_config->Get(0U);
    auto sinks = log_cfg->dltSinksUser();

    auto set_sink_category = [this](LogMode mode) {
        if (mode == LogMode::kConsole) {
            this->is_console_used_ = true;
        } else if (mode == LogMode::kRemote || mode == LogMode::kFile) {
            this->is_dltd_used_ = true;
        }
    };
#ifdef DEBUG_FLATCFG
    std::stringstream ss;
    ss << "FLAT-CFG: \tipc_path=" << cfg_->ipcPath()->str() << "\n";
    ss << "FLAT-CFG: \tdls_application_id=" << cfg_->application()->id()->c_str() << "\n";
    ss << "FLAT-CFG: \tdls_application_description=" << cfg_->application()->description()->str() << "\n";
    ss << "FLAT-CFG: \tqueue_size=" << cfg_->queueSize() << "\n";
    ss << "FLAT-CFG: \tdisable_logging=" << cfg_->disableLogging() << "\n";
#endif
    if (sinks) {
        for (auto sink : *sinks) {
            String ctid = sink->context() != nullptr ? sink->context()->id()->str() : "";
            auto cfg_lc = std::make_shared<LogChannelConfigFlatcfg<LogConfigFlatcfg>>(*this, *sink);

            // Get the log mode, or a empty log mode (0) if not set
            LogMode mode = cfg_lc->GetLogMode().ValueOr(LogMode(0));
            set_sink_category(mode);

            // Update log channels map per log mode with the new channels
            UpdateLogChannelMap(ctid, mode, cfg_lc);
#ifdef DEBUG_FLATCFG
            ss << "FLAT-CFG: \tcontext_id=" << ctid << "\n";
            ss << "FLAT-CFG: \tlog_mode=" << mode << "\n";
#endif
        }
    } else {
        std::stringstream ss;
        ss << "no DLT-LOG-SINK set (check if DLT-LOG-SINK-TO-PORT-PROTOTYPE-MAPPING exists for this Process)";
        WARN_LOG(ss.str());
    }
#ifdef DEBUG_FLATCFG
    INFO_LOG(ss.str());
#endif
    return true;
}

LogConfigFlatcfg::LogConfigFlatcfg() {
    if (!LoadFlatBuffer() || !ProcessFlatBuffer()) {
        return;
    }
    is_load_success_ = true;
}

std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>> LogConfigFlatcfg::GetAllLogChannelConfig(
    StringView context_id) const {
    auto it_with_ctxid = ctx_mode_channels_map_.find(String(context_id));
    if (it_with_ctxid == ctx_mode_channels_map_.end()) {
        return {};
    } else {
        return it_with_ctxid->second;
    }
}

std::shared_ptr<ILogChannelConfig> LogConfigFlatcfg::GetLogChannelConfigWithMode(StringView context_id,
                                                                                 LogMode mode) const {
    auto it_with_ctxid = ctx_mode_channels_map_.find(String(context_id));

    if (it_with_ctxid == ctx_mode_channels_map_.end()) {
        return nullptr;
    } else {
        auto channels = it_with_ctxid->second;
        auto it = channels.find(mode);
        if (it == channels.end()) {
            return nullptr;
        } else {
            return it->second;
        }
    }
}

bool LogConfigFlatcfg::IsConsoleUsed() const {
    return is_console_used_;
}

bool LogConfigFlatcfg::IsDLTDUsed() const {
    return is_dltd_used_;
}

bool LogConfigFlatcfg::IsConfigLoaded() const {
    return is_load_success_;
}

Result<bool> LogConfigFlatcfg::GetDisableLogging() const {
    if (is_load_success_) {
        bool dl = cfg_->disableLogging();
        return dl;
    } else {
        return Result<bool>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
    }
}

Result<std::uint32_t> LogConfigFlatcfg::GetLibQueueSize() const {
    if (is_load_success_ && cfg_->queueSize() != 0) {
        return static_cast<std::uint32_t>(cfg_->queueSize());
    } else {
        return Result<std::uint32_t>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
    }
}

Result<String> LogConfigFlatcfg::GetApplicationId() const {
    if (is_load_success_ && cfg_->application()->id()->str() != "") {
        return String{cfg_->application()->id()->c_str()};
    } else {
        return Result<String>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
    }
}

Result<String> LogConfigFlatcfg::GetApplicationDescription() const {
    if (is_load_success_ && cfg_->application()->description()->str() != "") {
        return String{cfg_->application()->description()->c_str()};
    } else {
        return Result<String>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
    }
}

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch
