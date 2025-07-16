//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     i_log_consumer.h
/// @brief    Consumer Interface
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_I_LOG_CONSUMER_H_
#define BOSCH_VRTE_LOG_CORE_I_LOG_CONSUMER_H_

#include <memory>

#include "ipc/i_log_transport.h"

namespace bosch {
namespace vrte {
namespace log {

class ILogBuffer;
class ILogSink;
class ILogManager;

class ILogConsumer {
   public:
    ILogConsumer() = default;
    ILogConsumer(ILogConsumer const& ) = delete; 
    ILogConsumer(ILogConsumer&& ) = delete;
    virtual ~ILogConsumer() = default;
    ILogConsumer& operator=(ILogConsumer const& ) = delete; 
    ILogConsumer& operator=(ILogConsumer&& ) = delete; 
    
    virtual void Start(ILogManager *lm) = 0;
    virtual void DrainLogBufferAndStop() = 0;

    virtual void SetLogBuffer(std::shared_ptr<ILogBuffer> buffer) = 0;
    virtual void SetLogSink(std::shared_ptr<ILogSink> sink) = 0;
    /// Set transport to receive user control messages
    virtual void SetLogMsgTransport(std::shared_ptr<dlt::ILogTransportLogMsg> transport) = 0;
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_I_LOG_CONSUMER_H_
