//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2021-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef BOSCH_VRTE_LOG_I_LOG_CHANNEL_MOCK_H_
#define BOSCH_VRTE_LOG_I_LOG_CHANNEL_MOCK_H_

#include <gmock/gmock.h>

#include <memory>
#include <string>

#include "ara/log/common.h"
#include "ara/log/log_stream.h"
#include "i_log_channel.h"

namespace bosch {
namespace vrte {
namespace log {

class LogChannelMock : public ILogChannel {
   public:
    MOCK_CONST_METHOD1(IsEnabled, bool(ara::log::LogLevel));
    MOCK_METHOD1(Log, ara::log::LogStream(ara::log::LogLevel));

    MOCK_METHOD1(Register, void(ILogSink *sink));
    MOCK_METHOD0(unregisterBackends, void());
    MOCK_METHOD0(unregisterFromDlt, void());

    MOCK_CONST_METHOD0(GetId, ara::core::StringView());
    MOCK_CONST_METHOD0(GetDesc, ara::core::StringView());
    MOCK_METHOD0(GetContext, void *());
    MOCK_METHOD0(GetLogger, ILogger &());

    MOCK_CONST_METHOD0(GetOffset, std::int32_t());
    MOCK_METHOD1(SetOffset, void(std::int32_t));

    MOCK_METHOD0(GetConsoleLogLevel, ara::log::LogLevel());
    MOCK_METHOD1(SetConsoleLogLevel, void(ara::log::LogLevel));

    MOCK_METHOD0(GetRemoteLogLevel, ara::log::LogLevel());
    MOCK_METHOD1(SetRemoteLogLevel, void(ara::log::LogLevel));

    MOCK_METHOD0(GetFileLogLevel, ara::log::LogLevel());
    MOCK_METHOD1(SetFileLogLevel, void(ara::log::LogLevel));

    MOCK_METHOD0(ReserveMcnt, std::uint8_t());

    MOCK_CONST_METHOD0(GetSink, std::shared_ptr<ILogSink>());
    MOCK_METHOD1(setSink, void(std::shared_ptr<ILogSink>));

    MOCK_METHOD0(IsRegistered, bool());
    MOCK_METHOD1(SetRegistered, void(bool));
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_I_LOG_CHANNEL_MOCK_H_
