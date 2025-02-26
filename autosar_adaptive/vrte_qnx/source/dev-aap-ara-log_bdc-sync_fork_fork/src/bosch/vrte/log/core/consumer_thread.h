//=========================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=========================================================================================
//
/// @file     consumer_thread.h
/// @brief    ConsumerThread class
//=========================================================================================

#ifndef BOSCH_VRTE_LOG_CORE_CONSUMER_THREAD_H_
#define BOSCH_VRTE_LOG_CORE_CONSUMER_THREAD_H_

#include <condition_variable>
#include <memory>

#include <bosch/vrte/exm/Thread.hpp>

#include "./i_log_manager.h"
#include "./i_log_sink.h"
#include "core/i_log_buffer.h"
#include "core/i_log_consumer.h"

namespace bosch {
namespace vrte {
namespace log {

/// @brief Retrieves and processes log messages from the buffer
///
/// The log consumer is implemented as a thread, is isolates the message
/// processing and forwarding from the threds using the logging framework.
///
/// It will continuously wait for new log messages in the buffer.
/// Every message is dequeued and forwarded to the configured sinks.
/// An example might be the "ConsoleSink" that is configured for "ara::log::LogMode::kConsole".
class ConsumerThread final : public ILogConsumer {
   public:
    ConsumerThread() = default;

    void DrainLogBufferAndStop() override;
    void Start(ILogManager *lm) override;
    void SetLogBuffer(std::shared_ptr<ILogBuffer> buffer) override;
    void SetLogSink(std::shared_ptr<ILogSink> sink) override;

   private:
    /// @brief Helps perform the following operations in a loop: waiting for new messages, check shutdown status,
    /// dequeue data and forward data to the respective configured sinks
    void run(ILogManager *lm);

    void SetLogMsgTransport(std::shared_ptr<dlt::ILogTransportLogMsg> transport) override;

    /// @brief Forwards dequeued messages from ring buffer to the corresponding sink.
    void SendMessage() const noexcept;

    /// @brief looping condition is true by default
    std::atomic_bool keep_running_{true};

    std::shared_ptr<ILogBuffer> buffer_{};
    std::unique_ptr<exm::Thread> thread_{};
    std::shared_ptr<ILogSink> remote_sink_{};
    std::shared_ptr<dlt::ILogTransportLogMsg> transport_{};
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_CONSUMER_THREAD_H_
