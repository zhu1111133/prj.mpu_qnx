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
/// @file     i_log_config_mock.h
/// @brief    Log Config Mock
//=============================================================================================

#ifndef BOSCH_VRTE_LOG_CORE_I_LOG_CONFIG_MOCK_H_
#define BOSCH_VRTE_LOG_CORE_I_LOG_CONFIG_MOCK_H_

#include <gmock/gmock.h>

#include <memory>
#include <unordered_map>

#include "core/i_log_config.h"
#include "core/matcher_operators.h"
#include "core/mocks/i_log_channel_config_mock.h"

namespace bosch {
namespace vrte {
namespace log {

/// @class LogConfigMock
/// @brief Mocks ILogConfig
class LogConfigMock : public ILogConfig {
   public:
    MOCK_CONST_METHOD1(
        GetAllLogChannelConfig,
        const std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>>&(ara::core::StringView));
    MOCK_CONST_METHOD2(GetLogChannelConfigWithMode,
                       std::shared_ptr<ILogChannelConfig>(ara::core::StringView, ara::log::LogMode));

    MOCK_CONST_METHOD0(GetDisableLogging, ara::core::Result<bool>());
    MOCK_CONST_METHOD0(GetLibQueueSize, ara::core::Result<std::uint32_t>());
    MOCK_CONST_METHOD0(GetApplicationId, ara::core::Result<ara::core::StringView>());
    MOCK_CONST_METHOD0(GetApplicationDescription, ara::core::Result<ara::core::StringView>());
    MOCK_CONST_METHOD0(IsConsoleUsed, bool());
    MOCK_CONST_METHOD0(IsDLTDUsed, bool());
    MOCK_CONST_METHOD0(IsConfigLoaded, bool());
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_I_LOG_CONFIG_MOCK_H_
