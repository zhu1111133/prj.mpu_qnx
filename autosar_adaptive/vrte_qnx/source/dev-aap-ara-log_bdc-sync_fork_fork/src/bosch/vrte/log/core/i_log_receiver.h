//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_I_LOG_RECEIVER_H_
#define BOSCH_VRTE_LOG_CORE_I_LOG_RECEIVER_H_

#include <memory>

#include "i_message_dispatcher.h"
#include "ipc/i_log_transport.h"

namespace bosch {
namespace vrte {
namespace log {
namespace core {

/// \brief Receiver interface
///
/// Example uses:
///    - By the LogManager to process control messages from dlt-daemon
class ILogReceiver {
   public:
    ILogReceiver() = default;

    ILogReceiver(ILogReceiver const& ) = delete; 
    
    ILogReceiver(ILogReceiver&& ) = delete;
    
    virtual ~ILogReceiver() = default;
    
    ILogReceiver& operator=(ILogReceiver const& ) = delete; 
    
    ILogReceiver& operator=(ILogReceiver&& ) = delete; 
    
    /// Start background processing
    virtual void Start() = 0;

    /// Stop background processing
    virtual void Stop() = 0;

    /// Inject transport to receive user control messages
    virtual void SetControlTransport(std::unique_ptr<dlt::ILogTransportAppCtrl>& transport) = 0;

    /// Inject dispatcher to process control messages
    virtual void SetControlDispatcher(std::unique_ptr<IMessageDispatcher>& dispatcher) = 0;

    /// Setup IPC resources
    virtual void Setup() = 0;
};

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_I_LOG_RECEIVER_H_
