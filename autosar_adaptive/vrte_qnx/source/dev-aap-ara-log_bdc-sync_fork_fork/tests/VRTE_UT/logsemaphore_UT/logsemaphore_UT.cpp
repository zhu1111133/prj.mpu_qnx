//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================
#include "common/ExcludeCoverageAdapter.h"
EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
EXCLUDE_COVERAGE_END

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

/// @brief LogSemaphore class Unit-Tests
///
/// @page LogSemaphoreUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogSemaphore_UT
///    :id: TS_UT_LogSemaphore
///    :status: accepted
///    :tests: SC_LOG_MSG_HANDLER
///    :satisfied_by: UT_TESTFILE_LOGSEMAPHORE
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::LogSemaphore` class and its members are validated for the logical correctness of their implementation.
///    - The LogSemaphore is checked for the validity of the features provided by semaphore like lock, getvalue, unlock etc.
///    - The generated console logs are then captured and validated for correctness according to the expected log message string.
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. The requirements-based tests are performed on SWE.6 i.e Binary test level, and hence excluded from this unit-test.
///
///@endverbatim

class LogSemaphore_UT : public ::testing::Test {
   public:
};

namespace logsemaphore_ut {

TEST_F(LogSemaphore_UT, single_lock) {
    LogSemaphore sem;
    EXPECT_EQ(0, sem.get_value());
    sem.unlock();
    sem.lock();
    EXPECT_EQ(0, sem.get_value());
}

TEST_F(LogSemaphore_UT, get_value) {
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
TEST_F(LogSemaphore_UT, ctor_death) {
    SemErrorReturn se{&dummy_sem_init_ret};
    signal(SIGABRT, &abort_handler);

    // Act & Assert
    EXPECT_EXIT({ LogSemaphore sem{}; }, testing::KilledBySignal(SIGABRT),
                "\\[ARA::LOG\\]\\[LIB\\] LogSemaphore instantiation via sem_init\\(\\) failed!");
}

TEST_F(LogSemaphore_UT, lock_death) {
    SemErrorReturn sw{&dummy_sem_wait_ret};
    signal(SIGABRT, &abort_handler);

    LogSemaphore sem{};

    EXPECT_EXIT({ sem.lock(); }, testing::KilledBySignal(SIGABRT),
                "\\[ARA::LOG\\]\\[LIB\\] LogSemaphore lock\\(\\) failed!");

    SemErrorReturn sp{&dummy_sem_post_ret};

    EXPECT_EXIT({ sem.unlock(); }, testing::KilledBySignal(SIGABRT),
                "\\[ARA::LOG\\]\\[LIB\\] LogSemaphore unlock\\(\\) failed!");
}

TEST_F(LogSemaphore_UT, get_value_error) {
    SemErrorReturn se{&dummy_sem_getvalue_ret};
    LogSemaphore sem{};

    EXPECT_EQ(sem.get_value(), -1);
}

} //namespace logsemaphore_ut.
