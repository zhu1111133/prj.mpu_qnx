//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/triggeroutstatemachineimpl_UT/triggeroutstatemachineimpl_UT.cpp
/// @brief     Unit tests for triggeroutstatemachineimpl
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

// Mocks
#include "ara/core/mock_abort.hpp"
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ceventhandler.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/eh/mock_eventhandlerproject.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"
#include "external_interfaces/trigger_out_state_machine/trigger_out_state_machine_interface_impl.hpp"

#define private public
#define protected public
#include "external_interfaces/trigger_out_state_machine/trigger_out_state_machine_impl.hpp"
#undef private
#undef protected

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::HasSubstr;
using ::testing::Return;

ara::sm::skeleton::TriggerOut_StateMachineSkeleton::RegisterGetHandlerReturn
    ara::sm::skeleton::TriggerOut_StateMachineSkeleton::registerGetHandlerReturn;
ara::sm::skeleton::TriggerOut_StateMachineSkeleton::OfferServiceReturn
    ara::sm::skeleton::TriggerOut_StateMachineSkeleton::offerServiceReturn;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class CTriggerOutStateMachineImplTest : public StateManagementTest
{

public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        EXPECT_CALL(*g_mockCEventLoop, start()).Times(AnyNumber());
        EXPECT_CALL(*g_mockCEventLoop, stop()).Times(AnyNumber());
        m_notificationVector.push_back({"Controller", "/RB/VRTE/SMS_PSSI1", "RPath", 12345});
    }

    void TearDown() override
    {
        m_testObj.reset();
        StateManagementTest::TearDown();
    }

protected:
    eh::CIEventHandlerMockDelegate               m_eh;
    ecucfg::CIConfigManagerMockDelegate          m_ecucfg;
    std::shared_ptr<CTriggerOutStateMachineImpl> m_testObj;
    Vector<ecucfg::StateMachineNotification>     m_notificationVector{};
};

/// <dt>Description</dt><dd>Instantiate CTriggerOutStateMachineImpl class and check event registration success</dd>
/// <dt>Expected result</dt><dd>CTriggerOutStateMachineImpl has successfully registered to EH</dd>
TEST_F(CTriggerOutStateMachineImplTest, checkConstructorSuccessfulRegistrationAtEh)
{
    m_notificationVector.clear();
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getStateMachineNotifications()).Times(1).WillOnce(Return(m_notificationVector));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("CTriggerOutStateMachineImpl registered at EH")))
        .Times(1);

    m_testObj = std::make_shared<CTriggerOutStateMachineImpl>(m_eh, m_ecucfg);
    EXPECT_EQ(m_testObj->m_skeletons.size(), 0U);
}

/// <dt>Description</dt><dd>Instantiate CTriggerOutStateMachineImpl class and check event registration failure</dd>
/// <dt>Expected result</dt><dd>CTriggerOutStateMachineImpl has failed registering to EH</dd>
TEST_F(CTriggerOutStateMachineImplTest, checkConstructorFailedRegistrationAtEh)
{
    m_notificationVector.clear();
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getStateMachineNotifications()).Times(1).WillOnce(Return(m_notificationVector));
    EXPECT_CALL(*g_mockCLogger,
                trace(_, _, ::testing::HasSubstr("CTriggerOutStateMachineImpl failed to register at EH")))
        .Times(1);

    m_testObj = std::make_shared<CTriggerOutStateMachineImpl>(m_eh, m_ecucfg);
    EXPECT_EQ(m_testObj->m_skeletons.size(), 0U);
}

/// <dt>Description</dt><dd>Instantiate CTriggerOutStateMachineImpl class and service is offered successfully</dd>
/// <dt>Expected result</dt><dd>CTriggerOutStateMachineImpl has successfully registered to EH and has one skeleton
/// instance</dd>
TEST_F(CTriggerOutStateMachineImplTest, checkConstructorSuccessfulServiceOffer)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getStateMachineNotifications()).Times(1).WillOnce(Return(m_notificationVector));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("CTriggerOutStateMachineImpl registered at EH")))
        .Times(1);

    m_testObj = std::make_shared<CTriggerOutStateMachineImpl>(m_eh, m_ecucfg);
    EXPECT_EQ(m_testObj->m_skeletons.size(), 1U);
}

/// <dt>Description</dt><dd>Instantiate CTriggerOutStateMachineImpl class and test acceptEventFromEh method</dd>
/// <dt>Expected result</dt><dd>StateMachineServiceImpl successfully accepts an event and then handles it</dd>
TEST_F(CTriggerOutStateMachineImplTest, acceptEventFromEhCall)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getStateMachineNotifications()).Times(1).WillOnce(Return(m_notificationVector));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("CTriggerOutStateMachineImpl registered at EH")))
        .Times(1);
    EXPECT_CALL(*g_mockCEventLoop, push(EV_SH_ALIVE_TOKEN, _)).Times(1);

    m_testObj = std::make_shared<CTriggerOutStateMachineImpl>(m_eh, m_ecucfg);

    EXPECT_NO_THROW(m_testObj->acceptEventFromEh(EV_SH_ALIVE_TOKEN, ""));
    EXPECT_NO_THROW(m_testObj->handleEvent(EV_SH_ALIVE_TOKEN, ""));
}

/// <dt>Description</dt><dd>Instantiate StateMachineServiceImpl class and test handleEvent method</dd>
/// <dt>Expected result</dt><dd>StateMachineServiceImpl successfully handles the received event and acts according to
/// its data</dd>
TEST_F(CTriggerOutStateMachineImplTest, handleEventNotifySuccess)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getStateMachineNotifications()).Times(1).WillOnce(Return(m_notificationVector));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("CTriggerOutStateMachineImpl registered at EH")))
        .Times(1);

    m_testObj = std::make_shared<CTriggerOutStateMachineImpl>(m_eh, m_ecucfg);
    EXPECT_EQ(m_testObj->m_skeletons.size(), 1U);

    m_testObj->handleEvent(EV_EH_SM_STATE_NOTIFICATION, "Controller;kInTransition");
    m_testObj->handleEvent(EV_EH_SM_STATE_NOTIFICATION, "Controller;kSuccess");
}

/// <dt>Description</dt><dd>Instantiate StateMachineServiceImpl class and test handleEvent method</dd>
/// <dt>Expected result</dt><dd>StateMachineServiceImpl successfully handles the received event and does nothing
/// (default case)</dd>
TEST_F(CTriggerOutStateMachineImplTest, handleEventDefaultCase)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getStateMachineNotifications()).Times(1).WillOnce(Return(m_notificationVector));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("CTriggerOutStateMachineImpl registered at EH")))
        .Times(1);

    m_testObj = std::make_shared<CTriggerOutStateMachineImpl>(m_eh, m_ecucfg);
    EXPECT_EQ(m_testObj->m_skeletons.size(), 1U);

    m_testObj->handleEvent(0, "Controller;kInTransition");
}

/// <dt>Description</dt><dd>Instantiate StateMachineServiceImpl class and test handleEvent method</dd>
/// <dt>Expected result</dt><dd>StateMachineServiceImpl successfully handles the received event with incomplete
/// data</dd>
TEST_F(CTriggerOutStateMachineImplTest, handleEventNotifyWrongData)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getStateMachineNotifications()).Times(1).WillOnce(Return(m_notificationVector));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("CTriggerOutStateMachineImpl registered at EH")))
        .Times(1);

    m_testObj = std::make_shared<CTriggerOutStateMachineImpl>(m_eh, m_ecucfg);
    EXPECT_EQ(m_testObj->m_skeletons.size(), 1U);

    m_testObj->handleEvent(EV_EH_SM_STATE_NOTIFICATION, "Controller");
}

/// <dt>Description</dt><dd>Instantiate StateMachineServiceImpl class and test handleEvent method</dd>
/// <dt>Expected result</dt><dd>StateMachineServiceImpl successfully handles the received event but finds no mapped
/// skeleton corresponding to its data</dd>
TEST_F(CTriggerOutStateMachineImplTest, handleEventNotifyNoSkeletonFound)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getStateMachineNotifications()).Times(1).WillOnce(Return(m_notificationVector));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("CTriggerOutStateMachineImpl registered at EH")))
        .Times(1);

    m_testObj = std::make_shared<CTriggerOutStateMachineImpl>(m_eh, m_ecucfg);
    EXPECT_EQ(m_testObj->m_skeletons.size(), 1U);

    m_testObj->handleEvent(EV_EH_SM_STATE_NOTIFICATION, "Agent_01;kSuccess");
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
