//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */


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
    T_IProcHelper ()
    {
    }

    virtual ~T_IProcHelper ()
    {
    }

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
};
}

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
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of StateNotification_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for StateNotification_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: StateNotification_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    StateNotification_UT
class StateNotification_UT: public ::testing::Test
{
public:

    StateNotification_UT() :
        m_error()
    {
    }

    virtual ~StateNotification_UT()
    {
    }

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

    Mock_ICriticalError         m_error;

    prd::StateNotification*     stntf;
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

    StdReturnType rv = stntf->Send(appid, type);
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

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR))
    .Times(1);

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

    EXPECT_CALL(m_error, report(rep::ICriticalError::CriticalError::GENERAL_ERROR))
    .Times(1);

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

}   // testing
}   // exm
