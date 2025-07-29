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
/// @file      TimeoutServerServer_UT.cpp
/// @brief     Unit tests for the TimeoutServer class
/// @author    Arnaud Riess
//====================================================================================

#include "gtest/gtest.h"
#include "utils/TimeoutServer.hpp"
#include "utils/StdReturnType.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include <pthread.h>
#include "TestMacros.hpp"
#include "function_replacement/Mutex.hpp"
#include "function_replacement/Thread.hpp"
#include "function_replacement/Time.hpp"
#include "SesReporter.hpp"

namespace exm
{
namespace testing
{
class TimeoutWrapper
{
public:
    void Start(uint32_t t_)
    {
        t = t_;

        EXPECT_CALL(notif, TimeoutNotification(::testing::_)).WillOnce(::testing::InvokeWithoutArgs(this, &TimeoutWrapper::Check));

        start.Now();

        StdReturnType rv = timeout->Start(t, notif, nullptr);
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    void Check()
    {
        end.Now();

        uint64_t s = start.getMs();
        uint64_t e = end.getMs();
        int64_t d = e - s;

        ASSERT_GE(d, t);
        ASSERT_LE(d, (t + PRECISION_MS));
    }
    static constexpr uint32_t PRECISION_MS = 40;
    uint32_t t;
    utils::ITimeout* timeout;
    utils::Time start;
    utils::Time end;
    Mock_ITimeoutNotificator notif;
};

static constexpr uint32_t MAXTIMEOUTS = 100;
static constexpr uint32_t ZEROTIMEOUT = 0;
static constexpr uint32_t POLLING_MS = 200;

/// @brief   Fixture for unit testing of TimeoutServer

/// @page TimeoutServer_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  TimeoutServer_UT
///      :id: TS_UT_TimeoutServer
///      :status: accepted
///      :tests: SC_EXM_UTILS
///      :tags:
///         test_equi_class,
///         no_test_boundary,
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
///         This unit test case is to verify the functionalities of TimeoutServer class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for TimeoutServer class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: TimeoutServer_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    TimeoutServer_UT
class TimeoutServer_UT : public ::testing::Test
{
public:
    /// \brief UTILS Timeout Test Constructor
    ///
    ///
    TimeoutServer_UT() : timeout_server_max(POLLING_MS), timeout_server_zero(POLLING_MS) {}

    /// \brief UTILS Timeout Test Destructor
    ///
    ///
    ~TimeoutServer_UT()
    {
        // intentionally left blank
    }

    virtual void SetUp()
    {
        StdReturnType rv = StdReturnType::OK;

        rv = timeout_server_max.Start();
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = timeout_server_zero.Start();
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    virtual void TearDown()
    {
        StdReturnType rv = StdReturnType::OK;

        rv = timeout_server_max.cancel();
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = timeout_server_zero.cancel();
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = timeout_server_max.Join();
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = timeout_server_zero.Join();
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    /// \brief Component Under Test
    /// An instance of TimeoutServer for requesting timeout monitoring.
    /// Different MAX_TIMEOUTS template values passed.
    utils::TimeoutServer<MAXTIMEOUTS> timeout_server_max;
    utils::TimeoutServer<ZEROTIMEOUT> timeout_server_zero;

    Mock_ITimeoutNotificator TimeoutNotificatorMock;

    void VerifyAndClearAllExpectations()
    {
        ::testing::Mock::VerifyAndClearExpectations(&TimeoutNotificatorMock);
    }

    void TimeoutFires(uint32_t time)
    {
        int x = 1;
        const uint32_t PRECISION = TimeoutWrapper::PRECISION_MS;
        const uint32_t N_REP = 4;
        StdReturnType rv = StdReturnType::OK;
        ASSERT_GT(time, PRECISION);
        utils::ITimeout* timeout1 = nullptr;
        utils::ITimeout* timeout2 = nullptr;

        EXPECT_CALL(TimeoutNotificatorMock, TimeoutNotification(::testing::_)).Times(0);

        rv = timeout_server_max.GetNew(timeout1);
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = timeout_server_max.GetNew(timeout2);
        ASSERT_EQ(rv, StdReturnType::OK);

        bool test = (timeout1 != timeout2);
        ASSERT_EQ(test, true);

        // we repeat to make sure we can re-use this timeout object
        for (uint32_t i = 0; i < N_REP; i++)
        {
            rv = timeout1->Start(time, TimeoutNotificatorMock, &x);
            ASSERT_EQ(rv, StdReturnType::OK);

            // wait for a bit less than time ms
            usleep((time - PRECISION) * 1000);

            EXPECT_CALL(TimeoutNotificatorMock, TimeoutNotification(::testing::Eq(&x))).Times(1);

            // wait for two times PRECISION ms.
            usleep(2 * PRECISION * 1000);

            rv = timeout1->Cancel();
            ASSERT_NE(rv, StdReturnType::OK);

            VerifyAndClearAllExpectations();
        }
    }
};

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test MAXTIMEOUTS timers with different values**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, TimeWithDifferentValues)
{

    StdReturnType rv = StdReturnType::OK;
    TimeoutWrapper array[MAXTIMEOUTS];

    for (uint32_t i = 0; i < MAXTIMEOUTS; i++)
    {
        rv = timeout_server_max.GetNew(array[i].timeout);
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    uint32_t time = 0;
    for (uint32_t i = 0; i < MAXTIMEOUTS; i++)
    {
        array[i].Start(time);
        time += 2;
    }

    // sleep for long enough
    usleep(500000);
}

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test MAXTIMEOUTS timers with exactly the same value**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, TimeWithSameValues)
{

    StdReturnType rv = StdReturnType::OK;
    TimeoutWrapper array[MAXTIMEOUTS];

    for (uint32_t i = 0; i < MAXTIMEOUTS; i++)
    {
        rv = timeout_server_max.GetNew(array[i].timeout);
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    for (uint32_t i = 0; i < MAXTIMEOUTS; i++)
    {
        array[i].Start(100);
    }

    // sleep for long enough
    usleep(500000);
}

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic creation of Timeout**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, BasicTest_TimeoutDoesntFire)
{
    EXPECT_CALL(TimeoutNotificatorMock, TimeoutNotification(::testing::_)).Times(0);

    StdReturnType rv = StdReturnType::OK;

    utils::ITimeout* timeout1 = nullptr;
    utils::ITimeout* timeout2 = nullptr;

    rv = timeout_server_max.GetNew(timeout1);
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = timeout_server_max.GetNew(timeout2);
    ASSERT_EQ(rv, StdReturnType::OK);

    bool test = (timeout1 != timeout2);
    ASSERT_EQ(test, true);

    rv = timeout1->Start(100, TimeoutNotificatorMock, nullptr);
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = timeout1->Start(100, TimeoutNotificatorMock, nullptr);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    rv = timeout1->Cancel();
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = timeout1->Cancel();
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic creation of Timeout**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, BasicTest_TimeoutFires)
{
    TimeoutFires(POLLING_MS * 2);
    TimeoutFires(POLLING_MS);
    TimeoutFires(POLLING_MS / 2);
}

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TimeoutMAX creation of Timeout**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, TimeoutMAX)
{
    StdReturnType rv = StdReturnType::OK;
    utils::ITimeout* timeout1 = nullptr;
    rv = timeout_server_max.GetNew(timeout1);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TimeoutMAX creation of Timeout**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, TimeoutMAX_PLUS1)
{
    StdReturnType rv = StdReturnType::OK;
    utils::ITimeout* timeout1 = nullptr;

    for (uint32_t i = 0; i < MAXTIMEOUTS; i++)
    {
        rv = timeout_server_max.GetNew(timeout1);
        ASSERT_EQ(rv, StdReturnType::OK);
    }
    rv = timeout_server_max.GetNew(timeout1);
    ASSERT_EQ(rv, StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: TimeoutZERO creation of Timeout**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, TimeoutZERO)
{
    StdReturnType rv = StdReturnType::OK;
    utils::ITimeout* timeout1 = nullptr;

    rv = timeout_server_zero.GetNew(timeout1);
    ASSERT_EQ(rv, StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails GetNew on unstarted TimeOutServer**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, FailsGetNewOnUnstartedTimeOutServer)
{
    utils::TimeoutServer<MAXTIMEOUTS> timeoutUnstarted{POLLING_MS};
    utils::ITimeout* timeout1 = nullptr;
    EXPECT_ERR(timeoutUnstarted.GetNew(timeout1));
}

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails GetNew when locking fails**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, FailsGetNewWhenLockingFails)
{
    utils::TimeoutServer<MAXTIMEOUTS> timeoutServer{POLLING_MS};

    ASSERT_OK(timeoutServer.Start());

    utils::ITimeout* timeout1 = nullptr;
    FailLockingInThreadLocal(1);
    EXPECT_ERR(timeoutServer.GetNew(timeout1));

    // We intentionally don't cancel here, as the mutex is considered broken
    // after the locking failed. However also because it is considered broken,
    // the timeout server thread should cancel itself.
    ASSERT_OK(timeoutServer.Join());
}

// FIXME: Fails GetNew when unlocking fails.
// This is pretty much impossible to test in its current nature as failing to
// unlock marks the mutex as broken, but it is being used on the TimeoutServer
// thread, which deadlocks it, as the Mutex can never actually be unlocked
// again, but the condition variable there wants to acquire the lock again.

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Start If Its Already Started**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, FailsStartIfItsAlreadyStarted)
{
    EXPECT_ERR(timeout_server_zero.Start());
}

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Start When Thread Creation Fails**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, FailsStartWhenThreadCreationFails)
{
    utils::TimeoutServer<MAXTIMEOUTS> timeoutServer{POLLING_MS};
    FailThreadCreateIn(1);
    EXPECT_ERR(timeoutServer.Start());
}

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Join If Its Not Started**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, FailsJoinIfItsNotStarted)
{
    utils::TimeoutServer<MAXTIMEOUTS> timeoutServer{POLLING_MS};
    EXPECT_ERR(timeoutServer.Join());
}

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Join When Join Fails**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, FailsJoinWhenJoinFails)
{
    utils::TimeoutServer<MAXTIMEOUTS> timeoutServer{POLLING_MS};
    ASSERT_OK(timeoutServer.Start());
    EXPECT_OK(timeoutServer.cancel());
    FailThreadJoinIn(1);
    EXPECT_ERR(timeoutServer.Join());
    EXPECT_OK(timeoutServer.Join());
}

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Cancel If Its Not Started**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, FailsCancelIfItsNotStarted)
{
    utils::TimeoutServer<MAXTIMEOUTS> timeoutServer{POLLING_MS};
    EXPECT_ERR(timeoutServer.cancel());
}

/// @page TimeoutServer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test to set object pointer and determine if EM starts**
///
/// @endverbatim
/// @}
TEST_F(TimeoutServer_UT, SesReporterStarted)
{
    uint32_t time =  100;
    utils::TimeoutServer<MAXTIMEOUTS> timeoutServer{POLLING_MS};
    exm::ses::SesReporter  sesReporter;
    exm::ses::SesReporter* sesReporter_p = &sesReporter;
    auto result = timeoutServer.Start(time,sesReporter_p);
    ASSERT_EQ(result, StdReturnType::OK);
    usleep(200000);
}

} // namespace testing
} // namespace exm
