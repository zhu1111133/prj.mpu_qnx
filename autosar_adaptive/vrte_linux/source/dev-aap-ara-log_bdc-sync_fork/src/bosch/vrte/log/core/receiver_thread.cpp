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

#include "core/receiver_thread.h"

#include <dlt/dlt_user_shared.h>

#include <utility>

#include "core/config.h"
#include "core/internal_log.h"

namespace bosch {
namespace vrte {
namespace log {
namespace core {

void ReceiverThread::Start() {
    keep_running_ = true;
    thread_.reset(new exm::Thread("NoThreadAttrRef",               // ThreadAttr reference
                                  kLogReceiverThreadName.c_str(),  // Name suffix
                                  &ReceiverThread::run,            // Func
                                  this));                          // Args
}

void ReceiverThread::Stop() {
    keep_running_ = false;
    if (thread_ != nullptr) {
        (void)thread_->join();
        thread_ = nullptr;
    }
}

/// @brief ID for DLT user packets
///
/// This is used to sync the control connection to the L&T backend.
struct DltUserHeaderHalf {
    char pattern[DLT_ID_SIZE];
} DLT_PACKED;

void ReceiverThread::run() {
    if (transport_ == nullptr) {
        ERROR_LOG("No transport was assigned for controll processing, shuting down receiver");
        return;
    }
    if (dispatcher_ == nullptr) {
        ERROR_LOG("No dispatcher was assigned for controll processing, shuting down receiver");
        return;
    }
    if (!setup_done_ && transport_->ConnectReadOnly() != dlt::ILogTransportAppCtrl::State::ACQUIRED) {
        ERROR_LOG("Transport in illegal state, shutting down control thread");
        return;
    }
    while (keep_running_) {
        auto hhdr = dlt::Read<DltUserHeaderHalf>(*transport_.get(), keep_running_);
        if (!keep_running_) {
            break;
        }
        if (memcmp(hhdr.pattern, "DUH\x01", U32(DLT_ID_SIZE)) != 0) {
            WARN_LOG("Could not read DUH packet pattern, control stream might be corrupted");
            continue;
        }
        dispatcher_->Dispatch(transport_.get(), keep_running_);
    }
}

void ReceiverThread::Setup() {
#ifdef DEBUG_CONTROL_THREAD
    DEBUG_LOG("Setting up receiver thread...");
#endif  // DEBUG_CONTROL_THREAD
    if (setup_done_) {
        return;
    }
    if (transport_ == nullptr) {
        ERROR_LOG("No transport was assigned for controll processing, shuting down receiver");
        return;
    }
    if (transport_->ConnectReadOnly() != dlt::ILogTransportAppCtrl::State::ACQUIRED) {
        ERROR_LOG("Transport in illegal state, shutting down control thread");
        return;
    }
    setup_done_ = true;
#ifdef DEBUG_CONTROL_THREAD
    DEBUG_LOG("Receiver thread setup done");
#endif  // DEBUG_CONTROL_THREAD
}

void ReceiverThread::SetControlTransport(std::unique_ptr<dlt::ILogTransportAppCtrl>& transport) {
    transport_ = std::move(transport);
}

void ReceiverThread::SetControlDispatcher(std::unique_ptr<IMessageDispatcher>& dispatcher) {
    dispatcher_ = std::move(dispatcher);
}

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch
