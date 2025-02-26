//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file      Expectations_UT.cpp
/// @brief     UTILS Test Cases for Expectations
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Pankaj Kumar Misra
/// @remarks   to be changed by user: no <BR>
///            platform dependent:    no
///

#include "gtest/gtest.h"
#include "utils/Expectations.hpp"
#include "utils/StdReturnType.hpp"
#include "function_replacement/CondVar.hpp"
#include "function_replacement/Mutex.hpp"
#include "function_replacement/Time.hpp"
#include "TestMacros.hpp"
#include <pthread.h>
#include <atomic>
#include "UnrecoverableStateAccessor.hpp"

namespace exm
{
utils::Expectations expectationsTest;
std::atomic<int> n_of_signals;
std::atomic<int> n_of_sig_threads;

namespace testing
{
/// @brief Fixture for Expectations unit testing
///
/// @page Expectations_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Expectations_UT
///      :id: TS_UT_Expectations
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This test is focusing on Expectations class.
///
///      **Test Design**
///
///         Google test for Expectations class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                        |
///         +=====================+==============+=====================================+=================================================================+
///         | new_ms_time         | Valid        | [INT16_MIN <= 1 <= INT16_MAX]       | | INT16_MIN: `Inc_Exp_BoundaryMIN`_                             |
///         |                     |              |                                     | | 1: `Inc_Exp`_                                                 |
///         |                     |              |                                     | | INT16_MAX: `Inc_Exp_BoundaryMAX`_                             |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: Expectations_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    Expectations_UT
class Expectations_UT : public ::testing::Test
{
public:
    /// @brief Component Under Test
    utils::Expectations expectations;

    /*! \brief  Sets up the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::SetUpTestCase() before running the first
     * test in test case Foo.  Hence a sub-class can define its own
     * SetUpTestCase() method to shadow the one defined in the super class
     */
    static void SetUpTestCase()
    {
        static pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> unrecoverableStateHolder{pipc_sa::utils::StringView(exm::utils::UNRECOVERABLE_STATE_NAME)};
        unrecoverableStateHolder.create(0240U); // 0240 = write, read permission
    }


    /// @brief Wrapper Thread function which sends appropriate number of signals
    static void* signaler_thread(void* arg)
    {
        Expectations_UT* self = static_cast<Expectations_UT*>(arg);

        self->signaler(n_of_signals / n_of_sig_threads);

        return nullptr;
    }

    /// @brief Wrapper Thread function which sends appropriate number of broadcast signals
    static void* sig_broadcaster_thread(void* arg)
    {
        Expectations_UT* self = static_cast<Expectations_UT*>(arg);

        self->sig_broadcaster(n_of_signals / n_of_sig_threads);

        return nullptr;
    }

    /// @brief Wrapper Thread function which waits till number of expectations are zero.
    static void* waiter_thread(void* arg)
    {
        Expectations_UT* self = static_cast<Expectations_UT*>(arg);

        self->waiter();
        return nullptr;
    }

    /// @brief function which sends number of signals to reduce number of expectations
    void signaler(int n_signals)
    {
        // this is signaler functions which signals.
        StdReturnType rv = StdReturnType::OK;
        while (n_signals > 0)
        {
            n_signals--;
            rv = expectationsTest.SignalOneCall();
            ASSERT_EQ(rv, StdReturnType::OK);
        }
    }

    /// @brief function which broadcasts number of signals to reduce number of expectations
    void sig_broadcaster(int n_signals)
    {
        // this is signaler functions which signals once.
        StdReturnType rv = StdReturnType::OK;

        while (n_signals > 0)
        {
            n_signals--;
            rv = expectationsTest.BroadcastOneCall();
            ASSERT_EQ(rv, StdReturnType::OK);
        }
    }

    /// @brief function which waits till number of expectations are zero.
    void waiter()
    {
        // Waiter function waits for 100 ms
        StdReturnType rv = StdReturnType::TIMEOUT;

        rv = expectationsTest.StartWaiting(100, nullptr);
        ASSERT_EQ(rv, StdReturnType::OK);
    }

};

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Do nothing. Only call constructor and destructor without creating a thread. Test for fix of PJIF-13896**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, DoNothing)
{
    FailCondDestroyIn(1);
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Increment expectations**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, Inc_Exp)
{
    StdReturnType rv = StdReturnType::OK;
    rv = expectations.IncrementExpectationsBy(2);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Increment expectations boundary test with max value**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, Inc_Exp_BoundaryMAX)
{
    StdReturnType rv = StdReturnType::OK;
    rv = expectations.IncrementExpectationsBy(INT16_MAX);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Increment expectations boundary test with min value**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, Inc_Exp_BoundaryMIN)
{
    StdReturnType rv = StdReturnType::OK;
    rv = expectations.IncrementExpectationsBy(INT16_MIN);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Broadcast the expectation fulfillment**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, Broadcast)
{
    StdReturnType rv = StdReturnType::OK;

    rv = expectations.BroadcastOneCall();
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Signal expectation fulfillment**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, Signal)
{
    StdReturnType rv = StdReturnType::OK;

    rv = expectations.SignalOneCall();
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Wait for expectation fulfillment**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, Wait)
{
    StdReturnType rv = StdReturnType::OK;

    rv = expectations.IncrementExpectationsBy(1);
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = expectations.StartWaiting(10, NULL);
    ASSERT_EQ(rv, StdReturnType::TIMEOUT);

    rv = expectations.SignalOneCall();
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = expectations.StartWaiting(10, NULL);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: 1 thread sends a signal 100 times, 1 thread waits for all expectations**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, One2One)
{
    StdReturnType rv = StdReturnType::OK;
    pthread_t thread1;
    pthread_t thread2;

    n_of_signals = 100;
    n_of_sig_threads = 1;
    rv = expectationsTest.IncrementExpectationsBy(n_of_signals);
    ASSERT_EQ(rv, StdReturnType::OK);

    /*create independent thread which will signal */
    pthread_create(&thread1, nullptr, signaler_thread, this);

    /*create independent thread which will wait */
    pthread_create(&thread2, nullptr, waiter_thread, this);

    pthread_join(thread1, nullptr);
    pthread_join(thread2, nullptr);
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: 1 thread sends a signal 100 times, 4 threads wait for all expectations**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, One2Many)
{
    StdReturnType rv = StdReturnType::OK;
    pthread_t thread1;
    pthread_t thread2, thread3, thread4, thread5;

    n_of_signals = 100;
    n_of_sig_threads = 1;
    rv = expectationsTest.IncrementExpectationsBy(n_of_signals);
    ASSERT_EQ(rv, StdReturnType::OK);

    /*create independent thread which will signal */
    pthread_create(&thread1, nullptr, sig_broadcaster_thread, this);

    /*create independent thread which will wait */
    pthread_create(&thread2, nullptr, waiter_thread, this);

    /*create independent thread which will wait */
    pthread_create(&thread3, nullptr, waiter_thread, this);

    /*create independent thread which will wait */
    pthread_create(&thread4, nullptr, waiter_thread, this);

    /*create independent thread which will wait */
    pthread_create(&thread5, nullptr, waiter_thread, this);

    pthread_join(thread1, nullptr);
    pthread_join(thread2, nullptr);
    pthread_join(thread3, nullptr);
    pthread_join(thread4, nullptr);
    pthread_join(thread5, nullptr);
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: 4 thread sends a signal 100 times, 1 thread waits for all expectations**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, Many2One)
{
    StdReturnType rv = StdReturnType::OK;
    pthread_t thread1;
    pthread_t thread2, thread3, thread4, thread5;

    n_of_signals = 100;
    n_of_sig_threads = 4;
    rv = expectationsTest.IncrementExpectationsBy(n_of_signals);
    ASSERT_EQ(rv, StdReturnType::OK);

    /*create independent thread which will signal */
    pthread_create(&thread1, nullptr, signaler_thread, this);

    /*create independent thread which will signal */
    pthread_create(&thread2, nullptr, signaler_thread, this);

    /*create independent thread which will signal */
    pthread_create(&thread3, nullptr, signaler_thread, this);

    /*create independent thread which will signal */
    pthread_create(&thread4, nullptr, signaler_thread, this);

    /*create independent thread which will wait */
    pthread_create(&thread5, nullptr, waiter_thread, this);

    pthread_join(thread1, nullptr);
    pthread_join(thread2, nullptr);
    pthread_join(thread3, nullptr);
    pthread_join(thread4, nullptr);
    pthread_join(thread5, nullptr);
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: 4 thread sends a broadcast signal 100 times, 4 threads wait for all expectations**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, Many2Many)
{
    StdReturnType rv = StdReturnType::OK;
    pthread_t thread1, thread6, thread7, thread8;
    pthread_t thread2, thread3, thread4, thread5;

    n_of_signals = 100;
    n_of_sig_threads = 4;
    rv = expectationsTest.IncrementExpectationsBy(n_of_signals);
    ASSERT_EQ(rv, StdReturnType::OK);

    /*create independent thread which will signal */
    pthread_create(&thread1, nullptr, sig_broadcaster_thread, this);

    /*create independent thread which will signal */
    pthread_create(&thread2, nullptr, sig_broadcaster_thread, this);

    /*create independent thread which will signal */
    pthread_create(&thread3, nullptr, sig_broadcaster_thread, this);

    /*create independent thread which will signal */
    pthread_create(&thread4, nullptr, sig_broadcaster_thread, this);

    /*create independent thread which will wait */
    pthread_create(&thread5, nullptr, waiter_thread, this);

    /*create independent thread which will wait */
    pthread_create(&thread6, nullptr, waiter_thread, this);

    /*create independent thread which will wait */
    pthread_create(&thread7, nullptr, waiter_thread, this);

    /*create independent thread which will wait */
    pthread_create(&thread8, nullptr, waiter_thread, this);

    pthread_join(thread1, nullptr);
    pthread_join(thread2, nullptr);
    pthread_join(thread3, nullptr);
    pthread_join(thread4, nullptr);
    pthread_join(thread5, nullptr);
    pthread_join(thread6, nullptr);
    pthread_join(thread7, nullptr);
    pthread_join(thread8, nullptr);
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail creation of expectations**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, FailCreation)
{
    FailCondAttrInitIn(1);
    utils::Expectations failedCondAttrInit;
    EXPECT_ERR(failedCondAttrInit.IncrementExpectationsBy(1));

    FailCondAttrSetClockIn(1);
    utils::Expectations failedCondAttrSetClock;
    EXPECT_ERR(failedCondAttrSetClock.IncrementExpectationsBy(1));

    FailCondAttrSetPSharedIn(1);
    utils::Expectations failedCondAttrSetPShared;
    EXPECT_ERR(failedCondAttrSetPShared.IncrementExpectationsBy(1));

    FailCondInitIn(1);
    utils::Expectations failedCondInit;
    EXPECT_ERR(failedCondInit.IncrementExpectationsBy(1));

    EXPECT_ERR(failedCondInit.SignalOneCall());
    EXPECT_ERR(failedCondInit.BroadcastOneCall());
    EXPECT_ERR(failedCondInit.StartWaiting(0, nullptr));
    utils::Time zero(0);
    EXPECT_ERR(failedCondInit.StartWaiting(zero, nullptr));
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Expectations::IncrementExpectationsBy**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, FailIncrementExpectationsBy)
{
    utils::Expectations failedLocking;
    FailLockingIn(1);
    EXPECT_ERR(failedLocking.IncrementExpectationsBy(1));

    utils::Expectations failedUnlocking;
    FailUnlockingIn(1);
    EXPECT_ERR(failedUnlocking.IncrementExpectationsBy(1));
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Expectations::SignalOneCall**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, FailSignalOneCall)
{
    utils::Expectations failedLocking;
    FailLockingIn(1);
    EXPECT_ERR(failedLocking.SignalOneCall());

    utils::Expectations failedCondSignal;
    FailCondSignalIn(1);
    EXPECT_ERR(failedCondSignal.SignalOneCall());

    utils::Expectations failedUnlocking;
    FailUnlockingIn(1);
    EXPECT_ERR(failedUnlocking.SignalOneCall());
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Expectations::BroadcastOneCall**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, FailBroadcastOneCall)
{
    utils::Expectations failedLocking;
    FailLockingIn(1);
    EXPECT_ERR(failedLocking.BroadcastOneCall());

    utils::Expectations failedCondBroadcast;
    FailCondBroadcastIn(1);
    EXPECT_ERR(failedCondBroadcast.BroadcastOneCall());

    utils::Expectations failedUnlocking;
    FailUnlockingIn(1);
    EXPECT_ERR(failedUnlocking.BroadcastOneCall());
}

/// @page Expectations_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail Expectations::StartWaiting**
///
/// @endverbatim
/// @}
TEST_F(Expectations_UT, FailStartWaiting)
{
    utils::Expectations failedLocking;
    FailLockingIn(1);
    EXPECT_ERR(failedLocking.StartWaiting(0, nullptr));

    utils::Expectations failedGetTime;
    FailGetTimeIn(1);
    EXPECT_ERR(failedGetTime.StartWaiting(0, nullptr));

    utils::Expectations failedCondTimedWait;
    ASSERT_OK(failedCondTimedWait.IncrementExpectationsBy(1));
    FailCondTimedWaitIn(1);
    EXPECT_ERR(failedCondTimedWait.StartWaiting(0, nullptr));

    utils::Expectations failedUnlocking;
    FailUnlockingIn(1);
    EXPECT_ERR(failedUnlocking.StartWaiting(0, nullptr));

    utils::Time zero(0);

    utils::Expectations failedLocking2;
    FailLockingIn(1);
    EXPECT_ERR(failedLocking2.StartWaiting(zero, nullptr));

    utils::Expectations failedUnlocking2;
    FailUnlockingIn(1);
    EXPECT_ERR(failedUnlocking2.StartWaiting(zero, nullptr));
}

} // namespace testing
} // namespace exm
