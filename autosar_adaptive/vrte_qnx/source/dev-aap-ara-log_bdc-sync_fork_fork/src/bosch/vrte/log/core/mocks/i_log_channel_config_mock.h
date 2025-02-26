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
/// @file     i_log_config_mock.h
/// @brief    Log Config Mock
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_I_LOG_CHANNEL_CONFIG_MOCK_H_
#define BOSCH_VRTE_LOG_CORE_I_LOG_CHANNEL_CONFIG_MOCK_H_

#include <gmock/gmock.h>

#include <memory>

#include "core/i_log_channel_config.h"

namespace bosch {
namespace vrte {
namespace log {

/// @class LogChannelConfigMock
/// @brief Mocks ILogChannelConfig
class LogChannelConfigMock : public ILogChannelConfig {
   public:

    MOCK_CONST_METHOD0(GetNonVerboseMode, ara::core::Result<bool>());
    MOCK_CONST_METHOD0(GetContextId, ara::core::Result<ara::core::StringView>());
    MOCK_CONST_METHOD0(GetSessionId, ara::core::Result<int32_t>());

    MOCK_CONST_METHOD0(GetDefaultLogLevel, ara::core::Result<ara::log::LogLevel>());
    MOCK_CONST_METHOD0(GetContextDescription, ara::core::Result<ara::core::StringView>());
    MOCK_CONST_METHOD0(GetLogMode, ara::core::Result<ara::log::LogMode>());
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_I_LOG_CHANNEL_CONFIG_MOCK_H_
