#include <thread>

#include "gtest/gtest.h"
#define private public
#include "utils/Expectations.hpp"
#undef private

#include "TestMacros.hpp"
#include "function_replacement/CondVar.hpp"
#include "function_replacement/Mutex.hpp"
#include "function_replacement/Time.hpp"
#include <pthread.h>
#include <atomic>

namespace prd
{
utils::Expectations expectationsTest;
std::atomic<int> n_of_signals;
std::atomic<int> n_of_sig_threads;

namespace testing
{
class UTILS_Expectations : public ::testing::Test
{
public:
    utils::Expectations expectations;
    ~UTILS_Expectations() noexcept override
    {
    } 
    static void* signaler_thread(void* arg)
    {
        UTILS_Expectations* self = static_cast<UTILS_Expectations*>(arg);

        self->signaler(n_of_signals / n_of_sig_threads);

        return nullptr;
    }

    static void* sig_broadcaster_thread(void* arg)
    {
        UTILS_Expectations* self = static_cast<UTILS_Expectations*>(arg);

        self->sig_broadcaster(n_of_signals / n_of_sig_threads);

        return nullptr;
    }

    static void* waiter_thread(void* arg)
    {
        UTILS_Expectations* self = static_cast<UTILS_Expectations*>(arg);

        self->waiter();
        return nullptr;
    }

    void signaler(int n_signals)
    {
        // this is signaler functions which signals.
        bool rv = true;
        while (n_signals > 0)
        {
            n_signals--;
            rv = expectationsTest.signal_onecall();
            ASSERT_EQ(rv, true);
        }
    }

    void sig_broadcaster(int n_signals)
    {
        // this is signaler functions which signals once.
        bool rv = true;

        while (n_signals > 0)
        {
            n_signals--;
            rv = expectationsTest.broadcast_onecall();
            ASSERT_EQ(rv, true);
        }
    }

    void waiter()
    {
        expectationsTest.start_waiting(100, nullptr);
    }
};


TEST_F(UTILS_Expectations, Broadcast)
{
    bool rv = true;

    rv = expectations.broadcast_onecall();
    ASSERT_EQ(rv, true);
}
TEST_F(UTILS_Expectations, Signal)
{
    bool rv = true;

    rv = expectations.signal_onecall();
    ASSERT_EQ(rv, true);
}
TEST_F(UTILS_Expectations, Wait)
{
    bool rv = true;

    expectations.start_waiting(10, NULL);

    rv = expectations.signal_onecall();
    ASSERT_EQ(rv, true);

    expectations.start_waiting(10, NULL);
}

TEST_F(UTILS_Expectations, One2One)
{
    pthread_t thread1;
    pthread_t thread2;

    n_of_signals = 100;
    n_of_sig_threads = 1;

    /*create independent thread which will signal */
    pthread_create(&thread1, nullptr, signaler_thread, this);

    /*create independent thread which will wait */
    pthread_create(&thread2, nullptr, waiter_thread, this);

    pthread_join(thread1, nullptr);
    pthread_join(thread2, nullptr);
}

TEST_F(UTILS_Expectations, FailSignalOneCall)
{
    utils::Expectations failedlocking;
    EXPECT_OK(failedlocking.signal_onecall());

    utils::Expectations failedCondSignal;
    EXPECT_OK(failedCondSignal.signal_onecall());

    utils::Expectations failedunlocking;
    EXPECT_OK(failedunlocking.signal_onecall());
}

TEST_F(UTILS_Expectations, FailBroadcastOneCall)
{
    utils::Expectations failedlocking;
    EXPECT_OK(failedlocking.broadcast_onecall());

    utils::Expectations failedCondBroadcast;
    EXPECT_OK(failedCondBroadcast.broadcast_onecall());

    utils::Expectations failedunlocking;
    EXPECT_OK(failedunlocking.broadcast_onecall());
}

class TestCondition : public utils::ICondition
{
public:
    virtual ~TestCondition() = default;
    TestCondition() = default;

    virtual bool fullfilled(int32_t count)
    {
        if (is_first_) {
            is_first_ = false;
            return false;
        } else {
            return true;
        }
    }

private:
    bool is_first_{true};
};

TEST_F(UTILS_Expectations, WaitForver)
{
    TestCondition test_condition;

    utils::Expectations expect;
    FailCondWaitIn(1, 0);
    expect.wait_forever(&test_condition);
}

TEST_F(UTILS_Expectations, set_condattrAttrInitFailed)
{
    FailCondAttrInitIn(1);
    utils::Expectations expect; // in ctor
}

TEST_F(UTILS_Expectations, set_condattrSetClockFailed)
{
    FailCondAttrSetClockIn(1);
    utils::Expectations expect; // in ctor
}

TEST_F(UTILS_Expectations, set_condattrSetPSharedFailed)
{
    FailCondAttrSetPSharedIn(1);
    utils::Expectations expect;  // in ctor
}

TEST_F(UTILS_Expectations, set_condattrinitFailed)
{
    FailCondInitIn(1);
    utils::Expectations expect;  // in ctor
}

TEST_F(UTILS_Expectations, set_condattrDestroyFailed)
{
    FailCondAttrDeInitIn(1);
    utils::Expectations expect; // in ctor
}

TEST_F(UTILS_Expectations, signal_onecallLockFailed)
{
    FailLockingIn(1);
    utils::Expectations expect;
    EXPECT_FALSE(expect.signal_onecall());
}

TEST_F(UTILS_Expectations, signal_onecallCondSignalFailed)
{
    FailCondSignalIn(1);
    utils::Expectations expect;
    EXPECT_FALSE(expect.signal_onecall());
}

TEST_F(UTILS_Expectations, signal_onecallUnLockFailed)
{
    FailUnlockingIn(1);
    utils::Expectations expect;
    EXPECT_FALSE(expect.signal_onecall());
}



TEST_F(UTILS_Expectations, broadcast_onecallLockFailed)
{
    FailLockingIn(1);
    utils::Expectations expect;
    EXPECT_FALSE(expect.broadcast_onecall());
}

TEST_F(UTILS_Expectations, broadcast_onecallCondSignalFailed)
{
    FailCondBroadcastIn(1);
    utils::Expectations expect;
    EXPECT_FALSE(expect.broadcast_onecall());
}

TEST_F(UTILS_Expectations, broadcast_onecallUnLockFailed)
{
    FailUnlockingIn(1);
    utils::Expectations expect;
    EXPECT_FALSE(expect.broadcast_onecall());
}

TEST_F(UTILS_Expectations, start_waitingLockFailed)
{
    FailLockingIn(1);
    utils::Expectations expect;
    EXPECT_EQ(expect.start_waiting(1u, nullptr), utils::Expectations::Result::ERROR);
}

TEST_F(UTILS_Expectations, start_waitingUnLockFailed)
{
    FailUnlockingIn(1);
    utils::Expectations expect;
    EXPECT_EQ(expect.start_waiting(1u, nullptr), utils::Expectations::Result::ERROR);
}

TEST_F(UTILS_Expectations, start_waitingGetTimeFailed)
{
    FailGetTimeIn(1);
    utils::Expectations expect;
    EXPECT_EQ(expect.start_waiting(1u, nullptr), utils::Expectations::Result::ERROR);
}

TEST_F(UTILS_Expectations, start_waitingAbsLockFailed)
{
    FailLockingIn(1);
    utils::Expectations expect;
    utils::Time time{1u};
    EXPECT_EQ(expect.start_waiting(time, nullptr), utils::Expectations::Result::ERROR);
}

TEST_F(UTILS_Expectations, start_waitingAbsUnLockFailed)
{
    FailUnlockingIn(1);
    utils::Expectations expect;
    utils::Time time{1u};
    EXPECT_EQ(expect.start_waiting(time, nullptr), utils::Expectations::Result::ERROR);
}

TEST_F(UTILS_Expectations, start_waitingAbs)
{
    utils::Expectations expect;
    utils::Time time{1u};
    EXPECT_EQ(expect.start_waiting(time, nullptr), utils::Expectations::Result::TIMEOUT);
}

TEST_F(UTILS_Expectations, start_waitingMSEC_MAX)
{
    utils::Expectations expect;
    EXPECT_EQ(expect.start_waiting(utils::Time::MSEC_MAX, nullptr), utils::Expectations::Result::ERROR);
}

TEST_F(UTILS_Expectations, start_waitingConditionNotNullptr)
{
    utils::Expectations expect;
    utils::Time time{1u};
    EXPECT_EQ(expect.start_waiting(time, &expect), utils::Expectations::Result::TIMEOUT);
    EXPECT_EQ(expect.start_waiting(1u, &expect), utils::Expectations::Result::TIMEOUT);

}

TEST_F(UTILS_Expectations, wait_foreverLockFailed)
{
    FailLockingIn(1);
    utils::Expectations expect;
    utils::Time time{1u};
    EXPECT_EQ(expect.wait_forever(nullptr), false);
}

TEST_F(UTILS_Expectations, wait_foreverUnLockFailed)
{
    utils::Expectations expect;
    expect.signal_onecall();

    FailUnlockingIn(1);
    utils::Time time{1u};
    EXPECT_EQ(expect.wait_forever(nullptr), false);
}

TEST_F(UTILS_Expectations, wait_foreverCondWaitFailed)
{
    utils::Expectations expect;
    utils::Time time{1u};
    FailCondWaitIn(1);
    EXPECT_EQ(expect.wait_forever(nullptr), false);
}

TEST_F(UTILS_Expectations, start_waiting_internalCondWaitFailed)
{
    utils::Expectations expect;
    FailCondWaitIn(1);
    EXPECT_EQ(expect.start_waiting_internal(nullptr), false);

    FailCondWaitIn(1);
    EXPECT_EQ(expect.start_waiting_internal(&expect), false);
}

TEST_F(UTILS_Expectations, start_waiting_internalCondTimeWaitFailed)
{
    utils::Expectations expect;
    utils::Time time{1u};
    FailCondTimedWaitIn(1);
    EXPECT_EQ(expect.start_waiting_internal(time, nullptr), utils::Expectations::Result::ERROR);
}

TEST_F(UTILS_Expectations, start_waiting_internalTimeout)
{
    utils::Expectations expect;
    utils::Time time{1u};
    FailCondTimedWaitIn(1, ETIMEDOUT);
    EXPECT_EQ(expect.start_waiting_internal(time, nullptr), utils::Expectations::Result::TIMEOUT);
}

TEST_F(UTILS_Expectations, start_waiting_internalOK)
{
    utils::Expectations expect;
    utils::Time time{1u};
    FailCondTimedWaitIn(1, 0);
    EXPECT_EQ(expect.start_waiting_internal(time, nullptr), utils::Expectations::Result::TIMEOUT);
}

TEST_F(UTILS_Expectations, increment_byLockFailed)
{
    utils::Expectations expect;
    FailLockingIn(1);
    EXPECT_EQ(expect.increment_by(1), false);
}

TEST_F(UTILS_Expectations, increment_byUnLockFailed)
{
    utils::Expectations expect;
    FailUnlockingIn(1);
    EXPECT_EQ(expect.increment_by(1), false);
}

TEST_F(UTILS_Expectations, increment_byOK)
{
    utils::Expectations expect;
    EXPECT_EQ(expect.increment_by(1), true);
}

} // namespace testing
} // namespace prd
