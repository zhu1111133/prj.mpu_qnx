//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// (c) [2022-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================
//
/// @file     remote_sink.cpp
/// @brief    Forwards log messages to DLT daemon
//===============================================================================================

#include "ipc/remote_sink.h"

#include <arpa/inet.h>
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
    if (!transport_ || !transport_->ConnectIPC(keep_running_, wait_time_)) {
        return false;
    }

    return true;
}

static std::uint32_t Tp_to_tsmp(std::chrono::steady_clock::time_point tp) {
    unsigned long tmp_val{
        static_cast<unsigned long>(time_point_cast<microseconds>(tp).time_since_epoch().count() / 100)};
    // coverity[autosar_cpp14_a4_7_1_violation] The lower 32 bits of the 64 bits are intentionally extracted. No data loss due to data conversion.
    std::uint32_t ret_val = static_cast<std::uint32_t>(std::numeric_limits<std::uint32_t>::max() & tmp_val);
    return ret_val;
}

RemoteSink::RemoteSink(ara::core::String prefix_addr, ara::core::String apid)
    : ILogSink(),
      prefix_addr_{prefix_addr},
      apid_{apid},
      adesc_{},
      keep_running_{},
      wait_time_{fifo_wait_millisec_},
      transport_{} {
}

RemoteSink::~RemoteSink() {
    if (is_registered_) {
        UnregisterApp(getpid());
    }

    keep_running_ = nullptr;
}
void RemoteSink::SetRunningStatus(std::atomic_bool *status) {
    keep_running_ = status;
}

void RemoteSink::SetApid(ara::core::StringView apid, ara::core::StringView adesc) {
    /* AZB #53249 - apid_ is default initialized to "DUMY", so when apid < 4 bytes,
     * the remaining characters of apid_ do not get reset. Eg: apid = EXM & after the
     * call to SetCharArr(), apid_ = EXMY. To fix this, we clear the string BUT this
     * is not sufficient since we manipulate the underlying char buffer of apid_ via
     * the operator[] in our call to SetCharArr(). This does not set the length of
     * apid_ back to apid.length() after the clear(), because we directly manipulate
     * its underlying char buffer in a C-style manner to be byte-by-byte compatible
     * with the DLT protocol. Hence, we do an explicit resize of apid_ to set length
     * back to at least apid.length() or at maximum DLT_ID_SIZE, as the case may be.
     */
    if (!apid_.empty()) {
        apid_.clear();
        apid_.resize(std::min(static_cast<size_t>(apid.length()), U32(DLT_ID_SIZE)));
    }

    // Set the Application ID by character-wise copy from String object, based on size (0 < size <= 4)
    SetCharArr(&apid_[0U], apid, "APP ID");

    // Copy the Application Description string as-is
    adesc_ = adesc;
}

void SetCharArr(char *var, ara::core::StringView value, const ara::core::String &varName) {
#ifdef DEBUG_REMOTE_SINK
    if (value.size() > U32(DLT_ID_SIZE)) {
        WARN_LOG(varName << " (" << value.data() << "): is bigger than the default DLT ID size: " << DLT_ID_SIZE
                         << " - it will be truncated!");
    }
#else
    (void)varName;
#endif
    std::memcpy(var, value.data(), std::min(static_cast<size_t>(value.length()), U32(DLT_ID_SIZE)));
}

bool RemoteSink::Send(char *data, const size_t len, ara::core::StringView msg) const {
    if (data == nullptr) {
        ERROR_LOG("Sent data is nullptr!");
        return false;
    }
    return SendAll(data, len, 0, 0U, msg);
}
// RULECHECKER_comment(1, 1, check_max_parameters, "It's intentional because modifying all callers to reduce the number of parameters would increase the amount of duplicate code and worsen readability.", true)
bool RemoteSink::SendAll(char *data1, const size_t len1, char *data2, const size_t len2,
                         ara::core::StringView msg) const {
    /* RULECHECKER_comment(1, 1, check_union_object, "struct iovec is posix interface. It must be used. ", true) */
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
    if (!ConnectIPC()) {
        return false;
    }

    // Initialize DLTRegisterApplication control struct and set DLT header parameters
    RegisterAppMsg pkt{};
    std::memcpy(pkt.header.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt.header.message = static_cast<uint32_t>(DLT_USER_MESSAGE_REGISTER_APPLICATION);

    // Set DLTRegisterApplication control struct parameters
    SetCharArr(pkt.regAppMsg.apid, apid_, "APP ID");
    pkt.regAppMsg.pid = pid;
    std::uint64_t tmp_size{description.size()};
    if (tmp_size > kMaxAppCtxDescriptionLength) {
        pkt.regAppMsg.description_length = kMaxAppCtxDescriptionLength;
        tmp_size = kMaxAppCtxDescriptionLength;
    } else {
        pkt.regAppMsg.description_length = static_cast<std::uint32_t>(tmp_size);
    }

    char description_data[kMaxAppCtxDescriptionLength + 1U];  // +1 for "null termination".
    (void)std::memset(description_data, 0, tmp_size + 1U);    // +1 for "null termination".
    std::memcpy(description_data, description.data(), tmp_size);

    // clang-format off
    // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "Intentionally use reinterpret_cast to reduce c-style-cast and processing complexity", true)
    is_registered_ = SendAll(reinterpret_cast<char *>(&pkt), sizeof(pkt), description_data, tmp_size, StringView("RegisterApp"));
    // clang-format on

    return is_registered_;
}

void RemoteSink::UnregisterApp(const pid_t pid) {
    if (!ConnectIPC()) {
        return;
    }

    // Initialize DLTUnregisterApplication control struct and set DLT header parameters
    UnregisterAppMsg pkt{};
    std::memcpy(pkt.header.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt.header.message = static_cast<uint32_t>(DLT_USER_MESSAGE_UNREGISTER_APPLICATION);

    // Set DLTUnregisterApplication control struct parameters
    SetCharArr(pkt.unregAppMsg.apid, apid_, "APP ID");
    pkt.unregAppMsg.pid = pid;

    // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "Intentionally use reinterpret_cast to reduce c-style-cast and processing complexity", true)
    auto unregister_success = Send(reinterpret_cast<char *>(&pkt), sizeof(pkt), StringView("UnregisterApp"));
    if (!unregister_success) {
        INFO_LOG("Failed to unregister User Process with PID = " << pid << " and App ID = " << apid_ << " with DLT!");
    }
}

ara::core::Result<std::int32_t> RemoteSink::RegisterContext(const ara::core::StringView ctid,
                                                            const ara::log::LogLevel lvl,
                                                            const ara::core::StringView description) {
    if (!ConnectIPC()) {
        ERROR_LOG("IPC connection between ara-log library and DLT Daemon failed!");
        return ara::core::Result<int32_t>::FromError(fifo_errc::connect_ipc_failed);
    }

    if (!is_registered_) {
        auto register_success = RegisterApp(getpid(), adesc_.data());
        if (!register_success) {
            ERROR_LOG("Failed to register User Process with PID = " << getpid() << " with DLT!");
            return ara::core::Result<int32_t>::FromError(fifo_errc::register_app_failed);
        }
    }

    // Initialize DLTRegisterContext control struct and set DLT header parameters
    RegisterCtxMsg pkt{};
    std::memcpy(&pkt.header.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt.header.message = static_cast<uint32_t>(DLT_USER_MESSAGE_REGISTER_CONTEXT);

    // Set DLTRegisterContext control struct parameters
    SetCharArr(pkt.regCtxMsg.apid, apid_, "APP ID");
    SetCharArr(pkt.regCtxMsg.ctid, ctid, "CTX ID");

    pkt.regCtxMsg.pid = getpid();
    std::int32_t num = GetUniqueOffset();
    pkt.regCtxMsg.log_level_pos = num;

    pkt.regCtxMsg.log_level = static_cast<std::int8_t>(lvl);
    pkt.regCtxMsg.trace_status = 0;
    std::uint64_t description_length{description.size()};
    if (kMaxAppCtxDescriptionLength < description_length) {
        pkt.regCtxMsg.description_length = kMaxAppCtxDescriptionLength;
        description_length = kMaxAppCtxDescriptionLength;
    } else {
        pkt.regCtxMsg.description_length = static_cast<std::uint32_t>(description_length);
    }

    char description_data[kMaxAppCtxDescriptionLength + 1U];          // +1 for "null termination".
    (void)std::memset(description_data, 0, description_length + 1U);  // +1 for "null termination".
    std::memcpy(description_data, description.data(), description_length);

    // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "Intentionally use reinterpret_cast to reduce c-style-cast and processing complexity", true)
    auto ret = SendAll(reinterpret_cast<char *>(&pkt), sizeof(pkt), description_data, description_length,
                       StringView("RegisterContext"));

    if (!ret) {
        ERROR_LOG("Failed to register Context ID = " << ctid << " with DLT!");
        return ara::core::Result<int32_t>::FromError(fifo_errc::register_context_failed);
    }
    return ara::core::Result<int32_t>::FromValue(num);
}

void RemoteSink::UnregisterContext(const ara::core::StringView ctid, const pid_t pid) {
    if (!ConnectIPC()) {
        ERROR_LOG("IPC connection between ara-log library and DLT Daemon failed!");
        return;
    }

    // Initialize DLTUnregisterContext control struct and set DLT header parameters
    UnregisterCtxMsg pkt{};
    std::memcpy(&pkt.header.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt.header.message = static_cast<uint32_t>(DLT_USER_MESSAGE_UNREGISTER_CONTEXT);

    // Set DLTUnregisterContext control struct parameters
    SetCharArr(pkt.unregCtxMsg.apid, apid_, "APP ID");
    SetCharArr(pkt.unregCtxMsg.ctid, ctid, "CTX ID");
    pkt.unregCtxMsg.pid = pid;

    // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "Intentionally use reinterpret_cast to reduce c-style-cast and processing complexity", true)
    auto unregister_success = Send(reinterpret_cast<char *>(&pkt), sizeof(pkt), StringView("UnregisterContext"));
    if (!unregister_success) {
        INFO_LOG("Failed to unregister context " << ctid << " in backend.");
    }
}

void RemoteSink::SendLLTS(const ara::log::LogLevel lvl, const std::uint8_t ts) {
    if (!ConnectIPC()) {
        ERROR_LOG("IPC connection between ara-log library and DLT Daemon failed!");
        return;
    }

    // Initialize DLTRegisterAppLogLevelTraceStatus control struct and set DLT header parameters
    LltsMsg pkt{};
    std::memcpy(&pkt.header.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt.header.message = static_cast<uint32_t>(DLT_USER_MESSAGE_APP_LL_TS);

    // Set DLTRegisterAppLogLevelTraceStatus control struct parameters
    SetCharArr(pkt.lltsMsg.apid, apid_, "APP ID");
    pkt.lltsMsg.log_level = static_cast<uint8_t>(lvl);
    pkt.lltsMsg.trace_status = ts;

    // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "Intentionally use reinterpret_cast to reduce c-style-cast and processing complexity", true)
    auto send_success = Send(reinterpret_cast<char *>(&pkt), sizeof(pkt), StringView("SendLLTS"));
    if (!send_success) {
        INFO_LOG("Failed to send loglevel and trace status to DLT Daemon.");
    }
}
// RULECHECKER_comment(1, 1, check_max_parameters, "It's intentional because reducing the number of parameters hides the data that is actually needed.", true)
void RemoteSink::SendLog(const std::uint8_t mcnt, const std::uint32_t tmsp, const std::uint8_t lvl,
                         const std::uint32_t seid, const std::uint8_t noar, const char ctid[DLT_ID_SIZE],
                         const char *payload, const size_t payload_len) {
    if (!ConnectIPC()) {
        ERROR_LOG("IPC connection between ara-log library and DLT Daemon failed!");
        return;
    }

    // Initialize DLTLogMessage structure and set DLT UserHeader parameters
    LogsMsg pkt{};
    std::memcpy(&pkt.usrHeader.pattern, dltHeaderPattern, U32(DLT_ID_SIZE));
    pkt.usrHeader.message = static_cast<uint32_t>(DLT_USER_MESSAGE_LOG);

    // Set DLT StandardHeader parameters
    pkt.stdHeader.htyp = static_cast<std::uint8_t>(0x3d);
    pkt.stdHeader.mcnt = mcnt;

    // Calculate length of the overall message (header + payload)
    std::uint64_t tmp_len{((sizeof(pkt) - 8U) + payload_len)};
    if (tmp_len > std::numeric_limits<std::uint16_t>::max()) {
        pkt.stdHeader.len =
            std::numeric_limits<std::uint16_t>::max();  // host to network order swap of 16 binary 1s = itself
    } else {
        // clang-format off
        // RULECHECKER_comment(3, 1, check_underlying_signedness_conversion, "This warning comes from a POSIX system API.", true)
        // clang-format on
        // RULECHECKER_comment(1, 1, check_c_style_cast, "The POSIX API requires using a C-style cast.", true)
        pkt.stdHeader.len = htons(static_cast<std::uint16_t>(tmp_len));
    }

    // Set DLT ExtendedHeader parameters
    SetCharArr(pkt.exStdHeader.ecu, "ECU1", "ECU ID");
    pkt.exStdHeader.seid = seid;

    // clang-format off
    // RULECHECKER_comment(3, 1, check_underlying_signedness_conversion, "This warning comes from a POSIX system API.", true)
    // clang-format on
    // RULECHECKER_comment(1, 1, check_c_style_cast, "The POSIX API requires using a C-style cast.", true)
    pkt.exStdHeader.tmsp = htonl(tmsp);

    std::uint8_t verb = 1U;
    std::uint8_t mtin = static_cast<std::uint8_t>(lvl);
    std::uint8_t mstp = 0U;
    pkt.exHeader.msin =
        static_cast<std::uint8_t>(static_cast<std::uint8_t>(mtin << U16(DLT_ID_SIZE)) | static_cast<std::uint8_t>(mstp << 1U) | verb);
    pkt.exHeader.noar = noar;
    SetCharArr(pkt.exHeader.apid, apid_, "APP ID");
    SetCharArr(pkt.exHeader.ctid, &ctid[0], "CTX ID");

    std::size_t truncated_payload_length{payload_len};
    if (payload_len > ara::log::kLogBufMaxMsgSize) {
        truncated_payload_length = ara::log::kLogBufMaxMsgSize;
    }

    char payload_data[ara::log::kLogBufMaxMsgSize + 1U];                // +1 for "null termination".
    (void)std::memset(payload_data, 0, truncated_payload_length + 1U);  // +1 for "null termination".
    std::memcpy(payload_data, payload, truncated_payload_length);

    // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "Intentionally use reinterpret_cast to reduce c-style-cast and processing complexity", true)
    auto send_success = SendAll(reinterpret_cast<char *>(&pkt), sizeof(pkt), payload_data, truncated_payload_length,
                                StringView("SendLog"));

    if (!send_success) {
        INFO_LOG("Failed to send log message to DLT Daemon.");
    }
}

void RemoteSink::SendMessage(const LogMessageData &msg) noexcept {
    bool msg_disabled_remote =
        (static_cast<std::uint8_t>(msg.log_level_) > static_cast<std::uint8_t>(msg.logger_->GetRemoteLogLevel()));
    bool msg_disabled_file =
        (static_cast<std::uint8_t>(msg.log_level_) > static_cast<std::uint8_t>(msg.logger_->GetFileLogLevel()));

    if (msg_disabled_remote && msg_disabled_file) {
#ifdef DEBUG_REMOTE_SINK
        DEBUG_LOG("No messages sent to DLT Daemon, because the Remote and File sink loglevels are set to kOff.");
#endif
        return;
    }

    Register(msg.logger_);

    std::uint32_t tmsp = Tp_to_tsmp(msg.steady_time_);
    std::uint32_t seid = static_cast<std::uint32_t>((getpid()));
    std::uint8_t noar = msg.args_num_;
    auto lvl = msg.log_level_;

    SendLog(msg.mcnt_, tmsp, lvl, seid, noar, msg.logger_->GetId().data(), msg.buffer_, msg.buf_size_);
}

void RemoteSink::SetLogMsgTransport(std::shared_ptr<dlt::ILogTransportLogMsg> transport) {
    transport_ = transport;
}

void RemoteSink::Register(ILogChannel *logger) {
    if (logger == nullptr) {
        ERROR_LOG("Passed logger pointer is nullptr!");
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
