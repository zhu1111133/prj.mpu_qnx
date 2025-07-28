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
#include "RemoteSinkMock.h"

namespace bosch {
namespace vrte {
namespace log {
namespace ipc {

namespace {
RemoteSinkMock *g_mock_remote_sink = nullptr;
}

RemoteSinkMockWrapper::RemoteSinkMockWrapper() {
    if (g_mock_remote_sink == nullptr) g_mock_remote_sink = new RemoteSinkMock();
}

RemoteSinkMockWrapper::~RemoteSinkMockWrapper() {
    ::testing::Mock::VerifyAndClearExpectations(g_mock_remote_sink);
    delete g_mock_remote_sink;
    g_mock_remote_sink = nullptr;
}

RemoteSinkMock &RemoteSinkMockWrapper::get() {
    return *g_mock_remote_sink;
}

RemoteSink::RemoteSink(ara::core::String /*prefix_addr*/, ara::core::String /*apid = "DUMY"*/) {
}
RemoteSink::~RemoteSink() {
}

void RemoteSink::SendMessage(const LogMessageData &log_message) noexcept {
    g_mock_remote_sink->SendMessage(log_message);
}

bool RemoteSink::SendAll(char *data1, const size_t len1, char *data2, const size_t len2,
                         ara::core::StringView msg) const {
    return g_mock_remote_sink->SendAll(data1, len1, data2, len2, msg);
}

void RemoteSink::SendLog(const std::uint8_t mcnt, const std::uint32_t tmsp, const std::uint8_t lvl,
                         const std::uint32_t seid, const std::uint8_t noar, const char ctid[DLT_ID_SIZE],
                         const char *payload, const size_t payload_len) {
    g_mock_remote_sink->SendLog(mcnt, tmsp, lvl, seid, noar, ctid, payload, payload_len);
}

bool RemoteSink::RegisterApp(const pid_t pid, const ara::core::StringView description) {
    return g_mock_remote_sink->RegisterApp(pid, description);
}

void RemoteSink::UnregisterApp(const pid_t pid) {
    g_mock_remote_sink->UnregisterApp(pid);
}

ara::core::Result<std::int32_t> RemoteSink::RegisterContext(const ara::core::StringView ctid, const ara::log::LogLevel lvl,
                                         const ara::core::StringView description) {
    return g_mock_remote_sink->RegisterContext(ctid, lvl, description);
}

void RemoteSink::UnregisterContext(const ara::core::StringView ctid, const pid_t pid) {
    g_mock_remote_sink->UnregisterContext(ctid, pid);
}

void RemoteSink::SendLLTS(const ara::log::LogLevel lvl, const std::uint8_t ts) {
    g_mock_remote_sink->SendLLTS(lvl, ts);
}

void RemoteSink::SetApid(ara::core::StringView apid, ara::core::StringView adesc) {
    g_mock_remote_sink->SetApid(apid, adesc);
}

void RemoteSink::SetRunningStatus(std::atomic_bool *status) {
    g_mock_remote_sink->SetRunningStatus(status);
}

void RemoteSink::SetLogMsgTransport(std::shared_ptr<dlt::ILogTransportLogMsg> transport) {
    g_mock_remote_sink->SetLogMsgTransport(transport);
}

bool RemoteSink::ConnectIPC() {
    return g_mock_remote_sink->ConnectIPC();
}

}  // namespace ipc
}  // namespace log
}  // namespace vrte
}  // namespace bosch
