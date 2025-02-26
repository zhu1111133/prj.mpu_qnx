// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_SYSCALLSSHMEMMOCK_H_
#define ARA_TSYNC_SYSCALLSSHMEMMOCK_H_

#include <gmock/gmock.h>
#include <semaphore.h>

namespace ara {
namespace tsync {

class SysCallsShMemMock {
public:
    SysCallsShMemMock() {
        ON_CALL(*this, OsShmOpen(::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*this, OsShmUnlink(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*this, OsFtruncate(::testing::_, ::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*this, OsMmap(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(nullptr));
        ON_CALL(*this, OsMunmap(::testing::_, ::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*this, OsClose(::testing::_)).WillByDefault(::testing::Return(0));
    }
    MOCK_METHOD3(OsShmOpen, int(const char*, int, mode_t));
    MOCK_METHOD1(OsShmUnlink, int(const char*));
    MOCK_METHOD2(OsFtruncate, int(int, off_t));
    MOCK_METHOD6(OsMmap, void*(void*, size_t, int, int, int, off_t));
    MOCK_METHOD2(OsMunmap, int(void*, size_t));
    MOCK_METHOD1(OsClose, int(int));

    ~SysCallsShMemMock() = default;
};

// Declare the mock object and initialize it in the test module
extern std::unique_ptr<::testing::NiceMock<SysCallsShMemMock>> shared_mem_mock;

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_SYSCALLSSHMEMMOCK_H_
