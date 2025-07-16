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
/// @file     i_log_buffer.h
/// @brief    Buffer Interface
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_I_LOG_BUFFER_H_
#define BOSCH_VRTE_LOG_CORE_I_LOG_BUFFER_H_

#include <dlt/dlt.h>

#include <chrono>
#include <cstddef>
#include <mutex>

namespace bosch {
namespace vrte {
namespace log {

struct LogMessageData;
class ILogChannel;

class ILogBuffer {
   public:
    virtual ~ILogBuffer() = default;

    virtual LogMessageData Dequeue() = 0;
    virtual void EnqueueLogMessage(ILogChannel* logger, DltLogLevelType logLevel, char* buffer, size_t bufSize,
                                   std::int32_t argsNum) = 0;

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
