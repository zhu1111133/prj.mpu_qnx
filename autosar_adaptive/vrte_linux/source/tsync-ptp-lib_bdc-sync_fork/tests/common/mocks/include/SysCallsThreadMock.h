// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef TIMESYNC_PTP_LIB_SYSCALLSTHREADMOCK_H
#define TIMESYNC_PTP_LIB_SYSCALLSTHREADMOCK_H

#include <gmock/gmock.h>
#include <semaphore.h>

namespace bosch {
namespace vrte {
namespace tsync {

class SysCallsThreadMock final {
   public:
    MOCK_METHOD4(OsThreadCreate, int(pthread_t* thread,
                                    const pthread_attr_t* attr,
                                    void *(*start_routine)(void *),
                                    void* arg));

    MOCK_METHOD2(OsThreadJoin, int(pthread_t thread, void** retval));

    ~SysCallsThreadMock() = default;
};

// Declare the mock object and initialize it in the test module
// extern std::unique_ptr<::testing::NiceMock<SysCallsThreadMock>> thread_mock;
extern std::unique_ptr<SysCallsThreadMock> thread_mock;
}  // namespace tsync
}  // namespace vrte
}  // namespace bosch

#endif  // TIMESYNC_PTP_LIB_SYSCALLSTHREADMOCK_H
