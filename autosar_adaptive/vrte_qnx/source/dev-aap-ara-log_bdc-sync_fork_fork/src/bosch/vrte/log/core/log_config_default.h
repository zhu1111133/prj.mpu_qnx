//=============================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------------------
// © [2021-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================================
//
/// @file     log_config_default.h
/// @brief    LogConfigDefault class
//=============================================================================================
#ifndef BOSCH_VRTE_LOG_CORE_LOG_CONFIG_DEFAULT_H_
#define BOSCH_VRTE_LOG_CORE_LOG_CONFIG_DEFAULT_H_

#include <memory>
#include <unordered_map>

#include "ara/core/string.h"
#include "core/config.h"
#include "core/i_log_config.h"
#include "core/log_channel_config_default.h"

namespace bosch {
namespace vrte {
namespace log {

/// @class LogConfigDefault
/// @brief Configuration interface for default values
/// @details
///
/// This class is used to expose the hard coded default configuration values.
/// It is used as a fallback when manifest values could not be loaded or
/// there are missing, erroneous settings.
class LogConfigDefault : public ILogConfig {
   public:
    LogConfigDefault() : ILogConfig() {
        std::shared_ptr<LogChannelConfigDefault<LogConfigDefault>> log_channel{
            std::make_shared<LogChannelConfigDefault<LogConfigDefault>>(this)};
        (void)all_log_channel_config_.emplace(kLogDefaultChannelLogMode, std::move(log_channel));
    }

    const std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>>& GetAllLogChannelConfig(
        ara::core::StringView context_id) const override {
        (void)context_id;
        return all_log_channel_config_;
    }

    std::shared_ptr<ILogChannelConfig> GetLogChannelConfigWithMode(ara::core::StringView context_id,
                                                                   ara::log::LogMode mode) const override {
        (void)context_id;
        (void)mode;
        return std::make_shared<LogChannelConfigDefault<LogConfigDefault>>(this);
    }

    ara::core::Result<bool> GetDisableLogging() const override {
        return kLogDefaultDisableLogging;
    }

    ara::core::Result<std::uint32_t> GetLibQueueSize() const override {
        return kLogDefaultLibQueueSize;
    }

    ara::core::Result<ara::core::StringView> GetApplicationId() const override {
        return kLogDefaultApplicationId;
    }

    ara::core::Result<ara::core::StringView> GetApplicationDescription() const override {
        return kLogDefaultApplicationDescription;
    }

    bool IsConsoleUsed() const override {
        return 0U != (kLogDefaultChannelLogMode & ara::log::LogMode::kConsole);
    }
    bool IsDLTDUsed() const override {
        return ((kLogDefaultChannelLogMode & ara::log::LogMode::kRemote) ||
                (kLogDefaultChannelLogMode & ara::log::LogMode::kFile));
    }

    bool IsConfigLoaded() const override {
        return false;
    }

   private:
    std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>> all_log_channel_config_{};
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_CONFIG_DEFAULT_H_
