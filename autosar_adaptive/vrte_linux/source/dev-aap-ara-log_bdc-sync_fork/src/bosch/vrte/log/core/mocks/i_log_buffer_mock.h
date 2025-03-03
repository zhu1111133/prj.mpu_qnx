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
/// @file     i_log_buffer_mock.h
/// @brief    Buffer Mock
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_I_LOG_BUFFER_MOCK_H_
#define BOSCH_VRTE_LOG_CORE_I_LOG_BUFFER_MOCK_H_

#include <core/i_log_buffer.h>
#include <core/log_message_data.h>
#include <gmock/gmock.h>

namespace bosch {
namespace vrte {
namespace log {

class LogBufferMock : public ILogBuffer {
   public:
    MOCK_METHOD0(Dequeue, LogMessageData());
    MOCK_METHOD0(EnqueueSyncMessage, void());
    MOCK_METHOD5(EnqueueLogMessage, void(ILogChannel* log_channel, DltLogLevelType logLevel, char* buffer,
                                         size_t bufSize, std::int32_t argsNum));

    MOCK_METHOD0(IsLogMessageAvailable, bool());
    MOCK_METHOD0(WaitForNewLogMessageData, bool());
    MOCK_METHOD0(NotifyNewLogMessageData, void());
    MOCK_METHOD1(Resize, bool(const size_t lib_queue_size));
    MOCK_METHOD0(NotifyBufferIsDrained, void());
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_I_LOG_BUFFER_MOCK_H_
