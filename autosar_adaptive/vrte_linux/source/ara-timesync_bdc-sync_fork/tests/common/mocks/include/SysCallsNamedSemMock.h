// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_SYSCALLSNAMEDSEMMOCK_H_
#define ARA_TSYNC_SYSCALLSNAMEDSEMMOCK_H_

#include <gmock/gmock.h>
#include <semaphore.h>

namespace ara {
namespace tsync {

class SysCallsNamedSemMock {
   public:
    MOCK_METHOD2(OsSemOpen, sem_t*(const char*, int));
    MOCK_METHOD4(OsSemOpen, sem_t*(const char*, int, mode_t, unsigned int));
    MOCK_METHOD1(OsSemClose, int(sem_t*));
    MOCK_METHOD1(OsSemUnlink, int(const char*));
    MOCK_METHOD1(OsSemWait, int(sem_t*));
    MOCK_METHOD1(OsSemPost, int(sem_t*));
    MOCK_METHOD1(OsSemTryWait, int(sem_t*));
    MOCK_METHOD2(OsSemGetValue, int(sem_t*, int*));

    ~SysCallsNamedSemMock() = default;
};

// Declare the mock object and initialize it in the test module
// extern std::unique_ptr<::testing::NiceMock<SysCallsNamedSemMock>> named_semaphore_mock;
extern std::unique_ptr<SysCallsNamedSemMock> named_semaphore_mock;
}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_SYSCALLSNAMEDSEMMOCK_H_
