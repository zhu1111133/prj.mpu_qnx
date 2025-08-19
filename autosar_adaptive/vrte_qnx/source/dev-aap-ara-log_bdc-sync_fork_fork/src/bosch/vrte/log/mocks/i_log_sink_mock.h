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
#ifndef BOSCH_VRTE_LOG_I_LOG_SINK_MOCK_H_
#define BOSCH_VRTE_LOG_I_LOG_SINK_MOCK_H_

#include <gmock/gmock.h>

#include "./i_log_sink.h"

namespace bosch {
namespace vrte {
namespace log {

struct LogMessageData;
class LogSinkMock : public ILogSink {
   public:
    MOCK_METHOD1(SendMessage, void(const LogMessageData &log_message));
    MOCK_METHOD1(SetRunningStatus, void(std::atomic_bool *status));
    MOCK_METHOD1(SetApid, void(ara::core::StringView apid));
    MOCK_METHOD2(RegisterApp, bool(const pid_t pid, const ara::core::StringView description));
    MOCK_METHOD1(UnregisterApp, void(const pid_t pid));
    MOCK_METHOD3(RegisterContext, ara::core::Result<int32_t>(const ara::core::StringView ctid, const ara::log::LogLevel lvl,
                                               const ara::core::StringView description));
    MOCK_METHOD2(UnregisterContext, void(const ara::core::StringView ctid, const pid_t pid));
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_I_LOG_SINK_MOCK_H_
