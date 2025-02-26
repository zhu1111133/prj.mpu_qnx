//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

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
        ERROR_LOG("FlatCfg::getSwClusterList failed, cannot load config. Error: " << res.Error().Message());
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
        ERROR_LOG("FlatCfg::load failed, cannot load config, Error: "
                  << flatcfg::global::g_flatcfgErrorDomain.Message((buf_res.Error().Value())));
        return false;
    }

    buffer_ = buf_res.Value();
    return true;
}

// NOTE: This function is useful if there exists 2 log-channels with same LogMode and Context ID values
// clang-format off
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ANNOTATION The end of this function cannot not be reached when Abort() is called, the remaining business logic is verified by tests.
#    pragma CTC SKIP
#endif
// coverity[autosar_cpp14_a8_4_11_violation] Used RAII-based smart_pointer for existing_channel and new_channel because it expresses lifetime semantics.
void LogConfigFlatcfg::UpdateExistingLogChannel(std::shared_ptr<ILogChannelConfig>& existing_channel,
                                                const std::shared_ptr<ILogChannelConfig>& new_channel) {
    // Helper lambda function to get the log level of a log channel
    // coverity[autosar_cpp14_a8_4_11_violation] Used RAII-based smart_pointer for channel because it expresses lifetime semantics.
    auto GetLogLevel = [](const std::shared_ptr<ILogChannelConfig>& channel) {
        if (channel == nullptr) {
            ERROR_LOG("Retrieval of LogLevel from flatcfg failed - channel is nullptr! Using WARN level as default instead");
            return kLogDefaultChannelLogLevel;
        }
        return channel->GetDefaultLogLevel().ValueOr(kLogDefaultChannelLogLevel);
    };
    // clang-format on

    // Helper lambda function to update the log channel if the new log channel has a higher log level
    // clang-format off
    // coverity[autosar_cpp14_a8_4_11_violation] Used RAII-based smart_pointer for existing_channel and new_channel because it expresses lifetime semantics.
    auto UpdateIfHigherLogLevel = [&](std::shared_ptr<ILogChannelConfig>& existing_channel,
                                      const std::shared_ptr<ILogChannelConfig>& new_channel) {
        if (GetLogLevel(new_channel) > GetLogLevel(existing_channel)) {
            existing_channel = new_channel;
        }
    };
    // clang-format on

    UpdateIfHigherLogLevel(existing_channel, new_channel);
}
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ENDSKIP
#endif

// coverity[autosar_cpp14_a8_4_11_violation] Used RAII-based smart_pointer for cfg_lc because it expresses lifetime semantics.
void LogConfigFlatcfg::UpdateLogChannelMap(const ara::log::internal::StringType& ctid, ara::log::LogMode mode,
                                           const std::shared_ptr<ILogChannelConfig>& cfg_lc) {
    // Check if the context id already exists in the map
    auto ctx_it = ctx_mode_channels_map_.find(ctid);
    if (ctx_it != ctx_mode_channels_map_.end()) {
        if (ctid.empty()) {
            WARN_LOG("Multiple DLT-LOG-SINKS defined without context-id");
        }
#ifdef DEBUG_FLATCFG
        else {
            INFO_LOG("Multiple DLT-LOG-SINKS defined with id=" << ctid);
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
        ERROR_LOG("Could not parse flatbuffer with LOGFlatBuffer::GetLOGEcuCfg()");
        return false;
    }

    auto user_config = log_cfg->userConfig();
    if (user_config == nullptr) {
        ERROR_LOG("Could not get userConfig by flatbuffer.");
        return false;
    }

    auto num_cfgs = user_config->size();
    if (num_cfgs != 1U) {
        ERROR_LOG("Expected exactly one userConfig, got " << num_cfgs << ", using defaults.");
        return false;
    }

    cfg_ = user_config->Get(0U);
    auto sinks = log_cfg->dltSinksUser();

#ifdef DEBUG_FLATCFG
    std::stringstream ss{};
    // coverity[NULL_RETURNS] This is intentional because it is used in developer logs.
    // coverity[cert_exp34_c_violation] This is intentional because it is used in developer logs.
    ss << "FLAT-CFG: \tipc_path=" << cfg_->ipcPath()->str() << "\n";
    // coverity[NULL_RETURNS] This is intentional because it is used in developer logs.
    // coverity[cert_exp34_c_violation] This is intentional because it is used in developer logs.
    ss << "FLAT-CFG: \tdls_application_id=" << cfg_->application()->id()->c_str() << "\n";
    // coverity[NULL_RETURNS] This is intentional because it is used in developer logs.
    // coverity[cert_exp34_c_violation] This is intentional because it is used in developer logs.
    ss << "FLAT-CFG: \tdls_application_description=" << cfg_->application()->description()->str() << "\n";
    ss << "FLAT-CFG: \tqueue_size=" << cfg_->queueSize() << "\n";
    ss << "FLAT-CFG: \tdisable_logging=" << cfg_->disableLogging() << "\n";
    ss << "FLAT-CFG: \tsession_id_support=" << cfg_->sessionIdSupport() << "\n";
    // coverity[NULL_RETURNS] This is intentional because it is used in developer logs.
    // coverity[cert_exp34_c_violation] This is intentional because it is used in developer logs.
    ss << "FLAT-CFG: \tdefault_channel_context_id=" << cfg_->defaultChannelContextId()->str() << "\n";
    // coverity[NULL_RETURNS] This is intentional because it is used in developer logs.
    // coverity[cert_exp34_c_violation] This is intentional because it is used in developer logs.
    ss << "FLAT-CFG: \tdefault_channel_context_description=" << cfg_->defaultChannelContextDescription()->str() << "\n";
    ss << "FLAT-CFG: \tdefault_lib_queue_size=" << cfg_->defaultLibQueueSize() << "\n";
    // coverity[NULL_RETURNS] This is intentional because it is used in developer logs.
    // coverity[cert_exp34_c_violation] This is intentional because it is used in developer logs.
    ss << "FLAT-CFG: \tdefault_application_id=" << cfg_->defaultApplicationId()->str() << "\n";
    // coverity[NULL_RETURNS] This is intentional because it is used in developer logs.
    // coverity[cert_exp34_c_violation] This is intentional because it is used in developer logs.
    ss << "FLAT-CFG: \tdefault_application_description=" << cfg_->defaultApplicationDescription()->str() << "\n";
    // coverity[NULL_RETURNS] This is intentional because it is used in developer logs.
    // coverity[cert_exp34_c_violation] This is intentional because it is used in developer logs.
    ss << "FLAT-CFG: \treceiver_thread_name=" << cfg_->receiverThreadName()->str() << "\n";
    // coverity[NULL_RETURNS] This is intentional because it is used in developer logs.
    // coverity[cert_exp34_c_violation] This is intentional because it is used in developer logs.
    ss << "FLAT-CFG: \tipc_user_dir_path=" << cfg_->ipcUserDirPath()->str() << "\n";
    ss << "FLAT-CFG: \tfifo_wait_millisec=" << cfg_->fifoWaitMillisec() << "\n";
    ss << "FLAT-CFG: \tfifo_again_wait=" << cfg_->fifoAgainWait() << "\n";
#endif
    ProcessFlatBufferParseSinks(sinks);
    return true;
}

void LogConfigFlatcfg::ProcessFlatBufferParseSinks(
    const flatbuffers::Vector<flatbuffers::Offset<LOGFlatBuffer::DltSinkUser>>* sinks) {
    auto set_sink_category = [this](LogMode mode) {
        if (mode == LogMode::kConsole) {
            this->is_console_used_ = true;
        } else {
            this->is_dltd_used_ = true;
        }
    };
#ifdef DEBUG_FLATCFG
    std::stringstream ss{};
#endif
    if (sinks) {
        for (auto sink : *sinks) {
            ara::log::internal::StringType ctid{
                (sink->context() != nullptr && sink->context()->id() != nullptr) ? sink->context()->id()->str() : ""};
            // clang-format off
            // coverity[autosar_cpp14_a18_5_8_violation] "UpdateLogChannelMap" already take care of pointer ownership management.
            std::shared_ptr<LogChannelConfigFlatcfg<LogConfigFlatcfg>> cfg_lc{
                std::make_shared<LogChannelConfigFlatcfg<LogConfigFlatcfg>>(*this, *sink)};
            // clang-format on

            // Get the log mode, or a empty log mode (0) if not set
            LogMode mode{cfg_lc->GetLogMode().ValueOr(LogMode(0))};
            set_sink_category(mode);

            // Update log channels map per log mode with the new channels
            UpdateLogChannelMap(ctid, mode, cfg_lc);
#ifdef DEBUG_FLATCFG
            ss << "FLAT-CFG: \tcontext_id=" << ctid << "\n";
            // clang-format off
            // RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "This is intentional because it is used in developer logs.", true)
            ss << "FLAT-CFG: \tlog_mode=" << mode << "\n";
            // clang-format on
#endif
        }
    } else {
        WARN_LOG("no DLT-LOG-SINK set (check if DLT-LOG-SINK-TO-PORT-PROTOTYPE-MAPPING exists for this Process)");
    }
#ifdef DEBUG_FLATCFG
    // Print DltSinkUser configuration values
    if (bool(sinks)) {
        for (auto sink : *sinks) {
            if (sink->category() != 0) {
                ss << "DltSinkUser - category: " << ara::core::to_string(sink->category()) << "\n";
            }
            if (sink->nonVerboseMode()) {
                ss << "DltSinkUser - nonVerboseMode: " << ara::core::to_string(static_cast<int>(sink->nonVerboseMode()))
                   << "\n";
            }
            if (sink->context() != nullptr) {
                // coverity[NULL_RETURNS] This is intentional because it is used in developer logs.
                // coverity[cert_exp34_c_violation] This is intentional because it is used in developer logs.
                ss << "DltSinkUser - context: " << sink->context()->id()->str() << "\n";
            }
            if (sink->defaultLogLevel() != 0) {
                ss << "DltSinkUser - defaultLogLevel: " << ara::core::to_string(sink->defaultLogLevel()) << "\n";
            }
        }
    }
    INFO_LOG(ss.str());
#endif
}

LogConfigFlatcfg::LogConfigFlatcfg() : ILogConfig() {
    if (!LoadFlatBuffer() || !ProcessFlatBuffer()) {
        return;
    }
    is_load_success_ = true;
}

const std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>>&
LogConfigFlatcfg::GetAllLogChannelConfig(StringView context_id) const {
    auto it_with_ctxid{ctx_mode_channels_map_.find(ara::log::internal::StringType(context_id))};
    if (it_with_ctxid == ctx_mode_channels_map_.end()) {
        return empty_channel_cfg_;
    } else {
        return it_with_ctxid->second;
    }
}

std::shared_ptr<ILogChannelConfig> LogConfigFlatcfg::GetLogChannelConfigWithMode(StringView context_id,
                                                                                 LogMode mode) const {
    auto it_with_ctxid{ctx_mode_channels_map_.find(ara::log::internal::StringType(context_id))};

    if (it_with_ctxid == ctx_mode_channels_map_.end()) {
        return nullptr;
    } else {
        const auto& channels{it_with_ctxid->second};
        auto it{channels.find(mode)};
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
        return Result<bool>::FromValue(dl);
    } else {
        return Result<bool>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
    }
}

Result<std::uint32_t> LogConfigFlatcfg::GetLibQueueSize() const {
    if (is_load_success_ && cfg_->queueSize() != 0) {
        return Result<std::uint32_t>::FromValue(static_cast<std::uint32_t>(cfg_->queueSize()));
    } else {
        WARN_LOG("Invalid Argument: Failed to read Config file or Queue size is set to 0.");
        return Result<std::uint32_t>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
    }
}

Result<StringView> LogConfigFlatcfg::GetApplicationId() const {
    if (is_load_success_ && cfg_->application() != nullptr && cfg_->application()->id() != nullptr &&
        cfg_->application()->id()->size() > 0UL) {
        return Result<StringView>::FromValue(StringView{cfg_->application()->id()->c_str()});
    } else {
        WARN_LOG("Invalid Argument: Failed to read config file or no application id set.");
        return Result<StringView>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
    }
}

Result<StringView> LogConfigFlatcfg::GetApplicationDescription() const {
    if (is_load_success_ && cfg_->application() != nullptr && cfg_->application()->description() != nullptr &&
        cfg_->application()->description()->size() > 0UL) {
        return Result<StringView>::FromValue(StringView{cfg_->application()->description()->c_str()});
    } else {
        WARN_LOG("Invalid Argument: Failed to read config file or application description not set.");
        return Result<StringView>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
    }
}

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch
