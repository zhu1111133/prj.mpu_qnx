// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#include "TsyncReadWriteLock.h"

#include "ara/core/abort.h"
#include "SysCalls.h"

namespace ara {
namespace tsync {

TsyncReadWriteLock::TsyncReadWriteLock() : rw_lock_(nullptr) {
}

TsyncReadWriteLock::~TsyncReadWriteLock(void) noexcept {
    Close();
}

void TsyncReadWriteLock::Open(pthread_rwlock_t* rw_lock_addr, LockMode mode, bool is_owner) noexcept {
    Close();
    is_owner_ = is_owner;
    rw_lock_ = rw_lock_addr;
    pthread_rwlockattr_t attr;

    if (is_owner_) {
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
        (void)OsRwLockDestroyAttr(&attr);
    } else {
    }
    if (mode == LockMode::Read) {
        try_lock_function_ = &OsRwLockTryReadLock;
        lock_function_ = &OsRwLockReadLock;
    } else {
        try_lock_function_ = &OsRwLockTryWriteLock;
        lock_function_ = &OsRwLockWriteLock;
    }
}

void TsyncReadWriteLock::Close() noexcept {
    if (rw_lock_ && is_owner_) {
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
