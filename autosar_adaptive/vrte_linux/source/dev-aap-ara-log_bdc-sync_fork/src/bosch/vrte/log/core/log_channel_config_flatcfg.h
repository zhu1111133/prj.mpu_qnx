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

#ifndef BOSCH_VRTE_LOG_CORE_LOG_CHANNEL_CONFIG_FLATCFG_H_
#define BOSCH_VRTE_LOG_CORE_LOG_CHANNEL_CONFIG_FLATCFG_H_

#include "ara/core/core_error_domain.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/log/common.h"
#include "core/i_log_channel_config.h"
#include "core/internal_log.h"
#include "log_flatcfg_generated.h"

using ara::core::CoreErrc;
using ara::core::Result;
using ara::log::LogLevel;
using ara::log::LogMode;

namespace bosch {
namespace vrte {
namespace log {
namespace core {

/// @brief Parse LOG.ecucfgdsl log level int
/// @details
///
/// Converts the LOG.ecucfgdsl int (custom enum not supported)
/// to a LogLevel.
/// vrte-adaptive-contributions:/ecucfgdsl/dsls/LOG.ecucfgdsl
ara::log::LogLevel ParseFlatcfgLogLevel(std::int32_t lvl_int);

// This needs to be in sync with the LOG.ecucfgdsl
enum class FlatcfgLogMode : uint32_t {
    LOGCFG_LOG_MODE_CONSOLE = 1U << 0U,
    LOGCFG_LOG_MODE_FILE = 1U << 1U,
    LOGCFG_LOG_MODE_DLT = 1U << 2U,
    LOGCFG_LOG_MODE_REMOTE = 1U << 3
};

/// @brief Parse LOG.ecucfgdsl log mode int
/// @details
///
/// Converts the LOG.ecucfgdsl int (custom enum not supported)
/// to a LogMode.
/// vrte-adaptive-contributions:/ecucfgdsl/dsls/LOG.ecucfgdsl
ara::log::LogMode ParseFlatcfgLogMode(std::int32_t mode_int);

/// @class LogChannelConfigFlatcfg
/// @brief Presents the LOG model from flatcfg
/// @details
///
/// Transforms the data received from the flatcfg into results
/// to be used by the LogManager.
/// Tightly coupled with the LogConfigFlatcfg.

template <typename LogConfig>
class LogChannelConfigFlatcfg : public ILogChannelConfig {
   public:
    /// @brief Initialize channel config adaptor
    /// @details
    ///
    /// Setup links to config and parent.
    LogChannelConfigFlatcfg(const LogConfig &parent, const LOGFlatBuffer::DltSinkUser &cfg)
        : parent_{parent}, cfg_{cfg} {
        is_load_success_ = true;
        log_mode_ = ParseFlatcfgLogMode(cfg_.category());
    }

    // const LogConfig *GetLogConfig() const override;

    ara::core::Result<bool> GetNonVerboseMode() const override {
        if (is_load_success_) {
            return cfg_.nonVerboseMode();
        } else {
            return Result<bool>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
        }
    }

    ara::core::Result<std::int32_t> GetSessionId() const override {
        // Not supported
        return Result<std::int32_t>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
    }

    ara::core::Result<ara::core::String> GetContextId() const override {
        if (is_load_success_) {
            return ara::core::String{cfg_.context()->id()->c_str()};
        } else {
            return Result<ara::core::String>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
        }
    }

    ara::core::Result<ara::log::LogLevel> GetDefaultLogLevel() const override {
        if (is_load_success_) {
            return ParseFlatcfgLogLevel(cfg_.defaultLogLevel());
        } else {
            return Result<LogLevel>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
        }
    }

    ara::core::Result<ara::core::String> GetContextDescription() const override {
        if (is_load_success_) {
            return ara::core::String{cfg_.context()->description()->c_str()};
        } else {
            return Result<ara::core::String>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
        }
    }

    ara::core::Result<ara::log::LogMode> GetLogMode() const override {
        if (is_load_success_) {
            return log_mode_;
        } else {
            return Result<LogMode>::FromError(MakeErrorCode(CoreErrc::kInvalidArgument, 0));
        }
    }

   private:
    /// LogMode that merges all DLT-SINKS for this channel
    ara::log::LogMode log_mode_;

    /// Global flatcfg adaptor
    const LogConfig &parent_;
    /// Set if no errors occured during load
    bool is_load_success_ = false;
    /// Entry point for all sink config values
    const LOGFlatBuffer::DltSinkUser &cfg_;
};

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_CHANNEL_CONFIG_FLATCFG_H_
