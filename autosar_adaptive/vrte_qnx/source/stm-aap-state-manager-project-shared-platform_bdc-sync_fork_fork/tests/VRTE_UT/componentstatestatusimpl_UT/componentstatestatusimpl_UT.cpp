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
/// @file      tests/VRTE_UT/componentstatestatusimpl_UT/componentstatestatusimpl_UT.cpp
/// @brief     Unit test of CComponentStatusProxyImpl
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CComponentStatusProxyImpl class.</ts_dd>

#include "ara/core/core_error_domain.h"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "external_interfaces/component_state_status/componentstatestatusimpl.hpp"

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;

namespace ara
{
namespace sm
{
namespace proxy
{
std::vector<TriggerOut_ComponentStateStatusProxy::HandleType> TriggerOut_ComponentStateStatusProxy::m_instances;
std::shared_ptr<TriggerOut_ComponentStateStatusProxy> TriggerOut_ComponentStateStatusProxy::m_proxyInstance = nullptr;
ara::com::FindServiceHandler<TriggerOut_ComponentStateStatusProxy::HandleType>
    TriggerOut_ComponentStateStatusProxy::m_findServiceHandler = nullptr;
}  // namespace proxy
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

class CComponentStatusProxyImpl_UT : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance =
            std::make_shared<ara::sm::proxy::TriggerOut_ComponentStateStatusProxy>();
    }
    void TearDown() override
    {
        ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance = nullptr;
    }

    // Setting common expected calls
    /// @brief : Defines expected calls for StartFindService
    void SetExpectationOnStartFindService(bool f_status = true)
    {
        if (f_status)  // expectation set with return value success
        {
            ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{0};
            EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance),
                        MockStartFindService())
                .Times(1)
                .WillOnce(Return(startFindServiceResult));
        }
        else  // expectation set with error code
        {
            ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{
                ara::core::Result<ara::com::FindServiceHandle>::FromError(
                    ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))};

            EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance),
                        MockStartFindService())
                .Times(1)
                .WillOnce(Return(startFindServiceResult));
        }
    }
    /// @brief : Defines expected calls when a service proxy is subscribed
    void SetExpectationOnServiceSubscription()
    {
        ara::core::Result<void> result;
        // Expect calls for Field Subscription
        EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                    Subscribe(_))
            .Times(1);
        EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                    GetSubscriptionState())
            .Times(1)
            .WillOnce(Return(ara::com::SubscriptionState::kSubscribed));

        // Expect calls for retrieving current component status
        EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                    Get())
            .Times(1)
            .WillOnce(Invoke([]() {
                ara::core::Promise<ara::sm::ComponentStateStatusType> compStateStatusPromise;
                compStateStatusPromise.set_value(ara::sm::ComponentStateStatusType{
                    {'t', 'e', 's', 't', '_', 'C', 'o', 'm', 'p', 'o', 'n', 'e', 'n', 't'},
                    {'k', 'O', 'f', 'f'},
                    ara::sm::ComponentStateClientReturnType::kSuccess});
                return compStateStatusPromise.get_future();
            }));
        // Expect calls for registering callback handler
        EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                    SetReceiveHandler(_))
            .Times(1)
            .WillOnce(::testing::DoAll(::testing::SaveArg<0>(&m_callbackPtr), ::testing::Return(result)));
    }

    eh::CIEventHandlerMockDelegate                                                m_eh;
    std::function<void(void)>                                                     m_callbackPtr;
    std::vector<ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::HandleType> m_serviceInstances;
};

/// <dt>Description</dt><dd>Subscribe the service interface</dd>
/// <dt>Expected result</dt><dd>Service interface is discovered and subscribed in one attempt </dd>
TEST_F(CComponentStatusProxyImpl_UT, findService_returnsOneInstance_InstanceDiscoverdAndSubscribed)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, String("test_Component;kOff;1")))
        .Times(1);

    m_serviceInstances.push_back(
        ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::HandleType(ara::com::InstanceIdentifier("1")));

    // set expectation on StartFindService
    SetExpectationOnStartFindService();

    // set excpectation on subscription of fields
    SetExpectationOnServiceSubscription();

    // @todo: Expect event received instead
    // Expect calls for notifying Component Manager
    // EXPECT_CALL(m_cm, onStateChanged(_, _, _, _)).Times(1);

    std::unique_ptr<CComponentStatusProxyImpl> testObj{new CComponentStatusProxyImpl(m_eh)};

    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance, nullptr);
    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler, nullptr);

    ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler(m_serviceInstances, 0x0);

    testObj = nullptr;
}

//----------------------------------------------------------------------------------------------------------------

/// <dt>Description</dt><dd>FindService returns one instance. Subscribe the service interface after one retry</dd>
/// <dt>Expected result</dt><dd> Service is discovered and subscription to field is successful after one retry </dd>
TEST_F(CComponentStatusProxyImpl_UT, findService_returnsOneInstance_InstanceDiscoverdAndFieldSubscribedAfterOneRetry)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, String("test_Component;kOff;1")))
        .Times(1);

    m_serviceInstances.push_back(
        ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::HandleType(ara::com::InstanceIdentifier("1")));

    // set expectation on StartFindService
    SetExpectationOnStartFindService();

    // Expect calls for Field Subscription
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                Subscribe(_))
        .Times(1);
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                GetSubscriptionState())
        .Times(2)
        .WillOnce(Return(ara::com::SubscriptionState::kSubscriptionPending))
        .WillOnce(Return(ara::com::SubscriptionState::kSubscribed));

    // Expect calls for retrieving current component status
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus, Get())
        .Times(1)
        .WillOnce(Invoke([]() {
            ara::core::Promise<ara::sm::ComponentStateStatusType> compStateStatusPromise;
            compStateStatusPromise.set_value(ara::sm::ComponentStateStatusType{
                {'t', 'e', 's', 't', '_', 'C', 'o', 'm', 'p', 'o', 'n', 'e', 'n', 't'},
                {'k', 'O', 'f', 'f'},
                ara::sm::ComponentStateClientReturnType::kSuccess});
            return compStateStatusPromise.get_future();
        }));
    // Expect calls for registering callback handler
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                SetReceiveHandler(_))
        .Times(1);

    // Expect calls for notifying Component Manager
    // EXPECT_CALL(m_cm, onStateChanged(_, _, _, _)).Times(1); // @todo: expect event instead

    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance, nullptr);

    std::unique_ptr<CComponentStatusProxyImpl> testObj{new CComponentStatusProxyImpl(m_eh)};

    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler, nullptr);

    ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler(m_serviceInstances,
                                                                               0x0);  // Round 1 of SD

    testObj = nullptr;
}

//----------------------------------------------------------------------------------------------------------------

/// <dt>Description</dt><dd>FindService returns two instances. It is discovered and subscribed. In the next discovery
/// round one instance is not found</dd>
/// <dt>Expected result</dt><dd>Undiscovered instance is removed </dd>
TEST_F(CComponentStatusProxyImpl_UT,
       findService_returnsMultipleInstances_InstancesDiscoverdAndSubscribed_returnsOneInstance_OneInstanceIsRemoved)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, String("test_Component;kOff;1")))
        .Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, String("test_Component;kOff;2")))
        .Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_COMPONENT_DISCONNECTED, String("2"))).Times(1);

    // set expectation on StartFindService
    SetExpectationOnStartFindService();

    // Expect calls for FindService
    std::vector<ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::HandleType> handleWithTwoInstances;
    std::vector<ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::HandleType> handleWithOneInstance;
    handleWithTwoInstances.push_back(
        ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::HandleType(ara::com::InstanceIdentifier("1")));
    handleWithTwoInstances.push_back(
        ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::HandleType(ara::com::InstanceIdentifier("2")));
    handleWithOneInstance.push_back(
        ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::HandleType(ara::com::InstanceIdentifier("1")));

    // Expect calls for Field Subscription
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                Subscribe(_))
        .Times(2);
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                GetSubscriptionState())
        .Times(2)
        .WillRepeatedly(Return(ara::com::SubscriptionState::kSubscribed));

    // Expect calls for retrieving current component status
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus, Get())
        .Times(2)
        .WillRepeatedly(Invoke([]() {
            ara::core::Promise<ara::sm::ComponentStateStatusType> compStateStatusPromise;
            compStateStatusPromise.set_value(ara::sm::ComponentStateStatusType{
                {'t', 'e', 's', 't', '_', 'C', 'o', 'm', 'p', 'o', 'n', 'e', 'n', 't'},
                {'k', 'O', 'f', 'f'},
                ara::sm::ComponentStateClientReturnType::kSuccess});
            return compStateStatusPromise.get_future();
        }));
    // Expect calls for registering callback handler
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                SetReceiveHandler(_))
        .Times(2);
    // Expect calls for deregistering callback handler
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                UnsetSubscriptionStateChangeHandler())
        .Times(1);
    // Expect calls for notifying Component Manager
    // EXPECT_CALL(m_cm, onStateChanged(_, _, _, _)).Times(2); // @todo: expect event instead
    // Expect calls for notifying CM that a component is disconnected
    // EXPECT_CALL(m_cm, onComponentDisconnected(_)).Times(1); // @todo: expect event instead

    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance, nullptr);
    std::unique_ptr<CComponentStatusProxyImpl> testObj{new CComponentStatusProxyImpl(m_eh)};

    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler, nullptr);
    ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler(handleWithTwoInstances,
                                                                               0x0);  // Round 1 of SD
    ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler(handleWithOneInstance,
                                                                               0x0);  // Round 2 of SD

    testObj = nullptr;
}

//----------------------------------------------------------------------------------------------------------------

/// <dt>Description</dt><dd>Valid component status update received</dd>
/// <dt>Expected result</dt><dd>CM notified about change in state </dd>
TEST_F(CComponentStatusProxyImpl_UT, findService_returnsOneInstance_instanceDiscoverdAndSubscribed_statusUpdateReceived)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, String("test_Component;kOff;1")))
        .Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, String("test_Component;kOn;1")))
        .Times(1);

    m_serviceInstances.push_back(
        ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::HandleType(ara::com::InstanceIdentifier("1")));

    // set expectation on StartFindService
    SetExpectationOnStartFindService();

    // Expect calls for Field Subscription
    SetExpectationOnServiceSubscription();

    // Expect calls for Status Update
    ara::core::Result<std::size_t>                                                    result(1);
    std::function<void(ara::com::SamplePtr<ara::sm::ComponentStateStatusType const>)> f;

    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                GetNewSamples(_))
        .Times(1)
        .WillOnce(DoAll(::testing::SaveArg<0>(&f), InvokeWithoutArgs([&f]() {
                            ASSERT_NE(f, nullptr);
                            auto compStateStatus = std::unique_ptr<ara::sm::ComponentStateStatusType>{
                                new ara::sm::ComponentStateStatusType{
                                    {'t', 'e', 's', 't', '_', 'C', 'o', 'm', 'p', 'o', 'n', 'e', 'n', 't'},
                                    {'k', 'O', 'n'},
                                    ara::sm::ComponentStateClientReturnType::kSuccess}};
                            f(std::move(compStateStatus));
                        }),
                        Return(result)));
    // Expect calls for notifying Component Manager
    // EXPECT_CALL(m_cm, onStateChanged(_, _, _, _)).Times(2);  // One time on subscribing and second time on receiving
    // status update @todo: expect event instead

    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance, nullptr);
    std::unique_ptr<CComponentStatusProxyImpl> testObj{new CComponentStatusProxyImpl(m_eh)};

    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler, nullptr);
    ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler(m_serviceInstances,
                                                                               0x0);  // SD

    ASSERT_NE(nullptr, m_callbackPtr);  // check if the callback pointer is non-null
    m_callbackPtr();                    // call  the callback function

    testObj = nullptr;
}

//----------------------------------------------------------------------------------------------------------------

/// <dt>Description</dt><dd> Erroneous component status update received</dd>
/// <dt>Expected result</dt><dd>Notification is ignored</dd>
TEST_F(CComponentStatusProxyImpl_UT,
       findService_returnsOneInstance_instanceDiscoverdAndSubscribed_erroneousStatusUpdateReceived)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, String("test_Component;kOff;1")))
        .Times(1);

    m_serviceInstances.push_back(
        ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::HandleType(ara::com::InstanceIdentifier("1")));

    // set expectation on StartFindService
    SetExpectationOnStartFindService();

    // Expect calls for Field Subscription
    SetExpectationOnServiceSubscription();

    // Expect calls for Status Update
    ara::core::Result<std::size_t> result{
        ara::core::Result<std::size_t>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))};
    std::function<void(ara::com::SamplePtr<ara::sm::ComponentStateStatusType const>)> f;
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                GetNewSamples(_))
        .Times(1)
        .WillOnce(DoAll(::testing::SaveArg<0>(&f), InvokeWithoutArgs([&f]() {
                            ASSERT_NE(f, nullptr);
                            auto compStateStatus = std::unique_ptr<ara::sm::ComponentStateStatusType>{
                                new ara::sm::ComponentStateStatusType{
                                    {'t', 'e', 's', 't', '_', 'C', 'o', 'm', 'p', 'o', 'n', 'e', 'n', 't'},
                                    {'k', 'O', 'n'},
                                    ara::sm::ComponentStateClientReturnType::kSuccess}};
                            f(std::move(compStateStatus));
                        }),
                        Return(result)));
    // Expect calls for notifying Component Manager
    // EXPECT_CALL(m_cm, onStateChanged(_, _, _, _)).Times(1);  // Only on subscription // @todo: expect event instead

    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance, nullptr);
    std::unique_ptr<CComponentStatusProxyImpl> testObj{new CComponentStatusProxyImpl(m_eh)};

    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler, nullptr);
    ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler(m_serviceInstances,
                                                                               0x0);  // SD

    ASSERT_NE(nullptr, m_callbackPtr);  // check if the callback pointer is non-null
    m_callbackPtr();                    // call  the callback function
    testObj = nullptr;
}

//----------------------------------------------------------------------------------------------------------------

/// <dt>Description</dt><dd> Component status update received with 0 new samples</dd>
/// <dt>Expected result</dt><dd>Notification is ignored</dd>
TEST_F(CComponentStatusProxyImpl_UT,
       findService_returnsOneInstance_instanceDiscoverdAndSubscribed_statusUpdateReceivedWithNoNewSamples)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, String("test_Component;kOff;1")))
        .Times(1);

    m_serviceInstances.push_back(
        ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::HandleType(ara::com::InstanceIdentifier("1")));

    // set expectation on StartFindService
    SetExpectationOnStartFindService();

    // Expect calls for Field Subscription
    SetExpectationOnServiceSubscription();

    // Expect calls for Status Update
    ara::core::Result<std::size_t>                                                    result(0);
    std::function<void(ara::com::SamplePtr<ara::sm::ComponentStateStatusType const>)> f;
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                GetNewSamples(_))
        .Times(1)
        .WillOnce(DoAll(::testing::SaveArg<0>(&f), InvokeWithoutArgs([&f]() {
                            ASSERT_NE(f, nullptr);
                            auto compStateStatus = std::unique_ptr<ara::sm::ComponentStateStatusType>{
                                new ara::sm::ComponentStateStatusType{
                                    {'t', 'e', 's', 't', '_', 'C', 'o', 'm', 'p', 'o', 'n', 'e', 'n', 't'},
                                    {'k', 'O', 'n'},
                                    ara::sm::ComponentStateClientReturnType::kSuccess}};
                            f(std::move(compStateStatus));
                        }),
                        Return(result)));
    // Expect calls for notifying Component Manager
    // EXPECT_CALL(m_cm, onStateChanged(_, _, _, _)).Times(1);  // Only on subscription @todo: expect event instead

    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance, nullptr);
    std::unique_ptr<CComponentStatusProxyImpl> testObj{new CComponentStatusProxyImpl(m_eh)};

    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler, nullptr);
    ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler(m_serviceInstances,
                                                                               0x0);  // SD

    ASSERT_NE(nullptr, m_callbackPtr);  // check if the callback pointer is non-null
    m_callbackPtr();                    // call  the callback function
    testObj = nullptr;
}

/// <dt>Description</dt><dd> StartFindService failed to start </dd>
/// <dt>Expected result</dt><dd>StartFindService returns error </dd>
TEST_F(CComponentStatusProxyImpl_UT, startFindService_returnsError)
{
    // set expectation on StartFindService
    SetExpectationOnStartFindService(false);

    std::unique_ptr<CComponentStatusProxyImpl> testObj{new CComponentStatusProxyImpl(m_eh)};

    testObj->acceptEventFromEh(0xFFFFFFFFFFFFFFFF, "");
    testObj = nullptr;
}

// Test of unused functions
TEST_F(CComponentStatusProxyImpl_UT, unusedFunctions)
{
    // set expectation on StartFindService
    SetExpectationOnStartFindService();

    std::unique_ptr<CComponentStatusProxyImpl> testObj{new CComponentStatusProxyImpl(m_eh)};

    testObj->acceptEventFromEh(0xFFFFFFFFFFFFFFFF, "");
    testObj = nullptr;
}

//----------------------------------------------------------------------------------------------------------------

class CComponentStatusProxyImpl_ComponentStateClientReturnTypeToEvent_UT
    : public CComponentStatusProxyImpl_UT,
      public ::testing::WithParamInterface<std::tuple<ara::sm::ComponentStateClientReturnType, uint64_t>>
{
};

/// <dt>Description</dt><dd>Check if the right event is published for various state status values of the discovered
/// component</dd> <dt>Expected result</dt><dd>EH is notified about new component and its state status with correct
/// parameters</dd>
TEST_P(CComponentStatusProxyImpl_ComponentStateClientReturnTypeToEvent_UT,
       findService_instanceDiscoveredAndSubscribed_eventPublished)
{
    ara::core::Result<void> result;

    m_serviceInstances.push_back(
        ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::HandleType(ara::com::InstanceIdentifier("1")));

    // set expectation on StartFindService
    SetExpectationOnStartFindService();

    // Expect calls for Field Subscription
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                Subscribe(_))
        .Times(1);
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                GetSubscriptionState())
        .Times(1)
        .WillOnce(Return(ara::com::SubscriptionState::kSubscribed));

    // Expect calls for retrieving current component status
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus, Get())
        .Times(1)
        .WillOnce(Invoke([]() {
            ara::core::Promise<ara::sm::ComponentStateStatusType> compStateStatusPromise;
            compStateStatusPromise.set_value(ara::sm::ComponentStateStatusType{
                {'t', 'e', 's', 't', '_', 'C', 'o', 'm', 'p', 'o', 'n', 'e', 'n', 't'},
                {'k', 'O', 'f', 'f'},
                std::get<0>(GetParam())});  // provide component state status with different component state client
                                            // return values
            return compStateStatusPromise.get_future();
        }));
    // Expect calls for registering callback handler
    EXPECT_CALL((*ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance).ComponentStateStatus,
                SetReceiveHandler(_))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::SaveArg<0>(&m_callbackPtr), ::testing::Return(result)));

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(std::get<1>(GetParam()), String("test_Component;kOff;1")))
        .Times(1);  // expect right event is published

    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance, nullptr);
    std::unique_ptr<CComponentStatusProxyImpl> testObj{new CComponentStatusProxyImpl(m_eh)};

    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_proxyInstance, nullptr);
    ASSERT_NE(ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler, nullptr);

    ara::sm::proxy::TriggerOut_ComponentStateStatusProxy::m_findServiceHandler(m_serviceInstances, 0x0);
    testObj = nullptr;
}

INSTANTIATE_TEST_CASE_P(
    Parameterized,
    CComponentStatusProxyImpl_ComponentStateClientReturnTypeToEvent_UT,
    ::testing::Values(
        std::make_tuple(ara::sm::ComponentStateClientReturnType::kSuccess, EV_EH_REQUEST_COMPONENT_STATE_SUCCESS),
        std::make_tuple(ara::sm::ComponentStateClientReturnType::kGeneralError,
                        EV_EH_REQUEST_COMPONENT_STATE_GENERAL_ERROR),
        std::make_tuple(ara::sm::ComponentStateClientReturnType::kPending, EV_EH_REQUEST_COMPONENT_STATE_PENDING),
        std::make_tuple(ara::sm::ComponentStateClientReturnType::kInvalid, EV_EH_REQUEST_COMPONENT_STATE_INVALID),
        std::make_tuple(ara::sm::ComponentStateClientReturnType::kAborted, EV_EH_REQUEST_COMPONENT_STATE_ABORTED),
        std::make_tuple(ara::sm::ComponentStateClientReturnType::kRejected, EV_EH_REQUEST_COMPONENT_STATE_REJECTED),
        std::make_tuple(ara::sm::ComponentStateClientReturnType::kUnchanged, EV_EH_REQUEST_COMPONENT_STATE_UNCHANGED),
        std::make_tuple(static_cast<ara::sm::ComponentStateClientReturnType>(123U), EV_INVALID)));
}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
