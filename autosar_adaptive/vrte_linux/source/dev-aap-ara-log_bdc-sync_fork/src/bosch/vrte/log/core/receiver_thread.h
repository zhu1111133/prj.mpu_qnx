//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_RECEIVER_THREAD_H_
#define BOSCH_VRTE_LOG_CORE_RECEIVER_THREAD_H_

#include <memory>

#include "core/i_log_receiver.h"

/// \todo Remove once https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/14253 is solved
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#include <bosch/vrte/exm/Thread.hpp>
#pragma GCC diagnostic pop

namespace bosch {
namespace vrte {
namespace log {
namespace core {

/// \brief Retrieves and processes control messages from the backend
///
/// It uses an EXM Thread to spawn a processing thread that waits
/// for commands from the logging backend/dlt-daemon.
///
/// Example:
///
///     ReceiverThread recv{};
///     recv.start();
class ReceiverThread final : public ILogReceiver {
   public:
    ReceiverThread() = default;

    /// Spawn Thread and enter run loop
    void Start() override;

    /// Shutdown processing and join thread.
    void Stop() override;

    /// Setup IPC
    void Setup() override;

    /// Set transport to receive user control messages
    void SetControlTransport(std::unique_ptr<dlt::ILogTransportAppCtrl>& transport) override;

    /// Set dispatcher to process control messages
    void SetControlDispatcher(std::unique_ptr<IMessageDispatcher>& dispatcher) override;

   private:
    /// Starts receive and process loop
    void run();

    /// Used to break out of processing loop
    bool keep_running_ = true;

    /// Keep track of the setup
    bool setup_done_ = false;

    /// Handle to the thread object
    ///
    /// This will be initialized in `run()`
    std::unique_ptr<exm::Thread> thread_;

    /// Handle to the user control transport
    std::unique_ptr<dlt::ILogTransportAppCtrl> transport_;

    /// Handle to the user control dispatcher
    std::unique_ptr<IMessageDispatcher> dispatcher_;
};

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_RECEIVER_THREAD_H_
