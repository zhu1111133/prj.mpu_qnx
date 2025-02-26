//=============================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------------------
// © [2023-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================================
//
/// @file     i_log_config.h
/// @brief    Configuration interface for log
//=============================================================================================

#ifndef BOSCH_VRTE_LOG_CORE_I_LOG_CONFIG_H_
#define BOSCH_VRTE_LOG_CORE_I_LOG_CONFIG_H_

#include <unordered_map>

#include "ara/core/result.h"
#include "core/i_log_channel_config.h"

namespace bosch {
namespace vrte {
namespace log {

/// @class ILogConfig
/// @brief Interface for LogConfigs
class ILogConfig {
   public:
    ILogConfig() = default;
    ILogConfig(ILogConfig const& ) = delete; 
    ILogConfig(ILogConfig&& ) = delete;
    virtual ~ILogConfig() = default;
    ILogConfig& operator=(ILogConfig const&) = delete;
    ILogConfig& operator=(ILogConfig&&) = delete;

    virtual const std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>>& GetAllLogChannelConfig(
        ara::core::StringView context_id) const = 0;
    virtual std::shared_ptr<ILogChannelConfig> GetLogChannelConfigWithMode(ara::core::StringView context_id,
                                                                           ara::log::LogMode mode) const = 0;
    virtual ara::core::Result<bool> GetDisableLogging() const = 0;
    virtual ara::core::Result<std::uint32_t> GetLibQueueSize() const = 0;
    virtual ara::core::Result<ara::core::StringView> GetApplicationId() const = 0;
    virtual ara::core::Result<ara::core::StringView> GetApplicationDescription() const = 0;
    virtual bool IsConsoleUsed() const = 0;
    virtual bool IsDLTDUsed() const = 0;
    virtual bool IsConfigLoaded() const = 0;
};
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_I_LOG_CONFIG_H_
