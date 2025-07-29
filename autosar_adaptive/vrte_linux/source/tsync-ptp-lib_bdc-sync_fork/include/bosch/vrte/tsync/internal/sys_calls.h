// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef BOSCH_VRTE_TSYNC_INTERNAL_SYSCALLS_HPP_INCLUDED
#define BOSCH_VRTE_TSYNC_INTERNAL_SYSCALLS_HPP_INCLUDED

#include <pthread.h>
#include <semaphore.h>
#include <sys/mman.h>
#include <time.h>

namespace bosch {
namespace vrte {
namespace tsync {


int OsShmOpen(const char* name, int oflag, mode_t mode);
int OsShmUnlink(const char* name);
int OsFtruncate(int fd, off_t length);
void* OsMmap(void* addr, size_t len, int prot, int flags, int fd, off_t offset);
int OsMunmap(void* addr, size_t len);
int OsClose(int fd);

sem_t* OsSemOpen(const char* name, int oflag);
sem_t* OsSemOpen(const char* name, int oflag,  mode_t mode, unsigned int value);
int OsSemClose(sem_t* sem);
int OsSemUnlink(const char* name);
int OsSemWait(sem_t* sem);
int OsSemPost(sem_t* sem);
int OsSemTryWait(sem_t* sem);
int OsSemGetValue(sem_t* sem, int* value);
int OsRwLockInitAttr(pthread_rwlockattr_t* attr);
int OsRwLockDestroyAttr(pthread_rwlockattr_t* attr);
int OsRwLockAttrSetPShared(pthread_rwlockattr_t* attr, int shared);
int OsRwLockInit(pthread_rwlock_t* rw_lock, const pthread_rwlockattr_t* attr);
int OsRwLockTryReadLock(pthread_rwlock_t* rw_lock);
int OsRwLockReadLock(pthread_rwlock_t* rw_lock);
int OsRwLockTryWriteLock(pthread_rwlock_t* rw_lock);
int OsRwLockWriteLock(pthread_rwlock_t* rw_lock);
int OsRwLockUnlock(pthread_rwlock_t* rw_lock);
int OsRwLockDestroyLock(pthread_rwlock_t* rw_lock);
int OsClockGetTime(clockid_t clk_id, timespec* tp);
int OsThreadCreate(pthread_t* thread,
                    const pthread_attr_t* attr,
                    void *(*start_routine)(void *),
                    void* arg);
int OsThreadJoin(pthread_t thread, void** retval);


}  // namespace tsync
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_TSYNC_INTERNAL_SYSCALLS_HPP_INCLUDED
