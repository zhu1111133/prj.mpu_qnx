// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef TIMESYNC_PTP_LIB_SYSCALLSSHMEMMOCK_H
#define TIMESYNC_PTP_LIB_SYSCALLSSHMEMMOCK_H

#include <gmock/gmock.h>
#include <semaphore.h>

namespace bosch {
namespace vrte {
namespace tsync {

class SysCallsShMemMock final {
   public:
    MOCK_METHOD3(OsShmOpen, int(const char*, int, mode_t));
    MOCK_METHOD1(OsShmUnlink, int(const char*));
    MOCK_METHOD2(OsFtruncate, int(int, off_t));
    MOCK_METHOD6(OsMmap, void*(void*, size_t, int, int, int, off_t));
    MOCK_METHOD2(OsMunmap, int(void*, size_t));
    MOCK_METHOD1(OsClose, int(int));

    ~SysCallsShMemMock() = default;
};

// Declare the mock object and initialize it in the test module
extern std::unique_ptr<SysCallsShMemMock> shared_mem_mock;

}  // namespace tsync
}  // namespace vrte
}  // namespace bosch

#endif  // TIMESYNC_PTP_LIB_SYSCALLSSHMEMMOCK_H
