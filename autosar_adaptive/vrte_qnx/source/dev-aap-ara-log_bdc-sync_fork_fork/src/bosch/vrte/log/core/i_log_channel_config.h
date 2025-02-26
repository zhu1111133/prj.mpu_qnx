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
/// @file     i_log_channel_config.h
/// @brief    Configuration interface for log channels
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_I_LOG_CHANNEL_CONFIG_H_
#define BOSCH_VRTE_LOG_CORE_I_LOG_CHANNEL_CONFIG_H_

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/log/common.h"
#include "core/matcher_operators.h"

namespace bosch {
namespace vrte {
namespace log {

/// @class ILogChannelConfig
/// @brief Interface for LogChannelConfigs
class ILogChannelConfig {
   public:
    ILogChannelConfig() = default;
    ILogChannelConfig(ILogChannelConfig const& ) = delete; 
    ILogChannelConfig(ILogChannelConfig&& ) = delete;
    virtual ~ILogChannelConfig() = default;
    ILogChannelConfig& operator=(ILogChannelConfig const& ) = delete; 
    ILogChannelConfig& operator=(ILogChannelConfig&& ) = delete; 
    
    virtual ara::core::Result<bool> GetNonVerboseMode() const = 0;
    virtual ara::core::Result<int32_t> GetSessionId() const = 0;
    virtual ara::core::Result<ara::core::StringView> GetContextId() const = 0;

    virtual ara::core::Result<ara::log::LogLevel> GetDefaultLogLevel() const = 0;
    virtual ara::core::Result<ara::core::StringView> GetContextDescription() const = 0;
    virtual ara::core::Result<ara::log::LogMode> GetLogMode() const = 0;
};
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_I_LOG_CHANNEL_CONFIG_H_
