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

#define private public

#include "em/StartupStateStarter.hpp"
#include "em_base/ExecutionManagerBase.hpp"

#include "mocks/Mock_Expectations.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IFuncGroup.hpp"
#include "mocks/Mock_IFuncGroupUniqueIdTranslator.hpp"
#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"

namespace exm
{
namespace testing
{
using ::testing::DoAll;
/// @brief Test fixture for EM_Full unit testing

/// @page StartupStateStarter_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: StartupStateStarter_UT
///      :id: TS_UT_StartupStateStarter
///      :status: accepted
///      :tests: SC_EXM_EM_FULL
///
///      **Test Scope**
///
///           This unit test case is to verify the startup state transition of the process.
///
///      **Test Design**
///
///          Google test with mocked interfaces for StartupStateStarter_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: StartupStateStarter_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    StartupStateStarter_UT
class StartupStateStarter_UT : public ::testing::Test
{
public:
    StartupStateStarter_UT()
        : m_waitForStartup(), m_icriterror(), startupStarter(new em::StartupStateStarter(m_waitForStartup, m_icriterror)), m_timeServer(), m_translator(), m_fgm()
    {
    }
    virtual ~StartupStateStarter_UT()
    {
        delete startupStarter;
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        ::testing::Mock::VerifyAndClearExpectations(&m_icriterror);
        ::testing::Mock::VerifyAndClearExpectations(&m_timeServer);
        ::testing::Mock::VerifyAndClearExpectations(&m_translator);
        ::testing::Mock::VerifyAndClearExpectations(&m_fgm);
        ::testing::Mock::VerifyAndClearExpectations(&m_timeout);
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
    }

    Mock_Expectations m_waitForStartup;
    Mock_ICriticalError m_icriterror;

    em::StartupStateStarter* startupStarter;

    Mock_ITimeoutServer m_timeServer;
    Mock_IFuncGroupUniqueIdTranslator m_translator;
    ::testing::NiceMock<Mock_IFuncGroup> m_fgm;
    ::testing::NiceMock<Mock_ITimeout> m_timeout;
};

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition fails on 'GetNew'**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_FailsOnGetNew)
{
    EXPECT_CALL(m_timeServer, GetNew(::testing::NotNull()))
        .WillOnce(DoAll(::testing::SetArgPointee<0>(&m_timeout), ::testing::Return(StdReturnType::GENERAL_ERROR)));

    EXPECT_CALL(m_translator, GetFuncGroupId(::testing::_))
        .Times(0);
    EXPECT_CALL(m_translator, GetFuncGroupStateId(::testing::_, ::testing::_))
        .Times(0);
    EXPECT_CALL(m_timeout, Start(::testing::_, ::testing::_, ::testing::_))
        .Times(0);
    EXPECT_CALL(m_fgm, SetState(::testing::_, ::testing::_, ::testing::_))
        .Times(0);

    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition fails on 'GetFuncGroupId'**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_FailsOnGetFuncGroupId)
{
    startupStarter->timeout = &m_timeout;

    EXPECT_CALL(m_timeServer, GetNew(::testing::NotNull()))
        .Times(0);

    EXPECT_CALL(m_translator, GetFuncGroupId(::testing::_))
        .WillOnce(::testing::Return(FuncGroupId::INVALID));

    EXPECT_CALL(m_translator, GetFuncGroupStateId(::testing::_, ::testing::_))
        .Times(0);
    EXPECT_CALL(m_timeout, Start(::testing::_, ::testing::_, ::testing::_))
        .Times(0);
    EXPECT_CALL(m_fgm, SetState(::testing::_, ::testing::_, ::testing::_))
        .Times(0);

    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition fails on 'GetFuncGroupStateId'**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_FailsOnGetFuncGroupStateId)
{
    EXPECT_CALL(m_timeServer, GetNew(::testing::NotNull()))
        .WillOnce(DoAll(::testing::SetArgPointee<0>(&m_timeout), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(m_translator, GetFuncGroupId(::testing::_))
        .WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(m_translator, GetFuncGroupStateId(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(FuncGroupStateId::INVALID));

    EXPECT_CALL(m_timeout, Start(::testing::_, ::testing::_, ::testing::_))
        .Times(0);
    EXPECT_CALL(m_fgm, SetState(::testing::_, ::testing::_, ::testing::_))
        .Times(0);

    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition fails on 'Start'**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_FailsOnStart)
{
    EXPECT_CALL(m_timeServer, GetNew(::testing::NotNull()))
        .WillOnce(DoAll(::testing::SetArgPointee<0>(&m_timeout), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(m_translator, GetFuncGroupId(::testing::_))
        .WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));
    EXPECT_CALL(m_translator, GetFuncGroupStateId(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(FuncGroupStateId::INTRANSITION));

    EXPECT_CALL(m_timeout, Start(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(m_fgm, SetState(::testing::_, ::testing::_, ::testing::_))
        .Times(0);

    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition fails on 'SetState'**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_FailsOnSetState)
{
    EXPECT_CALL(m_timeServer, GetNew(::testing::NotNull()))
        .WillOnce(DoAll(::testing::SetArgPointee<0>(&m_timeout), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(m_translator, GetFuncGroupId(::testing::_))
        .WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));
    EXPECT_CALL(m_translator, GetFuncGroupStateId(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(FuncGroupStateId::INTRANSITION));
    EXPECT_CALL(m_timeout, Start(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(m_fgm, SetState(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition succeeds**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_Succeeds)
{
    EXPECT_CALL(m_timeServer, GetNew(::testing::NotNull()))
        .WillOnce(DoAll(::testing::SetArgPointee<0>(&m_timeout), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(m_translator, GetFuncGroupId(::testing::_))
        .WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));
    EXPECT_CALL(m_translator, GetFuncGroupStateId(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(FuncGroupStateId::INTRANSITION));
    EXPECT_CALL(m_timeout, Start(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(m_fgm, SetState(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::OK));

    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupStateChanged error due to machineStateId**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, FuncGroupStateChanged_ErrorDueTomachineStateId)
{
    startupStarter->timeout = &m_timeout;

    startupStarter->machineStateId = FuncGroupId::FIRST_VALID_ID;
    startupStarter->startupStateId = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::INVALID_STATE))
        .Times(1);
    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::GENERAL_ERROR))
        .Times(0);

    EXPECT_CALL(m_timeout, Cancel())
        .WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(m_waitForStartup, BroadcastOneCall())
        .WillOnce(::testing::Return(StdReturnType::OK));

    startupStarter->FuncGroupStateChanged(FuncGroupId::INVALID, FuncGroupStateId::FIRST_VALID_ID);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupStateChanged error due to startupStateId**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, FuncGroupStateChanged_ErrorDueTostartupStateId)
{
    startupStarter->timeout = &m_timeout;

    startupStarter->machineStateId = FuncGroupId::FIRST_VALID_ID;
    startupStarter->startupStateId = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::INVALID_STATE))
        .Times(1);
    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::GENERAL_ERROR))
        .Times(0);

    EXPECT_CALL(m_timeout, Cancel())
        .WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(m_waitForStartup, BroadcastOneCall())
        .WillOnce(::testing::Return(StdReturnType::OK));

    startupStarter->FuncGroupStateChanged(FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::INVALID);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupStateChanged error due to Cancel**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, FuncGroupStateChanged_ErrorDueToCancel)
{
    startupStarter->timeout = &m_timeout;

    startupStarter->machineStateId = FuncGroupId::FIRST_VALID_ID;
    startupStarter->startupStateId = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::INVALID_STATE))
        .Times(0);
    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::GENERAL_ERROR))
        .Times(1);

    EXPECT_CALL(m_timeout, Cancel())
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_CALL(m_waitForStartup, BroadcastOneCall())
        .WillOnce(::testing::Return(StdReturnType::OK));

    startupStarter->FuncGroupStateChanged(FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupStateChanged error due to BroadcastOneCall**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, FuncGroupStateChanged_ErrorDueBroadcastOneCall)
{
    startupStarter->timeout = &m_timeout;

    startupStarter->machineStateId = FuncGroupId::FIRST_VALID_ID;
    startupStarter->startupStateId = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::INVALID_STATE))
        .Times(1);
    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::GENERAL_ERROR))
        .Times(0);

    EXPECT_CALL(m_timeout, Cancel())
        .WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(m_waitForStartup, BroadcastOneCall())
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    startupStarter->FuncGroupStateChanged(FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call TimeoutNotification**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, TimeoutNotification_Called)
{
    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::TIMEOUT))
        .Times(1);

    startupStarter->TimeoutNotification(nullptr);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call Destructor**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, Destructor)
{
    Mock_Expectations m_expec;
    Mock_ICriticalError m_err;
    em::StartupStateStarter* stStSt = new em::StartupStateStarter(m_expec, m_err);
    delete stStSt;
}

} // testing
} // exm
