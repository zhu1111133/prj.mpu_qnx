//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
//
/// @file     consumer_thread.cpp
/// @brief    ConsumerThread class
//=====================================================================================

#include "core/consumer_thread.h"

#include <utility>

#include "core/internal_log.h"
#include "core/log_channel.h"
#include "core/log_message_data.h"
#include "i_log_manager.h"

namespace bosch {
namespace vrte {
namespace log {

void ConsumerThread::run(ILogManager *lm) {
    if (buffer_ == nullptr) {
        ERROR_LOG("LogBuffer is not assigned, cannot process logs.");
        return;
    }
    if (lm == nullptr) {
        ERROR_LOG("Invalid manager, cannot start second init stage.");
    } else {
        lm->SecondInit();
    }

    bool is_avlbl = buffer_->IsLogMessageAvailable();
    while (keep_running_.load(std::memory_order_acquire) || is_avlbl) {
        if (!is_avlbl) {
            if (buffer_->WaitForNewLogMessageData()) {
                break;
            }
        } else {
            SendMessage();
        }
        is_avlbl = buffer_->IsLogMessageAvailable();
    }

    if (lm == nullptr) {
        ERROR_LOG("Invalid manager, start second deinit stage.");
    } else {
        lm->SecondDeinit();
    }
}

void ConsumerThread::SendMessage() const noexcept {
    LogMessageData data = buffer_->Dequeue();
    bool sendflag = false;
    if (data.logger_ != nullptr) {
        // coverity[autosar_cpp14_a18_5_8_violation] "sink.reset" already take care of pointer ownership management."
        auto sink = data.logger_->GetSink();
        if (sink != nullptr) {
            data.mcnt_ = data.logger_->ReserveMcnt();
            // forward LogMessageData to Sink
            sink->SendMessage(data);
            sendflag = true;
            sink.reset();
        }
    }
    if (!sendflag) {
        ERROR_LOG("Failed to send message to DLT because error in dequeued data.");
    }
}

void ConsumerThread::DrainLogBufferAndStop() {
    if (buffer_ == nullptr) {
        ERROR_LOG("LogBuffer is not assigned, cannot process logs.");
        return;
    }

    keep_running_.store(false, std::memory_order_release);
    buffer_->NotifyBufferIsDrained();

    if (thread_ != nullptr) {
        (void)thread_->join();
        thread_ = nullptr;
    }
}

void ConsumerThread::Start(ILogManager *lm) {
    keep_running_.store(true, std::memory_order_release);
    auto consumer_thread = std::make_unique<exm::Thread>
                                 ("NoThreadAttrRef",    // ThreadAttr reference
                                  "RbCosThread",        // Name suffix
                                  &ConsumerThread::run, // Func
                                  this, lm);            // Args
    thread_ = std::move(consumer_thread);
}

void ConsumerThread::SetLogBuffer(std::shared_ptr<ILogBuffer> buffer) {
    buffer_ = buffer;
}

void ConsumerThread::SetLogSink(std::shared_ptr<ILogSink> sink) {
    remote_sink_ = sink;
    remote_sink_->SetRunningStatus(&keep_running_);
    remote_sink_->SetLogMsgTransport(transport_);
}

void ConsumerThread::SetLogMsgTransport(std::shared_ptr<dlt::ILogTransportLogMsg> transport) {
    transport_ = transport;
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
