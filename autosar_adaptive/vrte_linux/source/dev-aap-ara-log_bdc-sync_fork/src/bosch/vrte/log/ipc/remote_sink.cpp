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
//
/// @file     remote_sink.cpp
/// @brief    Forwards log messages to DLT daemon
//=====================================================================================

#include "ipc/remote_sink.h"

#include <arpa/inet.h>
#include <dlt/dlt.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/un.h>

#include <cassert>
#include <string>
#include <thread>
#include <utility>

#include "core/config.h"
#include "core/internal_log.h"
#include "core/log_manager.h"
#include "dlt/dlt_msg_hdr.h"

using std::chrono::microseconds;
using std::chrono::steady_clock;
using std::chrono::time_point_cast;

using namespace bosch::vrte::log::dlt;

namespace bosch {
namespace vrte {
namespace log {
namespace ipc {

bool RemoteSink::ConnectIPC() {
    if (!transport_ || !transport_->ConnectIPC(keepRunning_, wait_time_)) {
        return false;
    }

    return true;
}

static std::uint32_t Tp_to_tsmp(std::chrono::steady_clock::time_point tp) {
    return static_cast<std::uint32_t>(time_point_cast<microseconds>(tp).time_since_epoch().count() / 100);
}

RemoteSink::RemoteSink(ara::core::String prefix_addr, ara::core::String apid)
    : prefix_addr_{prefix_addr}, apid_{apid}, wait_time_{fifo_wait_millisec_} {
}

RemoteSink::~RemoteSink() {
    if (is_registered_) {
        UnregisterApp(getpid());
    }

    keepRunning_ = nullptr;
}
void RemoteSink::SetRunningStatus(volatile bool *status) {
    keepRunning_ = status;
}

void RemoteSink::SetApid(ara::core::String apid, ara::core::String adesc) {
    char apid_c[DLT_ID_SIZE];
    SetCharArr(apid_c, apid, "apid");
    apid_ = apid_c;
    adesc_ = adesc;
}

void SetCharArr(char *var, ara::core::StringView value, ara::core::String varName) {
#ifdef DEBUG_REMOTE_SINK
    if (value.size() > DLT_ID_SIZE) {
        std::stringstream ss;
        ss << varName << " (" << value.data() << "): is bigger than default dlt id size: " << DLT_ID_SIZE
           << ", it will be truncated";
        WARN_LOG(ss.str());
    }
#else
    (void)varName;
#endif
    (void)memcpy(var, value.data(),  U32(DLT_ID_SIZE));
}

bool RemoteSink::Send(const char *data, const size_t len, ara::core::StringView msg) const {
    if (data == nullptr) {
        std::stringstream ss;
        ss << "data is nullptr!";
        ERROR_LOG(ss.str());
        return false;
    }
    return SendAll(const_cast<char *>(data), len, 0, 0U, msg);
}

bool RemoteSink::SendAll(char *data1, const size_t len1, char *data2, const size_t len2,
                         ara::core::StringView msg) const {
    struct iovec iov[2];
    iov[0].iov_base = static_cast<void *>(data1);
    iov[0].iov_len = len1;
    iov[1].iov_base = static_cast<void *>(data2);
    iov[1].iov_len = len2;

    bool ret = false;
    if (transport_) {
        ret = transport_->Write(iov, msg);
    }

    return ret;
}

bool RemoteSink::RegisterApp(const pid_t pid, const ara::core::StringView description) {
    // If IPC FIFO is connected, then Msg will still be sent
    if (!ConnectIPC()) {
        return false;
    }

    RegisterAppMsg pkt;
    (void)memcpy(pkt.header.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt.header.message = U32(DLT_USER_MESSAGE_REGISTER_APPLICATION);
    (void)memcpy(pkt.regAppMsg.apid, apid_.data(), U32(DLT_ID_SIZE));
    pkt.regAppMsg.pid = pid;
    pkt.regAppMsg.description_length = static_cast<std::uint32_t>(description.size());

    is_registered_ = SendAll(reinterpret_cast<char *>(&pkt), sizeof(pkt), const_cast<char *>(description.data()),
                       description.size(), StringView("RegisterApp"));

    return is_registered_;
}

void RemoteSink::UnregisterApp(const pid_t pid) {
    // If IPC FIFO is connected, then Msg will still be sent
    if (!ConnectIPC()) {
        return;
    }
    UnregisterAppMsg pkt;
    (void)memcpy(pkt.header.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt.header.message = U32(DLT_USER_MESSAGE_UNREGISTER_APPLICATION);
    (void)memcpy(pkt.unregAppMsg.apid, apid_.data(), U32(DLT_ID_SIZE));
    pkt.unregAppMsg.pid = pid;

    auto unregister_success = Send(reinterpret_cast<char *>(&pkt), sizeof(pkt), StringView("UnregisterApp"));
    if (!unregister_success) {
        INFO_LOG("Failed to unregister application.");
    }
}

ara::core::Result<std::int32_t> RemoteSink::RegisterContext(const ara::core::StringView ctid, const ara::log::LogLevel lvl,
                                         const ara::core::StringView description) {
    // If IPC FIFO is connected, then Msg will still be sent
    if (!ConnectIPC()) {
        return ara::core::Result<int32_t>::FromError(fifo_errc::connect_ipc_failed);
    }

    if (!is_registered_) {
        auto register_success = RegisterApp(getpid(), adesc_.data());
        if (!register_success) {
            return ara::core::Result<int32_t>::FromError(fifo_errc::register_app_failed);
        }
    }

    std::int32_t num = GetUniqueOffset();
    auto pid = getpid();

    RegisterCtxMsg pkt;
    (void)memcpy(&pkt.header.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt.header.message = U32(DLT_USER_MESSAGE_REGISTER_CONTEXT);
    (void)memcpy(&pkt.regCtxMsg.apid, apid_.data(), U32(DLT_ID_SIZE));
    SetCharArr(pkt.regCtxMsg.ctid, ctid, ara::core::String("Ctxid"));
    pkt.regCtxMsg.pid = pid;
    pkt.regCtxMsg.log_level_pos = num;
    pkt.regCtxMsg.log_level = static_cast<std::int8_t>(lvl);
    pkt.regCtxMsg.trace_status = 0;
    pkt.regCtxMsg.description_length = static_cast<std::uint32_t>(description.size());

    auto ret = SendAll(reinterpret_cast<char *>(&pkt), sizeof(pkt), const_cast<char *>(description.data()),
                       description.size(), StringView("RegisterContext"));

    return ret ? ara::core::Result<int32_t>::FromValue(num) : ara::core::Result<int32_t>::FromError(fifo_errc::register_context_failed);
}

void RemoteSink::UnregisterContext(const ara::core::String &ctid, const pid_t pid) {
    // If IPC FIFO is connected, then Msg will still be sent
    if (!ConnectIPC()) {
        return;
    }
    UnregisterCtxMsg pkt;
    (void)memcpy(&pkt.header.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt.header.message = U32(DLT_USER_MESSAGE_UNREGISTER_CONTEXT);
    (void)memcpy(&pkt.unregCtxMsg.apid, apid_.data(), U32(DLT_ID_SIZE));
    (void)memcpy(&pkt.unregCtxMsg.ctid, ctid.data(), U32(DLT_ID_SIZE));
    pkt.unregCtxMsg.pid = pid;

    auto unregister_success = Send(reinterpret_cast<char *>(&pkt), sizeof(pkt), StringView("UnregisterContext"));
    if (!unregister_success) {
        INFO_LOG(ara::core::String("Failed to unregister context " + ctid + " in backend.").data());
    }
}

void RemoteSink::SendLLTS(const ara::log::LogLevel lvl, const std::uint8_t ts) {
    // If IPC FIFO is connected, then Msg will still be sent
    if (!ConnectIPC()) {
        return;
    }
    LltsMsg pkt;
    (void)memcpy(&pkt.header.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt.header.message = U32(DLT_USER_MESSAGE_APP_LL_TS);
    (void)memcpy(&pkt.lltsMsg.apid, apid_.data(), U32(DLT_ID_SIZE));
    pkt.lltsMsg.log_level = static_cast<uint8_t>(lvl);
    pkt.lltsMsg.trace_status = ts;

    auto send_success = Send(reinterpret_cast<char *>(&pkt), sizeof(pkt), StringView("SendLLTS"));
    if (!send_success) {
        INFO_LOG("Failed to send log level and trace status to backend");
    }
}

void RemoteSink::SendLog(const std::uint8_t mcnt, const std::uint32_t tmsp, const std::uint8_t lvl,
                         const std::uint32_t seid, const std::uint8_t noar, const char ctid[DLT_ID_SIZE],
                         const char *payload, const size_t payload_len) {
    // If IPC FIFO is connected, then Msg will still be sent
    if (!ConnectIPC()) {
        return;
    }
    LogsMsg pkt;
    (void)memcpy(&pkt.usrHeader.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt.usrHeader.message = U32(DLT_USER_MESSAGE_LOG);
    pkt.stdHeader.htyp = static_cast<std::uint8_t>(0x3d);
    pkt.stdHeader.mcnt = mcnt;
    std::uint16_t tmp =
        static_cast<std::uint16_t>(static_cast<std::uint32_t>(sizeof(pkt) - 8U) +
                                   static_cast<std::uint32_t>(payload_len));  // TODO: AZB xxx: refactor this function

    pkt.stdHeader.len = htons(tmp);

    SetCharArr(pkt.exStdHeader.ecu, "ECU1", ara::core::String("Ecu"));
    pkt.exStdHeader.seid = seid;

    pkt.exStdHeader.tmsp = htonl(tmsp);

    std::uint8_t verb = 1U;
    std::uint8_t mtin = static_cast<std::uint8_t>(lvl);
    std::uint8_t mstp = 0U;
    pkt.exHeader.msin = static_cast<std::uint8_t>(mtin << U16(DLT_ID_SIZE)) | static_cast<std::uint8_t>(mstp << 1U) | verb;
    pkt.exHeader.noar = noar;
    SetCharArr(pkt.exHeader.apid, apid_.data(), ara::core::String("Apid"));
    SetCharArr(pkt.exHeader.ctid, &ctid[0], ara::core::String("Ctid"));

    auto send_success = SendAll(reinterpret_cast<char *>(&pkt), sizeof(pkt), const_cast<char *>(payload), payload_len, StringView("SendLog"));
    if (!send_success) {
        INFO_LOG("Failed to send log to backend.");
    }
}

void RemoteSink::SendMessage(const LogMessageData &msg) noexcept {
    bool msg_disabled_remote =
        (static_cast<std::uint8_t>(msg.logLevel) > static_cast<std::uint8_t>(msg.logger->GetRemoteLogLevel()));
    bool msg_disabled_file =
        (static_cast<std::uint8_t>(msg.logLevel) > static_cast<std::uint8_t>(msg.logger->GetFileLogLevel()));

    if (msg_disabled_remote && msg_disabled_file) {
        return;
    }

    Register(msg.logger);

    std::uint32_t tmsp = Tp_to_tsmp(msg.steadyTime);
    std::uint32_t seid = static_cast<std::uint32_t>((getpid()));
    std::uint8_t noar = static_cast<std::uint8_t>(msg.argsNum);
    auto lvl = msg.logLevel;

    SendLog(msg.mcnt, tmsp, lvl, seid, noar, msg.logger->GetId().data(), msg.buffer, msg.bufSize);
}

void RemoteSink::SetLogMsgTransport(std::shared_ptr<dlt::ILogTransportLogMsg> transport) {
    transport_ = transport;
}

void RemoteSink::Register(ILogChannel *logger) {
    if (logger == nullptr) {
        std::stringstream ss;
        ss << "logger is nullptr!";
        ERROR_LOG(ss.str());
        return;
    }
    if (!logger->IsRegistered()) {
        auto offset = RegisterContext(logger->GetId(), logger->GetRemoteLogLevel(), logger->GetDesc());
        if (offset) {
            logger->SetOffset(offset.Value());
            logger->SetRegistered(true);
        } else {
            ERROR_LOG(offset.Error().Message().data());
        }
    }
}

}  // namespace ipc
}  // namespace log
}  // namespace vrte
}  // namespace bosch
