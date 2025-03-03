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
/// @file      tests/VRTE_UT/triggeroutstatemachineinterfaceimpl_UT/triggeroutstatemachineinterfaceimpl_UT.cpp
/// @brief     Unit tests for triggeroutstatemachineimpl
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

// Mocks
#include "ara/core/mock_abort.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"

#define private public
#define protected public
#include "external_interfaces/trigger_out_state_machine/trigger_out_state_machine_interface_impl.hpp"
#undef private
#undef protected

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Return;

ara::sm::skeleton::TriggerOut_StateMachineSkeleton::RegisterGetHandlerReturn
    ara::sm::skeleton::TriggerOut_StateMachineSkeleton::registerGetHandlerReturn;
ara::sm::skeleton::TriggerOut_StateMachineSkeleton::OfferServiceReturn
    ara::sm::skeleton::TriggerOut_StateMachineSkeleton::offerServiceReturn;
ara::sm::skeleton::TriggerOut_StateMachineSkeleton::UpdateReturn
    ara::sm::skeleton::TriggerOut_StateMachineSkeleton::updateReturn;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class CTriggerOutServiceSkelImplTest : public StateManagementTest
{

public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        EXPECT_CALL(*g_mockCEventLoop, start()).Times(AnyNumber());
        EXPECT_CALL(*g_mockCEventLoop, stop()).Times(AnyNumber());
        m_instanceId       = 12345;
        m_stateMachineName = "Controller";
        m_instanceSpecifier = "RPath";
    }

    void TearDown() override
    {
        m_testObj.reset();
        StateManagementTest::TearDown();
    }

protected:
    String                                      m_instanceSpecifier{};
    uint32_t                                    m_instanceId;
    String                                      m_stateMachineName{};
    std::shared_ptr<CTriggerOutServiceSkelImpl> m_testObj;
};

/// <dt>Description</dt><dd>Instantiate CTriggerOutServiceSkelImpl class successfully</dd>
/// <dt>Expected result</dt><dd>CTriggerOutServiceSkelImpl is instantiated and no errors are expected, OfferService
/// works successfully</dd>
TEST_F(CTriggerOutServiceSkelImplTest, ConstuctorSuccesfullOffer)
{
    EXPECT_CALL(*g_mockCLogger,
                trace(_, _, ::testing::HasSubstr("Starting service for TriggerOut interface with Instance ID:")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("OfferService successful for"))).Times(1);

    m_testObj = std::make_shared<CTriggerOutServiceSkelImpl>(m_instanceSpecifier, m_stateMachineName, m_instanceId);
}

/// <dt>Description</dt><dd>Instantiate CTriggerOutServiceSkelImpl class with errors</dd>
/// <dt>Expected result</dt><dd>CTriggerOutServiceSkelImpl is instantiated and errors are expected for
/// registerGetHandler, OfferService and updateReturn</dd>
TEST_F(CTriggerOutServiceSkelImplTest, InterfaceFailureOfferUpdateRegistration)
{
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("TriggerOut RegisterGetHandler failed:"))).Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("OfferService failed for "))).Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("Update failed:"))).Times(1);

    ara::sm::skeleton::TriggerOut_StateMachineSkeleton::updateReturn.setError();
    ara::sm::skeleton::TriggerOut_StateMachineSkeleton::registerGetHandlerReturn.setError();
    ara::sm::skeleton::TriggerOut_StateMachineSkeleton::offerServiceReturn.setError();

    m_testObj = std::make_shared<CTriggerOutServiceSkelImpl>(m_instanceSpecifier, m_stateMachineName, m_instanceId);
}

/// <dt>Description</dt><dd>Instantiate CTriggerOutServiceSkelImpl class and test getStateRequestValue method</dd>
/// <dt>Expected result</dt><dd>CTriggerOutServiceSkelImpl is instantiated and is able to retrieve the state of a state
/// machine via the getter</dd>
TEST_F(CTriggerOutServiceSkelImplTest, testGetterMethod)
{
    ara::sm::StateMachineStateType expectedValue_struct;
    expectedValue_struct.StateMachineStateResult = "kInit";
    expectedValue_struct.SMError                 = ara::sm::StateMachineStateErrorSet::kInTransition;

    m_testObj        = std::make_shared<CTriggerOutServiceSkelImpl>(m_instanceSpecifier, m_stateMachineName, m_instanceId);
    auto stateFuture = m_testObj->getStateRequestValue();
    auto currState   = stateFuture.get();

    EXPECT_EQ(currState.StateMachineStateResult, expectedValue_struct.StateMachineStateResult);
    EXPECT_EQ(currState.SMError, expectedValue_struct.SMError);
}

/// <dt>Description</dt><dd>Instantiate CTriggerOutServiceSkelImpl class and test notifyUpdate method</dd>
/// <dt>Expected result</dt><dd>CTriggerOutServiceSkelImpl is instantiated and updates the state of a state machine via
/// the notifyUpdate method</dd>
TEST_F(CTriggerOutServiceSkelImplTest, testNotifyUpdate)
{
    ara::sm::StateMachineStateType expectedValue_struct;
    expectedValue_struct.SMError = ara::sm::StateMachineStateErrorSet::kSuccess;

    EXPECT_CALL(*g_mockCLogger,
                trace(_, _, ::testing::HasSubstr("TriggerOut set m_requestFieldData_struct.SMError to")))
        .Times(1);

    m_testObj = std::make_shared<CTriggerOutServiceSkelImpl>(m_instanceSpecifier, m_stateMachineName, m_instanceId);
    m_testObj->notifyUpdate("S_Start");
    EXPECT_EQ(m_testObj->m_requestFieldData_struct.SMError, expectedValue_struct.SMError);

    expectedValue_struct.SMError = ara::sm::StateMachineStateErrorSet::kInTransition;
    EXPECT_CALL(*g_mockCLogger,
                trace(_, _, ::testing::HasSubstr("TriggerOut set m_requestFieldData_struct.SMError to")))
        .Times(1);

    m_testObj->notifyUpdate("kInTransition");
    EXPECT_EQ(m_testObj->m_requestFieldData_struct.SMError, expectedValue_struct.SMError);
}

/// <dt>Description</dt><dd>Instantiate CTriggerOutServiceSkelImpl class and update field successfully</dd>
/// <dt>Expected result</dt><dd>CTriggerOutServiceSkelImpl is instantiated and the Notifier field is updated with no
/// errors via the notifyUpdate method</dd>
TEST_F(CTriggerOutServiceSkelImplTest, notifyUpdateSuccess)
{
    ara::core::Result<void> result;
    m_testObj = std::make_shared<CTriggerOutServiceSkelImpl>(m_instanceSpecifier, m_stateMachineName, m_instanceId);

    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr(".TriggerOut.Update("))).Times(1);
    EXPECT_CALL(m_testObj->Notifier, Update(_)).Times(1).WillOnce(Return(result));

    m_testObj->notifyUpdate("S_Start");

    EXPECT_EQ(m_testObj->m_requestFieldData_struct.StateMachineStateResult, "S_Start");
}

/// <dt>Description</dt><dd>Instantiate CTriggerOutServiceSkelImpl class and fail to update field</dd>
/// <dt>Expected result</dt><dd>CTriggerOutServiceSkelImpl is instantiated and the Notifier is not updated due to
/// an error returned by the Update method of the field</dd>
TEST_F(CTriggerOutServiceSkelImplTest, notifyUpdateFailure)
{
    m_testObj = std::make_shared<CTriggerOutServiceSkelImpl>(m_instanceSpecifier, m_stateMachineName, m_instanceId);

    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr(".TriggerOut.Update("))).Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("Update failed:"))).Times(1);
    EXPECT_CALL(m_testObj->Notifier, Update(_))
        .Times(1)
        .WillOnce(Return(
            (ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0)))));

    m_testObj->notifyUpdate("S_Start");

    EXPECT_EQ(m_testObj->m_requestFieldData_struct.StateMachineStateResult, "S_Start");
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
