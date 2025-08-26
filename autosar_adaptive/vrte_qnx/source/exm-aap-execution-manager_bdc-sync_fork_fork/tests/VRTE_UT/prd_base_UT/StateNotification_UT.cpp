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
/// @file      StateNotification_UT.cpp
/// @brief     Unit tests for the StateNotification class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"

#define protected public
#define private public

#include "prd_base/StateNotification.hpp"

#include "mocks/Mock_ICriticalError.hpp"

#include "function_replacement/Mutex.hpp"

namespace exm
{

namespace apl
{
class T_IProcHelper : public IProcess
{
public:
    T_IProcHelper() {}

    virtual ~T_IProcHelper() {}

    void running(const AppInstId appid)
    {
        (void)appid;
    }

    void terminating(const AppInstId appid)
    {
        (void)appid;
    }

    void terminated(const AppInstId appid, AppTermState status, const siginfo_t* const errorinfo)
    {
        (void)appid;
        (void)status;
        (void)errorinfo;
    }

    uint8_t GetApplicationState(const AppInstId appid)
    {
        (void)appid;
        return 2;
    }
};
} // namespace apl

namespace testing
{

/// @brief   Fixture for unit testing of StateNotification

/// @page StateNotification_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  StateNotification_UT
///      :id: TS_UT_StateNotification
///      :status: accepted
///      :tests: SC_EXM_PRD_BASE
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
///         This unit test case is to verify the functionalities of StateNotification_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for StateNotification_UT class.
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
///      .. doxygenpage:: StateNotification_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    StateNotification_UT
class StateNotification_UT : public ::testing::Test
{
public:
    StateNotification_UT() : m_error() {}

    virtual ~StateNotification_UT() {}

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        ::testing::Mock::VerifyAndClearExpectations(&m_error);
        stntf = new prd::StateNotification(m_error);
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
        delete stntf;
    }

    Mock_ICriticalError m_error;

    prd::StateNotification* stntf;
};

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start fails due isStarted being already true.**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, Start_failsIsStared)
{
    apl::T_IProcHelper iproc;

    stntf->isStarted = true;
    StdReturnType rv = stntf->Start(iproc);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start fails due to thread already running**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, Start_failsThreadAlreadyRunning)
{
    apl::T_IProcHelper iproc;

    stntf->thread.threadRunning = true;
    StdReturnType rv = stntf->Start(iproc);
    EXPECT_EQ(rv, StdReturnType::GENERAL_ERROR);
    stntf->thread.threadRunning = false;
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Join fails due to thread not being started**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, Join_failsNotStared)
{
    stntf->isStarted = false;
    StdReturnType rv = stntf->Join();
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start fails due to thread already running**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, Join_failsThreadNotRunning)
{
    stntf->isStarted = true;
    stntf->thread.threadRunning = false;
    StdReturnType rv = stntf->Join();
    EXPECT_EQ(rv, StdReturnType::GENERAL_ERROR);
    stntf->isStarted = false;
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Cancel fails due to thread not being started**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, Cancel_failsNotStared)
{
    stntf->isStarted = false;
    StdReturnType rv = stntf->Cancel();
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ReceiveAndNotify fails due to iprocess being nullptr**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, ReceiveAndNotify_IProcessNullptr)
{
    stntf->iprocess = nullptr;
    StdReturnType rv = stntf->ReceiveAndNotify();
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Send fails due to ring.write**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, Send_ringwriteFails)
{
    AppInstId appid = AppInstId::FIRST_VALID_ID;
    prd::StateNotification::Type type = prd::StateNotification::Type::TERMINATING;

    FailLockingIn(1);

    apl::IProcess::AppTermState termState = apl::IProcess::AppTermState::TERM_FAILURE;
    siginfo_t info;
    StdReturnType rv = stntf->Send(appid, type, termState, info);
    ASSERT_EQ(rv, StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: routine fails due to ring.write**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, routine_expectationFails)
{
    stntf->expectation.wasCreated = false;

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR)).Times(1);

    stntf->routine();
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: routine fails due to ReceiveAndNotify**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, routine_ReceiveAndNotifyFails)
{
    stntf->iprocess = nullptr;
    stntf->expectation.SignalOneCall();

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR)).Times(1);

    stntf->routine();
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ReceiveAndNotify handles call to ring.read with insufficient resources**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, ReceiveAndNotify_ringreadInsufficientResources)
{
    apl::T_IProcHelper iproc;
    StdReturnType rv = stntf->Start(iproc);
    ASSERT_EQ(rv, StdReturnType::OK);

    stntf->ring.amountOfData = 0;

    rv = stntf->ReceiveAndNotify();
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ReceiveAndNotify fails due to ring.read failing due to IncrementExpectationsBy failing**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, ReceiveAndNotify_ringreadFails)
{
    apl::T_IProcHelper iproc;
    StdReturnType rv = stntf->Start(iproc);
    ASSERT_EQ(rv, StdReturnType::OK);

    stntf->ring.amountOfData = 10;
    stntf->ring.expect.wasCreated = false;

    rv = stntf->ReceiveAndNotify();
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ReceiveAndNotify fails due to an unknown message type**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, ReceiveAndNotify_UnknownMessageType)
{
    apl::T_IProcHelper iproc;
    StdReturnType rv = stntf->Start(iproc);
    ASSERT_EQ(rv, StdReturnType::OK);

    prd::StateNotification::Message bufmessage;
    bufmessage.type = static_cast<prd::StateNotification::Type>(99);

    stntf->ring.amountOfData = 10;
    stntf->ring.buffer[0] = bufmessage;

    rv = stntf->ReceiveAndNotify();
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check TERMINATING condition in ReceiveAndNotify**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, ReceiveAndNotify_Terminating)
{
    apl::T_IProcHelper iproc;
    StdReturnType rv = stntf->Start(iproc);
    ASSERT_EQ(rv, StdReturnType::OK);

    prd::StateNotification::Message bufmessage;
    bufmessage.type = prd::StateNotification::Type::TERMINATING;

    stntf->ring.amountOfData = 10;
    stntf->ring.buffer[0] = bufmessage;

    rv = stntf->ReceiveAndNotify();
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check RUNNING condition in ReceiveAndNotify**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, ReceiveAndNotify_Running)
{
    apl::T_IProcHelper iproc;
    StdReturnType rv = stntf->Start(iproc);
    ASSERT_EQ(rv, StdReturnType::OK);

    prd::StateNotification::Message bufmessage;
    bufmessage.type = prd::StateNotification::Type::RUNNING;

    stntf->ring.amountOfData = 10;
    stntf->ring.buffer[0] = bufmessage;

    rv = stntf->ReceiveAndNotify();
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check TERMINATED condition in ReceiveAndNotify**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, ReceiveAndNotify_Terminated)
{
    apl::T_IProcHelper iproc;
    StdReturnType rv = stntf->Start(iproc);
    ASSERT_EQ(rv, StdReturnType::OK);

    prd::StateNotification::Message bufmessage;
    bufmessage.type = prd::StateNotification::Type::TERMINATED;

    stntf->ring.amountOfData = 10;
    stntf->ring.buffer[0] = bufmessage;

    rv = stntf->ReceiveAndNotify();
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check UNEXPECTED condition in ReceiveAndNotify**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, ReceiveAndNotify_Unexpected)
{
    apl::T_IProcHelper iproc;
    StdReturnType rv = stntf->Start(iproc);
    ASSERT_EQ(rv, StdReturnType::OK);

    prd::StateNotification::Message bufmessage;
    bufmessage.type = prd::StateNotification::Type::UNEXPECTED;

    stntf->ring.amountOfData = 10;
    stntf->ring.buffer[0] = bufmessage;

    rv = stntf->ReceiveAndNotify();
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page StateNotification_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Assigning same object for increasing coverage**
///
/// @endverbatim
/// @}
TEST_F(StateNotification_UT, AssigningSameMessageObject)
{
    prd::StateNotification::Message tempMessage;
    tempMessage = tempMessage;
}

} // namespace testing
} // namespace exm
