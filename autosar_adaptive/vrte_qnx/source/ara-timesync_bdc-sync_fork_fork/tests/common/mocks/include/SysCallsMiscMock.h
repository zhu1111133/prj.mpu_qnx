// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_SYSCALLSMISCMOCK_H_
#define ARA_TSYNC_SYSCALLSMISCMOCK_H_

#include <gmock/gmock.h>
#include <memory>

namespace ara {
namespace tsync {

class SysCallsMiscMock {
   public:
    MOCK_METHOD1(OsUmask, mode_t(mode_t));
    MOCK_METHOD2(OsClockGetTime, int(clockid_t, timespec*));
    MOCK_METHOD4(OsThreadCreate,
                 int(pthread_t* thread, const pthread_attr_t* attr, void* (*start_routine)(void*), void* arg));
    MOCK_METHOD2(OsThreadJoin, int(pthread_t thread, void** retval));

    ~SysCallsMiscMock() = default;
};

// Declare the mock object and initialize it in the test module
extern std::unique_ptr<::testing::NiceMock<SysCallsMiscMock>> misc_mock;

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_SYSCALLSMISCMOCK_H_
