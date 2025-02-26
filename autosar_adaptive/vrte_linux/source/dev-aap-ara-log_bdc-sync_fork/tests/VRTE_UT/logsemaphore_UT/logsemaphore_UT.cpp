//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private public
#include "core/log_semaphore.h"
#undef private

using namespace bosch::vrte::log;

// ---------------------- libc sem_* dummy/mock ------------------------------------
static int dummy_sem_val = 0;
static int dummy_sem_init_ret = 0;
static int dummy_sem_wait_ret = 0;
static int dummy_sem_post_ret = 0;
static int dummy_sem_getvalue_ret = 0;

struct SemErrorReturn {
    SemErrorReturn(int *value) {
        value_ = value;
        *value_ = 1;
    }

    ~SemErrorReturn() {
        *value_ = 0;
    }
    int *value_;
};

int sem_init(sem_t *sem, int pshared, unsigned int value) {
    (void)sem;
    (void)pshared;
    dummy_sem_val = value;
    return dummy_sem_init_ret;
}

int sem_wait(sem_t *sem) {
    (void)sem;
    dummy_sem_val--;
    return dummy_sem_wait_ret;
}

int sem_post(sem_t *sem) {
    (void)sem;
    dummy_sem_val++;
    return dummy_sem_post_ret;
}

int sem_getvalue(sem_t *sem, int *sval) {
    (void)sem;
    *sval = dummy_sem_val;
    return dummy_sem_getvalue_ret;
}

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

// ---------------------------------------------------------------------------------

TEST(LogSemaphore_UT, single_lock) {
    LogSemaphore sem;
    EXPECT_EQ(0, sem.get_value());
    sem.unlock();
    sem.lock();
    EXPECT_EQ(0, sem.get_value());
}

TEST(LogSemaphore_UT, get_value) {
    LogSemaphore sem;
    EXPECT_EQ(0, sem.get_value());
    sem.unlock();
    sem.unlock();
    sem.unlock();
    EXPECT_EQ(3, sem.get_value());
    sem.lock();
    EXPECT_EQ(2, sem.get_value());
    sem.lock();
    sem.lock();
    EXPECT_EQ(0, sem.get_value());
}

// ASSERT_DEATH does not seem to work on QNX
TEST(LogSemaphore_UT, ctor_death) {
    SemErrorReturn se{&dummy_sem_init_ret};
    signal(SIGABRT, &abort_handler);

    // Act & Assert
    EXPECT_EXIT({ LogSemaphore sem{}; }, testing::KilledBySignal(SIGABRT), "LogSemaphore instantiation failed, sem_init\\(\\) fails!");
}

TEST(LogSemaphore_UT, lock_death) {
    SemErrorReturn sw{&dummy_sem_wait_ret};
    signal(SIGABRT, &abort_handler);

    LogSemaphore sem{};

    EXPECT_EXIT({ sem.lock(); }, testing::KilledBySignal(SIGABRT), "LogSemaphore lock failed, lock\\(\\) fails!");

    SemErrorReturn sp{&dummy_sem_post_ret};

    EXPECT_EXIT({ sem.unlock(); }, testing::KilledBySignal(SIGABRT), "LogSemaphore unlock failed, unlock\\(\\) fails!");
}

TEST(LogSemaphore_UT, get_value_error) {
    SemErrorReturn se{&dummy_sem_getvalue_ret};
    LogSemaphore sem{};

    EXPECT_EQ(sem.get_value(), -1);
}
