//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/phmrecoveryaction_UT/phmrecoveryaction_UT.cpp
/// @brief     unit test for phmrecoveryaction
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>
// The below code is a copy from the generated file "sern_rb_stm.cpp" which is located
// under _build/_gen/ara/phm/recovery_action/InstanceSpecifier. But even with a cmake
// dependency of this unit test to the generator call of vrteb_generate_phm() the
// file "sern_rb_stm.cpp" is not generated at the time the related CMakeLists.txt
// file calls the stm_unittest() build function. So for the moment we use the below
// copy/paste code from "sern_rb_stm.cpp".
#include "ara/core/instance_specifier.h"
ara::core::StringView psp_portInstancePath("rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_phm/pSP_Port");
ara::core::InstanceSpecifier psp_portInstance = ara::core::InstanceSpecifier::Create(psp_portInstancePath).Value();

#define private public
#define protected public
#include "extras/plugins/phm/phmrecoveryaction/phmrecoveryaction.cpp"
#undef protected
#undef public

// Mocks imported from "stm-generic-lib" package
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
// Mocks imported from "phm-recovery-lib" package
#include "ara/core/mock_abort.hpp"
#include "ara/exec/mock_functiongroup.hpp"
#include "ara/phm/MockRecoveryAction.hpp"
#include "bosch/vrte/stm/fgm/mock_functiongroup.hpp"
#include "bosch/vrte/stm/mock_event.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"
#include "bosch/vrte/stm/mock_thread.hpp"

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;

using namespace bosch::vrte::stm;

/// @defgroup PhmRecoveryAction_Test PhmRecoveryAction unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: PhmRecoveryAction_UT
///     :id: TS_UNIT_PhmRecoveryAction_UT
///     :tags: test_req_based, test_interface, test_boundary
///
///     Tests addToWaitList, removeFromWaitList, findInWaitList, RecoveryHandleAsync, RecoveryHandler, acceptEventFromEh
///     and handleEvent functions of phmrecoveryaction class for OK and NOK scenarios
///
///     .. doxygengroup:: PhmRecoveryAction_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class PhmRecoveryAction_UT : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(::testing::AnyNumber());
        EXPECT_CALL(*g_mockCEventLoop, start()).Times(::testing::AnyNumber());
    }

    void ConstructorExpectation()
    {
        // Setup mock for ara::phm::RecoveryAction. The global mock pointer ara::phm::s_mockRecoveryActionPtr
        // can be found in file "ara/phm/MockRecoveryAction.hpp" of the "phm-recovery-lib" package.
        m_recoveryAction                  = std::make_shared<ara::phm::MockRecoveryAction>(psp_portInstance);
        ara::phm::s_mockRecoveryActionPtr = m_recoveryAction;

        EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
        EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
            .WillOnce(Return(EStdReturnType::OK));

        EXPECT_CALL(*m_recoveryAction, Offer());
        EXPECT_CALL(*m_recoveryAction, StopOffer());
    }
    // Mock objects
    std::shared_ptr<ara::phm::MockRecoveryAction>         m_recoveryAction;
    eh::CIEventHandlerMockDelegate                        m_eh;
    bosch::vrte::stm::ecucfg::CIConfigManagerMockDelegate m_configManager;
};

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: constructor_WithoutError**
///
/// Description:
///       successful constructor
/// Expected Result:
///       no error expected
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, constructor_WithoutError)
{
    auto recoveryAction               = std::make_shared<ara::phm::MockRecoveryAction>(psp_portInstance);
    ara::phm::s_mockRecoveryActionPtr = recoveryAction;

    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));

    EXPECT_CALL(*recoveryAction, Offer()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*recoveryAction, StopOffer());

    eh::CPhmRecoveryAction phmRecoveryActionTest(psp_portInstance, m_eh, m_configManager);
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: constructor_WithOfferError**
///
/// Description:
///       constructor with raising an offer error
/// Expected Result:
///       error is traced. Unfortunately errors cannot be handled in constructors without
/// exceptions
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, constructor_WithOfferError)
{
    auto recoveryAction               = std::make_shared<ara::phm::MockRecoveryAction>(psp_portInstance);
    ara::phm::s_mockRecoveryActionPtr = recoveryAction;

    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));

    EXPECT_CALL(*recoveryAction, Offer())
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    EXPECT_CALL(*recoveryAction, StopOffer());

    eh::CPhmRecoveryAction phmRecoveryActionTest(psp_portInstance, m_eh, m_configManager);
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: addToWaitList_Success**
///
/// Description:
///       add element to waitlist that does not exists before
/// Expected Result:
///       valid "waitElement" is returned
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, addToWaitList_Success)
{
    ConstructorExpectation();
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    auto                   promisePtr = phmRecoveryAction.addToWaitList("DefaultFG;1");
    EXPECT_TRUE(promisePtr);
    EXPECT_FALSE(promisePtr->get_future().is_ready());
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: addToWaitList_Failure**
///
/// Description:
///       add element to waitlist that exists before
/// Expected Result:
///       invalid "waitElement" is returned
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, addToWaitList_Failure)
{
    ConstructorExpectation();
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    auto                   promisePtr = phmRecoveryAction.addToWaitList("DefaultFG;1");
    EXPECT_TRUE(promisePtr);
    promisePtr = phmRecoveryAction.addToWaitList("DefaultFG;1");
    EXPECT_FALSE(promisePtr);
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: removeFromWaitList_Success**
///
/// Description:
///       remove element from waitlist that exists before
/// Expected Result:
///       waitlist is empty
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, removeFromWaitList_Success)
{
    ConstructorExpectation();
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    auto                   promisePtr = phmRecoveryAction.addToWaitList("DefaultFG;1");
    EXPECT_TRUE(promisePtr);
    phmRecoveryAction.removeFromWaitList("DefaultFG;1");
    EXPECT_EQ(phmRecoveryAction.m_wait_list.size(), 0U);
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: removeFromWaitList_Failure**
///
/// Description:
///       remove element from waitlist that does not exists before
/// Expected Result:
///       waitlist is not empty
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, removeFromWaitList_Failure)
{
    ConstructorExpectation();
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    auto                   promisePtr = phmRecoveryAction.addToWaitList("DefaultFG;1");
    EXPECT_TRUE(promisePtr);
    phmRecoveryAction.removeFromWaitList("WrongFG;1");
    EXPECT_NE(phmRecoveryAction.m_wait_list.size(), 0U);
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: findInWaitList_Success**
///
/// Description:
///       find element in waitlist that exists before
/// Expected Result:
///       returned value is valid
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, findInWaitList_Success)
{
    ConstructorExpectation();
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    auto                   promisePtr = phmRecoveryAction.addToWaitList("DefaultFG;1");
    EXPECT_TRUE(promisePtr);
    auto foundPromisePtr = phmRecoveryAction.findInWaitList("DefaultFG;1");
    EXPECT_TRUE(foundPromisePtr);
    EXPECT_FALSE(foundPromisePtr->get_future().is_ready());
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: findInWaitList_Failure**
///
/// Description:
///       find element in waitlist that does not exists before
/// Expected Result:
///       returned value is invalid
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, findInWaitList_Failure)
{
    ConstructorExpectation();
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    auto                   promisePtr = phmRecoveryAction.addToWaitList("DefaultFG;1");
    EXPECT_TRUE(promisePtr);
    auto foundPromisePtr = phmRecoveryAction.findInWaitList("WrongFG;1");
    EXPECT_FALSE(foundPromisePtr);
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:
/// RecoveryHandlerAsync__WithDefaultFGAndExecutionError1__ExecutionErrorEventWithDefaultFGAndExecutionError1IsSentToFGM**
///
/// Description:
///       call recoveryhandlerasync with "DefaultFG" and error "1" without any errors
/// Expected Result:
///       execution success
///
/// @endverbatim

TEST_F(
    PhmRecoveryAction_UT,
    RecoveryHandlerAsync__WithDefaultFGAndExecutionError1__ExecutionErrorEventWithDefaultFGAndExecutionError1IsSentToFGM)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);

    auto                           fg      = ara::exec::FunctionGroup::Create("DefaultFG");
    ara::exec::ExecutionError      errCode = 1U;
    ara::exec::ExecutionErrorEvent errEvent{errCode, std::move(fg).Value()};

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT, bosch::vrte::stm::String("DefaultFG;1")))
        .Times(1);
    auto resultFuture = phmRecoveryAction.RecoveryHandlerAsync(errEvent, ara::phm::TypeOfSupervision::AliveSupervision);
    EXPECT_FALSE(resultFuture.is_ready());
    EXPECT_NE(phmRecoveryAction.findInWaitList("DefaultFG;1"), nullptr);
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:
/// RecoveryHandlerAsync__WithDefaultFGAndExecutionError1__ExecutionErrorEventWithDefaultFGAndExecutionError1IsSentToFGM_elementInWaitList**
///
/// Description:
///       call recoveryhandlerasync with "DefaultFG" and error "1", but element is already in wait
/// list
/// Expected Result:
///       no event is fired, request is responded
///
/// @endverbatim

TEST_F(
    PhmRecoveryAction_UT,
    RecoveryHandlerAsync__WithDefaultFGAndExecutionError1__ExecutionErrorEventWithDefaultFGAndExecutionError1IsSentToFGM_elementInWaitList)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    auto                   promisePtr = phmRecoveryAction.addToWaitList("DefaultFG;1");

    auto                           fg      = ara::exec::FunctionGroup::Create("DefaultFG");
    ara::exec::ExecutionError      errCode = 1U;
    ara::exec::ExecutionErrorEvent errEvent{errCode, std::move(fg).Value()};

    auto resultFuture = phmRecoveryAction.RecoveryHandlerAsync(errEvent, ara::phm::TypeOfSupervision::AliveSupervision);
    EXPECT_TRUE(resultFuture.is_ready());
    if (resultFuture.is_ready())
    {
        EXPECT_FALSE(resultFuture.get());
    }
    EXPECT_FALSE(promisePtr->get_future().is_ready());
    EXPECT_NE(phmRecoveryAction.findInWaitList("DefaultFG;1"), nullptr);
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:
/// RecoveryHandlerAsync__WithDefaultFGAndExecutionError1__CompletedPromiseListIsInitiallyNonEmpty_ListIsCleared**
///
/// Description:
///       call recoveryhandlerasync with "DefaultFG" when completed promise list is non-empty
/// (workaround for PWI #61844)
/// Expected Result:
///       completed promise list is cleared
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT,
       RecoveryHandlerAsync__WithDefaultFGAndExecutionError1__CompletedPromiseListIsInitiallyNonEmpty_ListIsCleared)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    auto                   promisePtr = phmRecoveryAction.addToWaitList("PlatformFG;1");

    auto                           fg      = ara::exec::FunctionGroup::Create("DefaultFG");
    ara::exec::ExecutionError      errCode = 1U;
    ara::exec::ExecutionErrorEvent errEvent{errCode, std::move(fg).Value()};

    phmRecoveryAction.removeFromWaitList(bosch::vrte::stm::String("PlatformFG;1"));
    phmRecoveryAction.m_completed_list.push_back(promisePtr);

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT, bosch::vrte::stm::String("DefaultFG;1")))
        .Times(1);
    auto resultFuture = phmRecoveryAction.RecoveryHandlerAsync(errEvent, ara::phm::TypeOfSupervision::AliveSupervision);
    EXPECT_TRUE(phmRecoveryAction.m_completed_list.empty());
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: RecoveryHandler__doNothing**
///
/// Description:
///       call obsolete recoveryhandler with "DefaultFG" and error "1" without default "Off" action
/// Expected Result:
///       no action is taken
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, RecoveryHandler__doNothing)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);

    auto                           fg      = ara::exec::FunctionGroup::Create("DefaultFG");
    ara::exec::ExecutionError      errCode = 1U;
    ara::exec::ExecutionErrorEvent errEvent{errCode, std::move(fg).Value()};

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT, bosch::vrte::stm::String("DefaultFG;1")))
        .Times(0);
    phmRecoveryAction.RecoveryHandler(errEvent, ara::phm::TypeOfSupervision::AliveSupervision);
    EXPECT_EQ(phmRecoveryAction.m_wait_list.size(), 0U);
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: acceptEventFromEh**
///
/// Description:
///       call "acceptEventFromEh"
/// Expected Result:
///       event will be pushed to "m_events"
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, acceptEventFromEh)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    EXPECT_CALL(*g_mockCEventLoop, push(EV_SH_ALIVE_TOKEN, bosch::vrte::stm::String("DefaultFg;Off"))).Times(1);
    phmRecoveryAction.acceptEventFromEh(EV_SH_ALIVE_TOKEN, "DefaultFg;Off");
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEvent__WithUnknownEvent**
///
/// Description:
///       call "handleEvent" with unknown event
/// Expected Result:
///       event will be ignored
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, handleEvent__WithUnknownEvent)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    phmRecoveryAction.handleEvent(0xffffffffffffffffULL, "");
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEvent__WithAliveToken**
///
/// Description:
///       call "handleEvent" with "EV_SH_ALIVE_TOKEN"
/// Expected Result:
///       "acceptEvent" with "EV_SH_ALIVE_TOKEN_RESPONSE" will be called
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, handleEvent__WithAliveToken)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, _)).Times(1);
    phmRecoveryAction.handleEvent(EV_SH_ALIVE_TOKEN, "");
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEvent__WithStaterSuccessNotWaitingforName**
///
/// Description:
///       call "handleEvent" with "EV_FGM_SET_FG_STATE_SUCCESS" with function group not expected
/// Expected Result:
///       event will be ignored
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, handleEvent__WithStaterSuccessNotWaitingforName)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    phmRecoveryAction.handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEvent__WithRecoveryActionSuccess**
///
/// Description:
///       call "handleEvent" with "EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS" with expected function group
/// and error code
/// Expected Result:
///       promise for the waiting "RecoveryHandler" will be set to true
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, handleEvent__WithRecoveryActionSuccess)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    auto                   promisePtr   = phmRecoveryAction.addToWaitList("DefaultFG;1");
    auto                   resultFuture = promisePtr->get_future();
    EXPECT_FALSE(resultFuture.is_ready());
    phmRecoveryAction.handleEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS, "DefaultFG;1");
    EXPECT_TRUE(resultFuture.is_ready());
    if (resultFuture.is_ready())
    {
        EXPECT_TRUE(resultFuture.get());
    }
    EXPECT_EQ(phmRecoveryAction.m_wait_list.size(), 0U);
    EXPECT_EQ(phmRecoveryAction.m_completed_list.size(), 1U);
    EXPECT_EQ(phmRecoveryAction.m_completed_list.front(), promisePtr);
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEvent__WithRecoveryActionFailure**
///
/// Description:
///       call "handleEvent" with "EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED" with function group and error
/// code
/// Expected Result:
///       promise for the waiting "RecoveryHandler" will be set to false
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, handleEvent__WithRecoveryActionFailure)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    auto                   promisePtr   = phmRecoveryAction.addToWaitList("DefaultFG;1");
    auto                   resultFuture = promisePtr->get_future();
    EXPECT_FALSE(resultFuture.is_ready());
    phmRecoveryAction.handleEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED, "DefaultFG;1");
    EXPECT_TRUE(resultFuture.is_ready());
    if (resultFuture.is_ready())
    {
        EXPECT_FALSE(resultFuture.get());
    }
    EXPECT_EQ(phmRecoveryAction.m_wait_list.size(), 0U);
    EXPECT_EQ(phmRecoveryAction.m_completed_list.size(), 1U);
    EXPECT_EQ(phmRecoveryAction.m_completed_list.front(), promisePtr);
}

/// @addtogroup PhmRecoveryAction_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEvent__WithRecoveryActionSuccess_UnexpectedErrorCode**
///
/// Description:
///       call "handleEvent" with "EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS" with expected function group
/// but different error code
/// Expected Result:
///       No action
///
/// @endverbatim

TEST_F(PhmRecoveryAction_UT, handleEvent__WithRecoveryActionSuccess_UnexpectedErrorCode)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    auto                   promisePtr   = phmRecoveryAction.addToWaitList("DefaultFG;1");
    auto                   resultFuture = promisePtr->get_future();
    EXPECT_FALSE(resultFuture.is_ready());
    phmRecoveryAction.handleEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS, "DefaultFG;0");
    EXPECT_FALSE(resultFuture.is_ready());
}
