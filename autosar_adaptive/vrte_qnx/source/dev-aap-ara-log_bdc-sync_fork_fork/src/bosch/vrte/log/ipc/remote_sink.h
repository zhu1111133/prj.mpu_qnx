//=============================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------------------
// © [2022-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================================
//
/// @file     remote_sink.h
/// @brief    Forwards log messages to DLT Daemon
//=============================================================================================
#ifndef BOSCH_VRTE_LOG_IPC_REMOTE_SINK_H_
#define BOSCH_VRTE_LOG_IPC_REMOTE_SINK_H_

#include <ara/core/string_view.h>

#include <memory>
#include <string>
#include <vector>

#include "core/ring_buffer.h"
#include "i_log_channel.h"
#include "i_log_sink.h"
#include "core/config.h"

namespace bosch {
namespace vrte {
namespace log {
namespace ipc {

/// @brief default header of dlt message
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #57933: The value assigned to this variable is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused.
const char dltHeaderPattern[] = "DUH\x01";
const std::uint8_t kMaxAppCtxDescriptionLength = 0xFFU;

/// @brief LogSink that send messages to an DLT library
class RemoteSink final : public ILogSink {
   public:
    /// @brief Decorator constructor
    /// @param[in] prefix_addr prefix address if FIFO
    /// @param[in] apid application id
    RemoteSink(ara::core::String prefix_addr, ara::core::String apid = "DUMY");

    RemoteSink(const RemoteSink&) = delete;

    RemoteSink(RemoteSink&&) = delete;

    ~RemoteSink() override;

    RemoteSink& operator=(const RemoteSink&) = delete;

    RemoteSink& operator=(RemoteSink&&) = delete;

    /// @brief Process Log Message
    /// This will most likely be called by the consumer thread after
    /// dequeueing from the ringbuffer in the LogManager
    /// @param[in] log_message message to dlt. This will be decomposed, and sent
    /// to dlt daemon using SendLog
    void SendMessage(const LogMessageData &msg) noexcept override;

    /// @brief DLT_USER_MESSAGE_LOG 1
    /// SendLog set inputs into packages and send to file desciptor
    /// @param[in] mcnt message count is supposed to increase with each sent DLT message
    /// @param[in] tmsp timestamp since system start in 0.1 milliseconds
    /// @param[in] lvl log level is used to calculate messsage info
    /// @param[in] seid session id
    /// @param[in] noar number of arguments
    /// @param[in] ctid[4] context ID
    /// @param[in] payload message
    /// @param[in] payload_len message length
    void SendLog(const std::uint8_t mcnt, const std::uint32_t tmsp, const std::uint8_t lvl, const std::uint32_t seid,
                 const std::uint8_t noar, const char ctid[DLT_ID_SIZE], const char *payload, const size_t payload_len);

    /// @brief DLT_USER_MESSAGE_REGISTER_APPLICATION 2
    /// RegisterApp send register app message to dlt daemon. Apid muss be set in advance.
    /// @param[in] pid process identification
    /// @param[in] description application description
    /// @return true on success, otherwise false
    bool RegisterApp(const pid_t pid, const ara::core::StringView description) override;

    /// @brief DLT_USER_MESSAGE_UNREGISTER_APPLICATION 3
    /// UnregisterApp send unregister app message to dlt daemon. Apid muss be set in advance.
    /// @param[in] pid process identification
    void UnregisterApp(const pid_t pid) override;

    /// @brief DLT_USER_MESSAGE_REGISTER_CONTEXT 4
    /// RegisterContext send context register message to dlt daemon. Apid muss be set in advance.
    /// @param[in] ctid context id
    /// @param[in] pid process identification
    /// @param[in] lvl log level
    /// @param[in] description context description
    /// @return Context identifier of backend or -1 on failure
    ara::core::Result<std::int32_t> RegisterContext(const ara::core::StringView ctid, const ara::log::LogLevel lvl,
                                 const ara::core::StringView description) override;

    /// @brief DLT_USER_MESSAGE_UNREGISTER_CONTEXT 5
    /// UnregisterContext send context unregister message to dlt daemon. Apid muss be set in advance.
    /// @param[in] ctid context id
    /// @param[in] pid process identification
    void UnregisterContext(const ara::core::StringView ctid, const pid_t pid) override;

    /// @brief DLT_USER_MESSAGE_APP_LL_TS 9
    /// SendLLTS send log level and trace status to dlt daemon. Apid muss be set in advance.
    /// @param[in] lvl log level
    /// @param[in] ts trace status
    void SendLLTS(const ara::log::LogLevel lvl, const std::uint8_t ts = 0U);

    /// @brief Set APID
    /// This is needed because CreateLogger can be called before Initialize
    /// @param[in] apid set application id for a context
    void SetApid(ara::core::StringView apid, ara::core::StringView adesc) override;

    /// @brief pass running status from ConsumerThread to RemoteSink
    /// @param[in] keep_running_ running status reference from consumerThread
    void SetRunningStatus(std::atomic_bool *status) override;

    /// @brief SetLogMsgTransport
    /// Add fifo-transport in RemoteSink
    /// @param[in] transport fifo-tranport shared pointer, which is shared between threads
    void SetLogMsgTransport(std::shared_ptr<dlt::ILogTransportLogMsg> transport) override;

   private:
    /// @brief write message into FIFO
    /// This writes data into private file description, and check return
    /// value to pop up errors
    /// @param[in] data: data to be written in FIFO
    /// @param[in] len: length of data to written, input for length check
    /// @param[in] msg: user message function name
    /// @return true on success, otherwise false
    /// after writting
    bool Send(char *data, const size_t len, ara::core::StringView msg) const;

    /// @brief write iov buffer into FIFO
    /// This writes iov buffer into private file description, and check return
    /// value to pop up errors
    /// @param[in] data1: first data to be written in FIFO
    /// @param[in] len1: first length of data to written, input for length check
    /// @param[in] data2: second data to be written in FIFO
    /// @param[in] len2: second length of data to written, input for length check
    /// @param[in] msg: user message function name
    /// @return true on success, otherwise false
    /// after writting
    bool SendAll(char *data1, const size_t len1, char *data2, const size_t len2,
                 ara::core::StringView msg) const override;

    /// @brief Connect to IPC FIFO. If connecting is successful, returns true.
    /// If connecting is failed, then sleeps the thread for a wait_time_ ms and
    /// reconnect
    ///
    /// @param[out] return true if connection is successful
    bool ConnectIPC() override;

    /// @brief Register Context if not yet
    /// @param[in] logger: Logger object
    void Register(ILogChannel *logger);

    /// @brief prefix_addr_ of communication path
    ara::core::String prefix_addr_;

    /// @brief APID used to generate the remote log header
    ara::core::String apid_;

    /// @brief AP description used to register to the backend
    ara::core::String adesc_;

    /// @brief Is registered with backend
    bool is_registered_ = false;

    /// @brief breaking IPC connecting loop condition
    std::atomic_bool *keep_running_;

    /// @brief default wait time to retry connecting
    std::uint16_t wait_time_;

    std::int32_t GetUniqueOffset() const {
        static std::int32_t next_offset{0};
        // RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "GetUniqueOffset() is never called > 20 times by design.", true)
        // coverity[autosar_cpp14_a4_7_1_violation] GetUniqueOffset() is never called > 20 times by design.
        return next_offset++;
    }

    /// Handle to the user control transport
    std::shared_ptr<dlt::ILogTransportLogMsg> transport_;
};

/// @brief Set char array
/// This truncates value wrt DLT_ID_SIZE and set the result to var
/// @param[in] var: var to be set
/// @param[in] value: initial value of context
/// @param[in] varName: size-limited variable name
void SetCharArr(char *var, ara::core::StringView value, const ara::core::String& varName);

}  // namespace ipc
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_IPC_REMOTE_SINK_H_
