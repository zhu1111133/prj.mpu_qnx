//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     consumer_thread.cpp
/// @brief    ConsumerThread class
//=============================================================================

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
        ERROR_LOG("Invalid manager, start second init stage.");
    } else {
        lm->SecondInit();
    }

    bool is_avlbl = buffer_->IsLogMessageAvailable();
    while (keepRunning_ || is_avlbl) {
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

    if (data.logger != nullptr) {
        auto sink = data.logger->GetSink();
        if (sink != nullptr) {
            data.mcnt = data.logger->ReserveMcnt();
            // forward LogMessageData to Sink
            sink->SendMessage(data);
        }
    }
}

void ConsumerThread::DrainLogBufferAndStop() {
    if (buffer_ == nullptr) {
        ERROR_LOG("LogBuffer is not assigned, cannot process logs.");
        return;
    }

    keepRunning_ = false;
    buffer_->NotifyBufferIsDrained();

    if (thread_ != nullptr) {
        (void)thread_->join();
        thread_ = nullptr;
    }
}

void ConsumerThread::Start(ILogManager *lm) {
    keepRunning_ = true;
    thread_.reset(new exm::Thread("NoThreadAttrRef",     // ThreadAttr reference
                                  "RbCosThread",         // Name suffix
                                  &ConsumerThread::run,  // Func
                                  this, lm));            // Args
}

void ConsumerThread::SetLogBuffer(std::shared_ptr<ILogBuffer> buffer) {
    buffer_ = buffer;
}

void ConsumerThread::SetLogSink(std::shared_ptr<ILogSink> sink) {
    remote_sink_ = sink;
    remote_sink_->SetRunningStatus(&keepRunning_);
    remote_sink_->SetLogMsgTransport(transport_);
}

void ConsumerThread::SetLogMsgTransport(std::shared_ptr<dlt::ILogTransportLogMsg> transport) {
    transport_ = transport;
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
