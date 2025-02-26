//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================
//
/// @file     i_log_sink.h
/// @brief    LogSink interface
//=============================================================================================
#ifndef BOSCH_VRTE_LOG_I_LOG_SINK_H_
#define BOSCH_VRTE_LOG_I_LOG_SINK_H_

#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include "ara/core/result.h"

#include <memory>

#include "ara/log/common.h"
#include "ipc/i_log_transport.h"
#include "ipc/fifo_error_codes.h"
namespace bosch {
namespace vrte {
namespace log {

struct LogMessageData;

/// @brief Interface for the LogSinks
///
/// The consumer thread will deque the log messages and pass them to the Logger
/// specific LogSinks.
/// A Logger could have zero or more Sinks, e.g.: file, network, console
class ILogSink {
   public:
    ILogSink() = default;

    ILogSink(ILogSink const&) = delete;

    ILogSink(ILogSink&&) = delete;

    virtual ~ILogSink() = default;

    ILogSink& operator=(ILogSink const&) = delete;

    ILogSink& operator=(ILogSink&&) = delete;

    virtual void SendMessage(const LogMessageData &msg) = 0;
    virtual void SetRunningStatus(std::atomic_bool *status) {
        (void)status;
    }
    virtual void SetApid(ara::core::StringView apid, ara::core::StringView adesc) {
        (void)apid;
        (void)adesc;
    }
    virtual bool RegisterApp(const pid_t pid, const ara::core::StringView description) {
		(void)pid;
		(void)description;
        return true;
    }
    virtual void UnregisterApp(const pid_t pid) {
        (void)pid;
    }

    /// @brief Register with the sink backend
    ///
    /// Some sinks require some channel initialization, an example
    /// is the RemoteSink which needs to inform the backend about
    /// the context.
    /// @return ara::core::Result containing Channel/Context identifier used by the backend or Error on failure
    virtual ara::core::Result<std::int32_t> RegisterContext(const ara::core::StringView ctid, const ara::log::LogLevel lvl,
                                         const ara::core::StringView description) {
        (void)ctid;
        (void)lvl;
        (void)description;
        return ara::core::Result<int32_t>::FromError(fifo_errc::connect_ipc_failed);
    }
    virtual void UnregisterContext(const ara::core::StringView ctid, const pid_t pid) {
        (void)ctid;
        (void)pid;
    }
    // RULECHECKER_comment(1, 1, check_max_parameters, "It's intentional because modifying all callers to reduce the number of parameters would increase the amount of duplicate code and worsen readability.", true)
    virtual bool SendAll(char * data1, const size_t len1, char * data2, const size_t len2,
                         ara::core::StringView msg) const {
        (void)data1;
        (void)len1;
        (void)data2;
        (void)len2;
        (void)msg;
        return true;
    }

    // coverity[autosar_cpp14_a8_4_11_violation] Inherited class has SetLogMsgTransport with shared_ptr argument to intend lifetime.
    virtual void SetLogMsgTransport(std::shared_ptr<dlt::ILogTransportLogMsg> transport) {
        (void)transport;
    }

    virtual bool ConnectIPC() {
        return false;
    }
};

/// @brief Chains multiple ILogSinks
///
/// The specific sinks could be part of a central manager object and each logger
/// would get its own combination of the available sinks.
/// e.g. One logger would first print to console and then forward the message
/// via network. Another could just write to a file.
class OrderedSinkSet : public ILogSink {
   public:
    OrderedSinkSet(std::shared_ptr<ILogSink> first, std::shared_ptr<ILogSink> second)
        : ILogSink(), first_{first}, second_{second} {
    }

    void SendMessage(const LogMessageData &msg) noexcept override {
        if (first_) first_->SendMessage(msg);
        if (second_) second_->SendMessage(msg);
    }

   private:
    std::shared_ptr<ILogSink> first_;
    std::shared_ptr<ILogSink> second_;
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_I_LOG_SINK_H_
