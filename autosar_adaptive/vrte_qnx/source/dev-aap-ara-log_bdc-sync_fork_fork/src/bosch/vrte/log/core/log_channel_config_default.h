//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// © [2021-2024] by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     log_channel_config_default.h
/// @brief    LogChannelConfigDefault class
//=============================================================================
#ifndef BOSCH_VRTE_LOG_CORE_LOG_CHANNEL_CONFIG_DEFAULT_H_
#define BOSCH_VRTE_LOG_CORE_LOG_CHANNEL_CONFIG_DEFAULT_H_

#include "ara/core/string.h"
#include "core/config.h"
#include "core/i_log_channel_config.h"

namespace bosch {
namespace vrte {
namespace log {

/// @class LogChannelConfigDefault
/// @brief Returns the default values from core/config.h
template <typename LogConfig>
class LogChannelConfigDefault final : public ILogChannelConfig {
   public:
    explicit LogChannelConfigDefault(const LogConfig *parent) : ILogChannelConfig(), parent_{parent} {
    }

    ara::core::Result<bool> GetNonVerboseMode() const override {
        return kLogDefaultChannelNonVerboseMode;
    }

    ara::core::Result<int32_t> GetSessionId() const override {
        return kLogDefaultChannelSessionId;
    };

    ara::core::Result<ara::log::LogLevel> GetDefaultLogLevel() const override {
        return kLogDefaultChannelLogLevel;
    }

    ara::core::Result<ara::core::StringView> GetContextId() const override {
        return kLogDefaultChannelContextId;
    }

    ara::core::Result<ara::core::StringView> GetContextDescription() const override {
        return kLogDefaultChannelContextDescription;
    }

    ara::core::Result<ara::log::LogMode> GetLogMode() const override {
        return kLogDefaultChannelLogMode;
    }

   private:
    const LogConfig *parent_;
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_CHANNEL_CONFIG_DEFAULT_H_
