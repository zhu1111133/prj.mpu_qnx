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
#include <mutex>

// The below code is a copy from the generated file "sern_rb_stm.cpp" which is located
// under _build/_gen/ara/phm/recovery_action/InstanceSpecifier. But even with a cmake
// dependency of this unit test to the generator call of vrteb_generate_phm() the
// file "sern_rb_stm.cpp" is not generated at the time the related CMakeLists.txt
// file calls the stm_unittest() build function. So for the moment we use the below
// copy/paste code from "sern_rb_stm.cpp".
#include "ara/core/instance_specifier.h"
ara::core::StringView psp_portInstancePath("rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_phm/pSP_Port");
ara::core::InstanceSpecifier psp_portInstance = ara::core::InstanceSpecifier::Create(psp_portInstancePath).Value();

#include "utilities/mock_timed_mutex.h"

#define private public
#define protected public
#define timed_mutex DeletgateeTimesMutex
#include "extras/plugins/phm/phmrecoveryaction/phmrecoveryaction.cpp"
#undef protected
#undef public

// Mocks imported from "stm-generic-lib" package
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
// Mocks imported from "phm-recovery-lib" package
#include "ara/phm/MockRecoveryAction.hpp"

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::eh::testing;

class PhmRecoveryAction_UT : public testing::Test
{
public:
    static void TearDownTestCase()
    {
        DELETE_ALL_MOCKS;
    }
    void TearDown() override
    {
        VERIFY_ALL_MOCKS;
    }
    void ConstructorExpectation()
    {
        // Setup mock for ara::phm::RecoveryAction. The global mock pointer ara::phm::s_mockRecoveryActionPtr
        // can be found in file "ara/phm/MockRecoveryAction.hpp" of the "phm-recovery-lib" package.
        m_recoveryAction                  = std::make_shared<ara::phm::MockRecoveryAction>(psp_portInstance);
        ara::phm::s_mockRecoveryActionPtr = m_recoveryAction;

        EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
        EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));

        EXPECT_CALL(*m_recoveryAction, Offer());
        EXPECT_CALL(*m_recoveryAction, StopOffer());
    }
    // Mock objects
    std::shared_ptr<ara::phm::MockRecoveryAction> m_recoveryAction;
    eh::testing::CMockEventHandler                m_eh;
    bosch::vrte::stm::ecucfg::StubCIConfigManager m_configManager;
};

/// <dt>Description</dt><dd>successful constructor</dd>
/// <dt>Expected result</dt><dd>no error expected</dd>

TEST_F(PhmRecoveryAction_UT, constructor_WithoutError)
{
    auto recoveryAction               = std::make_shared<ara::phm::MockRecoveryAction>(psp_portInstance);
    ara::phm::s_mockRecoveryActionPtr = recoveryAction;

    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));

    EXPECT_CALL(*recoveryAction, Offer()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*recoveryAction, StopOffer());

    eh::CPhmRecoveryAction phmRecoveryActionTest(psp_portInstance, m_eh, m_configManager);
}

/// <dt>Description</dt><dd>constructor with raising an offer error </dd>
/// <dt>Expected result</dt><dd>error is traced. Unfortunately errors cannot be handled in constructors without
/// exceptions</dd>

TEST_F(PhmRecoveryAction_UT, constructor_WithOfferError)
{
    auto recoveryAction               = std::make_shared<ara::phm::MockRecoveryAction>(psp_portInstance);
    ara::phm::s_mockRecoveryActionPtr = recoveryAction;

    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));

    EXPECT_CALL(*recoveryAction, Offer())
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    EXPECT_CALL(*recoveryAction, StopOffer());

    eh::CPhmRecoveryAction phmRecoveryActionTest(psp_portInstance, m_eh, m_configManager);
}

/// <dt>Description</dt><dd>add element to waitlist that does not exists before </dd>
/// <dt>Expected result</dt><dd>valid "waitElement" is returned</dd>

TEST_F(PhmRecoveryAction_UT, addToWaitList_Success)
{
    ConstructorExpectation();
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    EXPECT_CALL(*std::mockTimedMutex, lock()).Times(1);
    auto waitMutex = phmRecoveryAction.addToWaitList("DefaultFG;Off");
    EXPECT_TRUE(waitMutex);
}

/// <dt>Description</dt><dd>add element to waitlist that exists before </dd>
/// <dt>Expected result</dt><dd>invalid "waitElement" is returned</dd>

TEST_F(PhmRecoveryAction_UT, addToWaitList_Failure)
{
    ConstructorExpectation();
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    EXPECT_CALL(*std::mockTimedMutex, lock()).Times(1);
    auto waitMutex = phmRecoveryAction.addToWaitList("DefaultFG;Off");
    EXPECT_TRUE(waitMutex);
    waitMutex = phmRecoveryAction.addToWaitList("DefaultFG;Off");
    EXPECT_FALSE(waitMutex);
}

/// <dt>Description</dt><dd>remove element from waitlist that exists before </dd>
/// <dt>Expected result</dt><dd>waitlist is empty</dd>

TEST_F(PhmRecoveryAction_UT, removeFromWaitList_Success)
{
    ConstructorExpectation();
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    EXPECT_CALL(*std::mockTimedMutex, lock()).Times(1);
    auto waitMutex = phmRecoveryAction.addToWaitList("DefaultFG;Off");
    EXPECT_TRUE(waitMutex);
    phmRecoveryAction.removeFromWaitList("DefaultFG;Off");
    EXPECT_EQ(phmRecoveryAction.m_wait_list.size(), 0);
}

/// <dt>Description</dt><dd>remove element from waitlist that does not exists before </dd>
/// <dt>Expected result</dt><dd>waitlist is not empty</dd>

TEST_F(PhmRecoveryAction_UT, removeFromWaitList_Failure)
{
    ConstructorExpectation();
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    EXPECT_CALL(*std::mockTimedMutex, lock()).Times(1);
    auto waitMutex = phmRecoveryAction.addToWaitList("DefaultFG;Off");
    EXPECT_TRUE(waitMutex);
    phmRecoveryAction.removeFromWaitList("WrongFG;Off");
    EXPECT_NE(phmRecoveryAction.m_wait_list.size(), 0);
}

/// <dt>Description</dt><dd>find element in waitlist that exists before </dd>
/// <dt>Expected result</dt><dd>returned value is valid</dd>

TEST_F(PhmRecoveryAction_UT, findInWaitList_Success)
{
    ConstructorExpectation();
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    EXPECT_CALL(*std::mockTimedMutex, lock()).Times(1);
    auto waitMutex = phmRecoveryAction.addToWaitList("DefaultFG;Off");
    EXPECT_TRUE(waitMutex);
    auto foundMutex = phmRecoveryAction.findInWaitList("DefaultFG;Off");
    EXPECT_TRUE(foundMutex);
}

/// <dt>Description</dt><dd>find element in waitlist that does not exists before </dd>
/// <dt>Expected result</dt><dd>returned value is invalid</dd>

TEST_F(PhmRecoveryAction_UT, findInWaitList_Failure)
{
    ConstructorExpectation();
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    EXPECT_CALL(*std::mockTimedMutex, lock()).Times(1);
    auto waitMutex = phmRecoveryAction.addToWaitList("DefaultFG;Off");
    EXPECT_TRUE(waitMutex);
    auto foundMutex = phmRecoveryAction.findInWaitList("WrongFG;Off");
    EXPECT_FALSE(foundMutex);
}

/// <dt>Description</dt><dd>call recoveryhandler with "DefaultFG" and error "1" without any errors </dd>
/// <dt>Expected result</dt><dd>execution success</dd>

TEST_F(PhmRecoveryAction_UT,
       RecoveryHandler__WithDefaultFGAndExecutionError1__ExecutionErrorEventWithDefaultFGAndExecutionError1IsSentToFGM)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);

    ara::exec::ExecutionError      executionError(1U);
    ara::exec::FunctionGroup       fg(ara::core::String("DefaultFG"));
    ara::exec::ExecutionErrorEvent executionErrorEvent(executionError, std::move(fg));

    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_EXECUTION_ERROR, "DefaultFG;1")).Times(1);
    EXPECT_CALL(*std::mockTimedMutex, lock()).Times(1);
    EXPECT_CALL(*std::mockTimedMutex, try_lock_for(_)).WillOnce(Return(true));
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCIConfigManagerPtr, getFGRecoveryAction(_, _, _))
        .WillOnce(Invoke([](std::string& result, const uint32_t, const std::string&) {
            result = "On";
            return true;
        }));
    phmRecoveryAction.RecoveryHandler(executionErrorEvent, ara::phm::TypeOfSupervision::AliveSupervision);
}

/// <dt>Description</dt><dd>call recoveryhandler with "DefaultFG" and error "1" without default "Off" action </dd>
/// <dt>Expected result</dt><dd>execution success</dd>

TEST_F(
    PhmRecoveryAction_UT,
    RecoveryHandler__WithDefaultFGAndExecutionError1__ExecutionErrorEventWithDefaultFGAndExecutionError1IsSentToFGMWithDefaultOff)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);

    ara::exec::ExecutionError      executionError(1U);
    ara::exec::FunctionGroup       fg(ara::core::String("DefaultFG"));
    ara::exec::ExecutionErrorEvent executionErrorEvent(executionError, std::move(fg));

    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_EXECUTION_ERROR, "DefaultFG;1")).Times(1);
    EXPECT_CALL(*std::mockTimedMutex, lock()).Times(1);
    EXPECT_CALL(*std::mockTimedMutex, try_lock_for(_)).WillOnce(Return(true));
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCIConfigManagerPtr, getFGRecoveryAction(_, _, _))
        .WillOnce(Return(false));
    phmRecoveryAction.RecoveryHandler(executionErrorEvent, ara::phm::TypeOfSupervision::AliveSupervision);
}

/// <dt>Description</dt><dd>call recoveryhandler with "DefaultFG" and error "1" with timeout for result </dd>
/// <dt>Expected result</dt><dd>execution runs into timeout</dd>

TEST_F(
    PhmRecoveryAction_UT,
    RecoveryHandler__WithDefaultFGAndExecutionError1__ExecutionErrorEventWithDefaultFGAndExecutionError1IsSentToFGM_Timeout)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);

    ara::exec::ExecutionError      executionError(1U);
    ara::exec::FunctionGroup       fg(ara::core::String("DefaultFG"));
    ara::exec::ExecutionErrorEvent executionErrorEvent(executionError, std::move(fg));

    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_EXECUTION_ERROR, "DefaultFG;1")).Times(1);
    EXPECT_CALL(*std::mockTimedMutex, lock()).Times(1);
    EXPECT_CALL(*std::mockTimedMutex, try_lock_for(_)).WillOnce(Return(false));
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCIConfigManagerPtr, getFGRecoveryAction(_, _, _))
        .WillOnce(Return(false));

    phmRecoveryAction.RecoveryHandler(executionErrorEvent, ara::phm::TypeOfSupervision::AliveSupervision);
}

/// <dt>Description</dt><dd>call recoveryhandler with "DefaultFG" and error "1", but element is already in wait list
/// </dd> <dt>Expected result</dt><dd>execution runs into timeout</dd>

TEST_F(
    PhmRecoveryAction_UT,
    RecoveryHandler__WithDefaultFGAndExecutionError1__ExecutionErrorEventWithDefaultFGAndExecutionError1IsSentToFGM_elementInWaitList)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    EXPECT_CALL(*std::mockTimedMutex, lock()).Times(1);
    auto result = phmRecoveryAction.addToWaitList("DefaultFG;Off");

    ara::exec::ExecutionError      executionError(1U);
    ara::exec::FunctionGroup       fg(ara::core::String("DefaultFG"));
    ara::exec::ExecutionErrorEvent executionErrorEvent(executionError, std::move(fg));
    EXPECT_CALL(*bosch::vrte::stm::ecucfg::mockCIConfigManagerPtr, getFGRecoveryAction(_, _, _))
        .WillOnce(Return(false));
    phmRecoveryAction.RecoveryHandler(executionErrorEvent, ara::phm::TypeOfSupervision::AliveSupervision);
}

/// <dt>Description</dt><dd>call "acceptEventFromEh"  </dd>
/// <dt>Expected result</dt><dd>event will be pushed to "m_events"</dd>

TEST_F(PhmRecoveryAction_UT, acceptEventFromEh)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    phmRecoveryAction.acceptEventFromEh(EV_SH_ALIVE_TOKEN, "DefaultFg;Off");
}

/// <dt>Description</dt><dd>call "handleEvent" with unknown event </dd>
/// <dt>Expected result</dt><dd>event will be ignored</dd>

TEST_F(PhmRecoveryAction_UT, handleEvent__WithUnknownEvent)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    phmRecoveryAction.handleEvent(0xffffffffffffffffULL, "");
}

/// <dt>Description</dt><dd>call "handleEvent" with "EV_SH_ALIVE_TOKEN" </dd>
/// <dt>Expected result</dt><dd>"acceptEvent" with "EV_SH_ALIVE_TOKEN_RESPONSE" will be called</dd>

TEST_F(PhmRecoveryAction_UT, handleEvent__WithAliveToken)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    EXPECT_CALL(m_eh, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, _)).Times(1);
    phmRecoveryAction.handleEvent(EV_SH_ALIVE_TOKEN, "");
}

/// <dt>Description</dt><dd>call "handleEvent" with "EV_FGM_SET_FG_STATE_SUCCESS" with function group not expected</dd>
/// <dt>Expected result</dt><dd>event will be ignored</dd>

TEST_F(PhmRecoveryAction_UT, handleEvent__WithStaterSuccessNotWaitingforName)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    phmRecoveryAction.handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
}

/// <dt>Description</dt><dd>call "handleEvent" with "EV_FGM_SET_FG_STATE_SUCCESS" with expected function group</dd>
/// <dt>Expected result</dt><dd>mutex for the waiting "RecoveryHandler" will be unlocked</dd>

TEST_F(PhmRecoveryAction_UT, handleEvent__WithStaterSuccessUnlockMutex)
{
    ConstructorExpectation();
    // SUT object
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, m_eh, m_configManager);
    EXPECT_CALL(*std::mockTimedMutex, lock()).Times(1);
    auto result = phmRecoveryAction.addToWaitList("DefaultFG;Off");
    EXPECT_CALL(*std::mockTimedMutex, unlock()).Times(1);
    phmRecoveryAction.handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
}
