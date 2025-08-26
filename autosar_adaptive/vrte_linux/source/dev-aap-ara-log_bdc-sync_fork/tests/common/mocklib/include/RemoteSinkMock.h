//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef REMOTE_SINK_MOCK_H
#define REMOTE_SINK_MOCK_H

#include <gmock/gmock.h>

#include "ara/log/common.h"
#include "dlt/dlt.h"
#include "ipc/remote_sink.h"

namespace bosch {
namespace vrte {
namespace log {
namespace ipc {

class RemoteSinkMock;

class RemoteSinkMockWrapper {
   public:
    RemoteSinkMockWrapper();
    virtual ~RemoteSinkMockWrapper();

    RemoteSinkMock &get();
};

class RemoteSinkMock {
   public:
    MOCK_METHOD1(SendMessage, void(const LogMessageData &log_message));
    MOCK_METHOD8(SendLog, void(const std::uint8_t mcnt, const std::uint32_t tmsp, const std::uint8_t lvl,
                               const std::uint32_t seid, const std::uint8_t noar, const char ctid[DLT_ID_SIZE],
                               const char *payload, const size_t payload_len));
    MOCK_METHOD2(RegisterApp, bool(const pid_t pid, const ara::core::StringView description));
    MOCK_METHOD1(UnregisterApp, void(const pid_t pid));
    MOCK_METHOD3(RegisterContext, std::int32_t(const ara::core::StringView ctid, const ara::log::LogLevel lvl,
                                               const ara::core::StringView description));
    MOCK_METHOD2(UnregisterContext, void(const ara::core::String &ctid, const pid_t pid));
    MOCK_METHOD2(SendLLTS, void(const ara::log::LogLevel lvl, const std::uint8_t ts));
    MOCK_METHOD2(SetApid, void(ara::core::String apid, ara::core::String adesc));
    MOCK_METHOD0(ConnectIPC, bool());
    MOCK_METHOD1(SetRunningStatus, void(volatile bool *status));
    MOCK_METHOD5(SendAll,
                 bool(char *data1, const size_t len1, char *data2, const size_t len2, ara::core::StringView msg));
    MOCK_METHOD1(SetLogMsgTransport, void(std::shared_ptr<dlt::ILogTransportLogMsg> transport));
};

}  // namespace ipc
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // LOGMESSAGE_MOCK_H
