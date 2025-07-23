// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_SYSCALLREADWRITELOCKMOCK_H_
#define ARA_TSYNC_SYSCALLREADWRITELOCKMOCK_H_
#include <gmock/gmock.h>
#include <pthread.h>

#include <memory>

namespace ara {
namespace tsync {

class SysCallsReadWriteLockMock final {
   public:
    MOCK_METHOD1(OsRwLockInitAttr, int(pthread_rwlockattr_t*));
    MOCK_METHOD1(OsRwLockDestroyAttr, int(pthread_rwlockattr_t*));
    MOCK_METHOD2(OsRwLockAttrSetPShared, int(pthread_rwlockattr_t*, int));
    MOCK_METHOD2(OsRwLockInit, int(pthread_rwlock_t*, const pthread_rwlockattr_t*));
    MOCK_METHOD1(OsRwLockTryReadLock, int(pthread_rwlock_t*));
    MOCK_METHOD1(OsRwLockReadLock, int(pthread_rwlock_t*));
    MOCK_METHOD1(OsRwLockTryWriteLock, int(pthread_rwlock_t*));
    MOCK_METHOD1(OsRwLockWriteLock, int(pthread_rwlock_t*));
    MOCK_METHOD1(OsRwLockUnlock, int(pthread_rwlock_t*));
    MOCK_METHOD1(OsRwLockDestroyLock, int(pthread_rwlock_t*));

    ~SysCallsReadWriteLockMock() = default;
};

// Declare the mock object and initialize it in the test module
extern std::unique_ptr<SysCallsReadWriteLockMock> rw_lock_mock;

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_SYSCALLREADWRITELOCKMOCK_H_
