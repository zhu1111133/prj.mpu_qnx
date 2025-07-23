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
/// @file     i_log_buffer.h
/// @brief    Buffer Interface
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_I_LOG_BUFFER_H_
#define BOSCH_VRTE_LOG_CORE_I_LOG_BUFFER_H_

#include <chrono>
#include <cstddef>
#include <mutex>

#include "dlt/dlt_msg_hdr.h"

namespace bosch {
namespace vrte {
namespace log {

struct LogMessageData;
class ILogChannel;

class ILogBuffer {
   public:
    ILogBuffer() = default;

    ILogBuffer(ILogBuffer const& ) = delete; 

    ILogBuffer(ILogBuffer&& ) = delete;

    virtual ~ILogBuffer() = default;

    ILogBuffer& operator=(ILogBuffer const& ) = delete; 
    
    ILogBuffer& operator=(ILogBuffer&& ) = delete; 
    
    virtual LogMessageData Dequeue() = 0;
    virtual void EnqueueLogMessage(ILogChannel* logger, DltLogLevelType logLevel, char* buffer, size_t bufSize,
                                   std::uint8_t argsNum) = 0;

    virtual void EnqueueSyncMessage() = 0;

    virtual bool IsLogMessageAvailable() = 0;

    virtual bool WaitForNewLogMessageData() = 0;

    virtual void NotifyNewLogMessageData() = 0;

    virtual bool Resize(const size_t lib_queue_size) = 0;

    virtual void NotifyBufferIsDrained() = 0;
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_I_LOG_BUFFER_H_
