//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
// © [2021-2023] by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=================================================================================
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
    MOCK_METHOD1(SetRunningStatus, void(volatile bool *status));
    MOCK_METHOD1(SetApid, void(ara::core::String apid));
    MOCK_METHOD2(RegisterApp, bool(const pid_t pid, const ara::core::StringView description));
    MOCK_METHOD1(UnregisterApp, void(const pid_t pid));
    MOCK_METHOD3(RegisterContext, ara::core::Result<int32_t>(const ara::core::StringView ctid, const ara::log::LogLevel lvl,
                                               const ara::core::StringView description));
    MOCK_METHOD2(UnregisterContext, void(const ara::core::String &ctid, const pid_t pid));
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_I_LOG_SINK_MOCK_H_
