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

#ifndef BOSCH_VRTE_LOG_I_LOG_MANAGER_MOCK_H_
#define BOSCH_VRTE_LOG_I_LOG_MANAGER_MOCK_H_

#include <gmock/gmock.h>

#include "i_log_manager.h"

namespace bosch {
namespace vrte {
namespace log {

/// @brief Mock for the ILogManager interface
struct LogManagerMock : ILogManager {
    MOCK_METHOD3(LogLevelChangedCb, void(const char* context_id, std::uint8_t log_level, std::uint8_t trace_status));
    MOCK_METHOD3(LogLevelChange, void(std::int32_t log_level_pos, std::uint8_t log_level, std::uint8_t trace_status));
    MOCK_METHOD1(LogStateChange, void(ara::log::ClientState log_state));
    MOCK_METHOD0(SecondInit, void());
    MOCK_METHOD0(SecondDeinit, void());
    MOCK_METHOD1(SetConnectionStateHandler, void(ara::log::ConnectionStateHandler callback));
    MOCK_METHOD0(FireConnectionStateHandler, void());
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_I_LOG_MANAGER_MOCK_H_
