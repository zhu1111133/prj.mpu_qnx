//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/componentstaterequestimpl_UT/componentstaterequestimpl_UT.cpp
/// @brief     Unit test of CComponentRequestSkeletonImpl class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CComponentRequestSkeletonImpl class.</ts_dd>

#include "bosch/vrte/stm/cm/component.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_tracing.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "bosch/vrte/stm/types.hpp"
#include "external_interfaces/component_state_request/componentstaterequestimpl.hpp"

#include <condition_variable>
#include <mutex>

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;

namespace ara
{
namespace sm
{
namespace skeleton
{
struct TriggerOut_ComponentStateRequestSkeleton::OfferServiceReturn
    TriggerOut_ComponentStateRequestSkeleton::offerServiceReturn;

struct TriggerOut_ComponentStateRequestSkeleton::RegisterGetHandlerReturn
    TriggerOut_ComponentStateRequestSkeleton::registerGetHandlerReturn;

struct TriggerOut_ComponentStateRequestSkeleton::UpdateReturn TriggerOut_ComponentStateRequestSkeleton::updateReturn;
}  // namespace skeleton
}  // namespace sm
}  // namespace ara

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
namespace test
{

class CComponentRequestSkeletonImpl_UT : public ::testing::Test
{
protected:
    bosch::vrte::stm::eh::CIEventHandlerMockDelegate m_eh;
};

/// <dt>Description</dt><dd>Create instance of the CComponentRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>Instance is created and service is offered </dd>
TEST_F(CComponentRequestSkeletonImpl_UT, instanceCreated)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    auto testObj = std::make_shared<CComponentRequestSkeletonImpl>(m_eh);
}

/// <dt>Description</dt><dd>At construction OfferService fails</dd>
/// <dt>Expected result</dt><dd>Situation is logged</dd>
TEST_F(CComponentRequestSkeletonImpl_UT, offerServiceFails_logIsPrinted)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    bosch::vrte::stm::testing::CCaptureTraces traces;
    ara::sm::skeleton::TriggerOut_ComponentStateRequestSkeleton::offerServiceReturn.setError();

    auto testObj = std::make_shared<CComponentRequestSkeletonImpl>(m_eh);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "OfferService failed: "));
}

class CComponentRequestSkeletonImpl_StateUpdateMode_UT
    : public CComponentRequestSkeletonImpl_UT,
      public ::testing::WithParamInterface<std::tuple<uint64_t, ara::sm::StateUpdateModeType>>
{
};

/// <dt>Description</dt><dd>Component state update for several request type values</dd>
/// <dt>Expected result</dt><dd>ComponentStateRequest field is updated </dd>
TEST_P(CComponentRequestSkeletonImpl_StateUpdateMode_UT, update)
{
    std::mutex              mutex;
    std::condition_variable condition;
    bool                    updated{false};
    ara::core::Result<void> result;

    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    auto testObj = std::make_shared<CComponentRequestSkeletonImpl>(m_eh);

    EXPECT_CALL(testObj->ComponentStateRequest, Update(_))
        .Times(1)
        .WillOnce(::testing::DoAll(Invoke([&](const ara::sm::ComponentStateRequestType& data) {
                                       std::unique_lock<std::mutex> lock(mutex);
                                       updated = true;
                                       EXPECT_EQ(data.Component, "CM");
                                       EXPECT_EQ(data.State, "On");
                                       EXPECT_EQ(data.Mode, std::get<1>(GetParam()));
                                       condition.notify_all();
                                   }),
                                   Return(result)));

    auto data = JoinStrings({"CM", "On"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR);
    testObj->acceptEventFromEh(std::get<0>(GetParam()), data);

    {
        std::unique_lock<std::mutex> lock(mutex);
        EXPECT_TRUE(condition.wait_for(lock, std::chrono::seconds(1), [&updated]() { return updated; }));
    }
}

INSTANTIATE_TEST_CASE_P(Parameterized,
                        CComponentRequestSkeletonImpl_StateUpdateMode_UT,
                        ::testing::Values(std::make_tuple(EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY,
                                                          ara::sm::StateUpdateModeType::kVoluntary),
                                          std::make_tuple(EV_CM_REQUEST_COMPONENT_STATE_FORCED,
                                                          ara::sm::StateUpdateModeType::kForced)));

/// <dt>Description</dt><dd>Component state current status</dd>
/// <dt>Expected result</dt><dd>Current status of ComponentStateRequest field is received </dd>
TEST_F(CComponentRequestSkeletonImpl_UT, getStateRequestValue)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    auto              testObj = std::make_shared<CComponentRequestSkeletonImpl>(m_eh);
    ara::core::String expectedState{"kInit"};
    ara::core::String expectedComp{"Dummy"};
    auto              stateFuture = testObj->getStateRequestValue();
    auto              currState   = stateFuture.get();
    EXPECT_EQ(currState.State, expectedState);
    EXPECT_EQ(currState.Component, expectedComp);
    ASSERT_EQ(currState.Mode, ara::sm::StateUpdateModeType::kVoluntary);
}

/// <dt>Description</dt><dd>Receive event from EH</dd>
/// <dt>Expected result</dt><dd>Event is received from EH and handled </dd>
TEST_F(CComponentRequestSkeletonImpl_UT, acceptEventFromEh)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    auto testObj = std::make_shared<CComponentRequestSkeletonImpl>(m_eh);

    testObj->acceptEventFromEh(0xFFFFFFFF, "");
}

/// <dt>Description</dt><dd>Receive event from EH With invalid input data</dd>
/// <dt>Expected result</dt><dd>Event is received from EH and handled </dd>
TEST_F(CComponentRequestSkeletonImpl_UT, acceptEventFromEh_invalidInputData)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    auto testObj = std::make_shared<CComponentRequestSkeletonImpl>(m_eh);

    testObj->acceptEventFromEh(EV_CM_REQUEST_COMPONENT_STATE_FORCED, "");
}

/// <dt>Description</dt><dd>Registration with EH failed</dd>
/// <dt>Expected result</dt><dd>Failed to register with EH </dd>
TEST_F(CComponentRequestSkeletonImpl_UT, failedToRegisterAtEh)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    auto testObj = std::make_shared<CComponentRequestSkeletonImpl>(m_eh);
}

/// <dt>Description</dt><dd>Receive SH Alive Token event from EH</dd>
/// <dt>Expected result</dt><dd>Send Alive Token Response to EH</dd>
TEST_F(CComponentRequestSkeletonImpl_UT, acceptEventFromEh_respondToShAliveToken)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    auto testObj = std::make_shared<CComponentRequestSkeletonImpl>(m_eh);

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, String("PLUGIN_COMPONENT_STATE_REQUEST")))
        .Times(1);

    testObj->acceptEventFromEh(EV_SH_ALIVE_TOKEN, "");
}

/// <dt>Description</dt><dd>Create instance of the CComponentRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>Instance is created and service is offered </dd>
TEST_F(CComponentRequestSkeletonImpl_UT, instanceCreated_withComponentStateRequestError)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));

    ara::sm::skeleton::TriggerOut_ComponentStateRequestSkeleton::registerGetHandlerReturn.setError();
    ara::sm::skeleton::TriggerOut_ComponentStateRequestSkeleton::updateReturn.setError();

    auto testObj = std::make_shared<CComponentRequestSkeletonImpl>(m_eh);

    // auto data = JoinStrings({"CM", "On"}, cm::COMPONENT_STATE_REQUEST_DATA_PART_SEPARATOR);
    // testObj->acceptEventFromEh(EV_CM_REQUEST_COMPONENT_STATE_FORCED, data);
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
