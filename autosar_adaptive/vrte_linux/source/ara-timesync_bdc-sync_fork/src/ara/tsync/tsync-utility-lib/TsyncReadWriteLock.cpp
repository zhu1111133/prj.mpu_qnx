// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "internal/TsyncReadWriteLock.h"

#include "ara/core/abort.h"
#include "internal/SysCalls.h"

namespace ara {
namespace tsync {

TsyncReadWriteLock::TsyncReadWriteLock() : rw_lock_(nullptr) {
}

TsyncReadWriteLock::~TsyncReadWriteLock(void) noexcept {
    Close();
}

void TsyncReadWriteLock::Open(pthread_rwlock_t* rw_lock_addr, LockMode mode) noexcept {
    Close();
    rw_lock_ = rw_lock_addr;
    pthread_rwlockattr_t attr;
    int res = OsRwLockInitAttr(&attr);
    if (res != 0) {
        ara::core::Abort("TsyncReadWriteLock::TsyncReadWriteLock() - pthreadrw_lock_attr_init failed.");
    }
    res = OsRwLockAttrSetPShared(&attr, PTHREAD_PROCESS_SHARED);
    if (res != 0) {
        ara::core::Abort("TsyncReadWriteLock::TsyncReadWriteLock() - pthreadrw_lock_attr_setpshared failed.");
    }
    res = OsRwLockInit(rw_lock_, &attr);
    if (res != 0) {
        ara::core::Abort("TsyncReadWriteLock::TsyncReadWriteLock() - pthreadrw_lock__init failed.");
    }
    OsRwLockDestroyAttr(&attr);

    if (mode == LockMode::Read) {
        try_lock_function_ = &OsRwLockTryReadLock;
        lock_function_ = &OsRwLockReadLock;
    } else {
        try_lock_function_ = &OsRwLockTryWriteLock;
        lock_function_ = &OsRwLockWriteLock;
    }
}

void TsyncReadWriteLock::Close() noexcept {
    if (rw_lock_) {
        OsRwLockDestroyLock(rw_lock_);
        rw_lock_ = nullptr;
    }
}

bool TsyncReadWriteLock::try_lock() noexcept {
    return (try_lock_function_(rw_lock_) == 0);
}

void TsyncReadWriteLock::lock(void) noexcept {
    int res = lock_function_(rw_lock_);

    if (res != 0) {
        ara::core::Abort("TsyncReadWriteLock::lock() failed.");
    }
}

void TsyncReadWriteLock::unlock(void) noexcept {
    int res = OsRwLockUnlock(rw_lock_);

    if (res != 0) {
        ara::core::Abort("TsyncReadWriteLock::unlock() failed.");
    }
}

}  // namespace tsync
}  // namespace ara
