//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RINGBUFFER_MOCK_H
#define RINGBUFFER_MOCK_H

#include <gmock/gmock.h>

#include "ara/log/common.h"
#include "core/ring_buffer.h"
#include "dlt/dlt.h"

namespace bosch {
namespace vrte {
namespace log {

class RingBufferMock;

class RingBufferMockWrapper {
   public:
    RingBufferMockWrapper();
    virtual ~RingBufferMockWrapper();

    RingBufferMock& get();
};

class RingBufferMock {
   public:
    MOCK_METHOD5(EnqueueLogMessage, void(ILogChannel* logger, DltLogLevelType logLevel, char* buffer, size_t bufSize,
                                         std::int32_t argsNum));
    MOCK_METHOD0(EnqueueSyncMessage, void());
    MOCK_METHOD0(Dequeue, LogMessageData());
    MOCK_METHOD0(WaitForNewLogMessageData, bool());
    MOCK_METHOD0(IsLogMessageAvailable, bool());
    MOCK_METHOD0(NotifyNewLogMessageData, void());
    MOCK_METHOD1(Resize, bool(const size_t lib_queue_size));
    MOCK_METHOD0(NotifyBufferIsDrained, void());
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // LOGMESSAGE_MOCK_H
