// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// ******************************** Attention **********************************
// The TsyncReadWriteLock is a thin wrapper for POSIX *INTERPROCESS* read-write-locks.
// Because of the way these locks work, care must be taken during construction:
//
// A piece of shared memory is required to hold the TsyncReadWriteLock instance
// to be used for process synchronisation. The shared memory must already be
// available before creating the TsyncReadWriteLock instance via the static
// CreateLock method which in turn invokes placement new.
// =============================================================================
#ifndef ARA_TSYNC_INTERNAL_TSYNCREADWRITELOCK_H_
#define ARA_TSYNC_INTERNAL_TSYNCREADWRITELOCK_H_

#include <ara/core/string.h>
#include <pthread.h>

namespace ara {
namespace tsync {
class TsyncReadWriteLock final {
   public:
    enum class LockMode { Read, Write };

    TsyncReadWriteLock();
    TsyncReadWriteLock(const TsyncReadWriteLock&) = delete;
    TsyncReadWriteLock& operator=(const TsyncReadWriteLock&) = delete;
    TsyncReadWriteLock(TsyncReadWriteLock&&) = default;
    TsyncReadWriteLock& operator=(TsyncReadWriteLock&&) = default;
    ~TsyncReadWriteLock() noexcept;

    void Open(pthread_rwlock_t* rw_lock_addr, LockMode mode, bool is_owner) noexcept;
    void Close() noexcept;

    bool try_lock() noexcept;
    void lock(void) noexcept;
    void unlock(void) noexcept;

   private:
    pthread_rwlock_t* rw_lock_;
    std::function<int(pthread_rwlock_t*)> lock_function_;
    std::function<int(pthread_rwlock_t*)> try_lock_function_;
    bool is_owner_;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_TSYNCREADWRITELOCK_H_
