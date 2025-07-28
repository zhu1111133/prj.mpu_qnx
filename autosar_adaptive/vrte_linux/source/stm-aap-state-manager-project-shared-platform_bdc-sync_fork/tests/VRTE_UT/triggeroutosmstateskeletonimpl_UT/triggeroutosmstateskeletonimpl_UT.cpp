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
/// @file      tests/VRTE_UT/triggeroutosmstateskeletonimpl_UT/triggeroutosmstateskeletonimpl_UT.cpp
/// @brief     Unit test of CTriggerOutOsmStateImpl class
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CTriggerOutOsmStateImpl class.</ts_dd>

#include "ara/core/core_error_domain.h"
#include "external_interfaces/osm_state_notifier/triggeroutosmstateskeletonimpl.hpp"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;

namespace ara
{
namespace sm
{
namespace skeleton
{
struct TriggerOut_OsmStateSkeleton::OfferServiceReturn TriggerOut_OsmStateSkeleton::offerServiceReturn;
struct TriggerOut_OsmStateSkeleton::NotifierReturn     TriggerOut_OsmStateSkeleton::notifierReturn;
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
///@brief: Test class inheriting the class under test to get access to protected members
class CTriggerOutOsmStateImpl_Test : public CTriggerOutOsmStateImpl
{
public:
    CTriggerOutOsmStateImpl_Test(CIEventHandler& f_eh)
        : CTriggerOutOsmStateImpl(f_eh)
    {
    }
    ara::sm::skeleton::TriggerOut_OsmStateSkeleton* getPointerToSkeleton()
    {
        return &(CTriggerOutOsmStateImpl::m_skelTriggerOutOsmState);
    }
};
class CTriggerOutOsmStateImpl_UT : public ::testing::Test
{
protected:
    void SetUp() override
    {
        processingDone = false;
    }
    void TearDown() override
    {
        processingDone = false;
    }

    eh::testing::CMockEventHandler m_eh;
    std::mutex                     mut;
    std::condition_variable        condVar;
    bool                           processingDone;
};
/// <dt>Description</dt><dd>Create instance of the CTriggerOutOsmStateImpl class</dd>
/// <dt>Expected result</dt><dd>Instance is created and service is offered </dd>
TEST_F(CTriggerOutOsmStateImpl_UT, instanceCreated)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    auto testObj = std::make_shared<CTriggerOutOsmStateImpl_Test>(m_eh);
}

/// <dt>Description</dt><dd>At construction OfferService fails</dd>
/// <dt>Expected result</dt><dd>Situation is logged</dd>
TEST_F(CTriggerOutOsmStateImpl_UT, offerServiceFails_logIsPrinted)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    bosch::vrte::stm::testing::CCaptureTraces traces;
    ara::sm::skeleton::TriggerOut_OsmStateSkeleton::offerServiceReturn.setError();
    auto testObj = std::make_shared<CTriggerOutOsmStateImpl_Test>(m_eh);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "OfferService failed: "));
}

/// <dt>Description</dt><dd>Handle OSM events</dd>
/// <dt>Expected result</dt><dd>Events are handled and valid events are notified to ara::com clients </dd>
TEST_F(CTriggerOutOsmStateImpl_UT, handleEvents)
{
    ara::core::Result<void> result;
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));

    auto testObj = std::make_shared<CTriggerOutOsmStateImpl_Test>(m_eh);

    // We send an invalid event first. In that case we don't expect any calls (the event is ignored).
    // Next we send a valid event and expect call that the OSM state is broadcasted.
    // This tests handleEvent() function completely.
    // Note: We are storing the address of a class member. Do not free the memory after use
    auto skelPtr = testObj->getPointerToSkeleton();
    ASSERT_NE(nullptr, skelPtr);
    // Set expectations. End the test only once Update() is successfully called
    EXPECT_CALL((*skelPtr).Notifier, Update(ara::sm::OsmStateType::kOsmInit))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::InvokeWithoutArgs([this]() {
                                       std::unique_lock<std::mutex> lock(mut);
                                       processingDone = true;
                                       condVar.notify_all();
                                   }),
                                   Return(result)));

    // Send the events
    testObj->acceptEventFromEh(0xFFFFFFFFFF, "");  // Sending invalid event
    testObj->acceptEventFromEh(EV_OSM_INIT, "");   // Sending valid event

    {
        std::unique_lock<std::mutex> lock(mut);
        EXPECT_TRUE(condVar.wait_for(lock, std::chrono::seconds(5), [this]() { return this->processingDone; }));
    }
    skelPtr = nullptr;  // do not free the memory. It will be done when the skeleton object is destroyed
}

/// <dt>Description</dt><dd>Get Current Osm state</dd>
/// <dt>Expected result</dt><dd>Current Osm state is received </dd>
TEST_F(CTriggerOutOsmStateImpl_UT, getCurrentOsmState)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    auto                    testObj = std::make_shared<CTriggerOutOsmStateImpl_Test>(m_eh);
    ara::core::Result<void> result;

    // We first set the osm state to a pre-defined value.
    // Then we call the handleGet() function and assert if
    // the received value is same as the previously set value

    // Expect calls on setting the state
    auto skelPtr = testObj->getPointerToSkeleton();
    ASSERT_NE(nullptr, skelPtr);
    // Set expectations. End the test only once Update() is successfully called
    EXPECT_CALL((*skelPtr).Notifier, Update(ara::sm::OsmStateType::kOsmRunReached))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::InvokeWithoutArgs([this]() {
                                       std::unique_lock<std::mutex> lock(mut);
                                       processingDone = true;
                                       condVar.notify_all();
                                   }),
                                   Return(result)));

    // Send the events
    testObj->acceptEventFromEh(EV_OSM_RUN_REACHED, "");  // Sending event to set osm state

    {
        std::unique_lock<std::mutex> lock(mut);
        EXPECT_TRUE(condVar.wait_for(lock, std::chrono::seconds(5), [this]() { return this->processingDone; }));
    }

    // Call the handleGet() function
    auto receivedOsmStateFuture = testObj->handleGet();
    ASSERT_EQ(ara::sm::OsmStateType::kOsmRunReached, receivedOsmStateFuture.get());
}

/// <dt>Description</dt><dd>Registration with EH failed</dd>
/// <dt>Expected result</dt><dd>Failed to register with EH </dd>
TEST_F(CTriggerOutOsmStateImpl_UT, failedToRegisterAtEh)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    auto testObj = std::make_shared<CTriggerOutOsmStateImpl_Test>(m_eh);
}

/// <dt>Description</dt><dd>Call registered get handler function right after registration</dd>
/// <dt>Expected result</dt><dd>Receive initial osm state</dd>
TEST_F(CTriggerOutOsmStateImpl_UT, failedToRegisterAtEh_tmp)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    auto testObj = std::make_shared<CTriggerOutOsmStateImpl_Test>(m_eh);
    auto skelPtr = testObj->getPointerToSkeleton();
    EXPECT_NE(skelPtr->m_registeredGetHandler, nullptr);
    if (skelPtr->m_registeredGetHandler)
    {
        auto receivedOsmStateFuture = skelPtr->m_registeredGetHandler();
        ASSERT_EQ(ara::sm::OsmStateType::kOsmInit, receivedOsmStateFuture.get());
    }
}

/// <dt>Description</dt><dd>Receive SH Alive Token event from EH</dd>
/// <dt>Expected result</dt><dd>Send Alive Token Response to EH</dd>
TEST_F(CTriggerOutOsmStateImpl_UT, acceptEventFromEh_respondToShAliveToken)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    auto testObj = std::make_shared<CTriggerOutOsmStateImpl_Test>(m_eh);
    EXPECT_CALL(m_eh, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, "PLUGIN_TRIGGER_OUT_OSM_STATE")).Times(1);

    testObj->acceptEventFromEh(EV_SH_ALIVE_TOKEN, "");
}

/// <dt>Description</dt><dd>Handle OSM events</dd>
/// <dt>Expected result</dt><dd>Events are handled and valid events are notified to ara::com clients </dd>
TEST_F(CTriggerOutOsmStateImpl_UT, HandleEventWithFailingInNotifyUpdate)
{
    ara::core::Result<void> result;
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));

    auto testObj = std::make_shared<CTriggerOutOsmStateImpl_Test>(m_eh);

    auto skelPtr = testObj->getPointerToSkeleton();
    ASSERT_NE(nullptr, skelPtr);
    // Set expectations. End the test only once Update() is successfully called
    EXPECT_CALL(skelPtr->Notifier, Update(_))
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    // Send the events
    testObj->acceptEventFromEh(EV_OSM_INIT, "");
}

/// <dt>Description</dt><dd>Test Notifier Update and Notifier register get handler are failed in CTriggerOutOsmStateImpl
/// construction</dd> <dt>Expected result</dt><dd>Expected log traces will be logged</dd>
TEST_F(CTriggerOutOsmStateImpl_UT, NotifierUpdateAndRegisterGetHandlerFailed)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    ara::sm::skeleton::TriggerOut_OsmStateSkeleton::notifierReturn.setError();
    auto testObj = std::make_shared<CTriggerOutOsmStateImpl_Test>(m_eh);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Update failed"));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "RegisterGetHandler failed"));
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
