//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/networkstateimpl_UT/networkstateimpl_UT.cpp
/// @brief     Unit test of NetworkStateProxyImpl
/// @copyright DENSO Corporation 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the NetworkStateProxyImpl class.</ts_dd>

#include <gtest/gtest.h>

#include "ara/core/core_error_domain.h"
#include "ara/core/promise.hpp"

#define private public
#define protected public
#include "external_interfaces/network_state/network_state_impl.hpp"
#undef private
#undef protected

#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"

using ::testing::_;
using ::testing::AtLeast;
using ::testing::ByMove;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
using ::testing::SaveArg;
using ::testing::SetArgReferee;

namespace ara
{
namespace nm
{
namespace proxy
{
std::vector<NetworkStateProxy::HandleType>                  NetworkStateProxy::m_instances;
std::shared_ptr<NetworkStateProxy>                          NetworkStateProxy::m_proxyInstance      = nullptr;
ara::com::FindServiceHandler<NetworkStateProxy::HandleType> NetworkStateProxy::m_findServiceHandler = nullptr;
}  // namespace proxy
}  // namespace nm
}  // namespace ara

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
namespace testing
{
class NetworkStateProxyImplTest : public ::testing::Test
{

public:
    void SetUp() override
    {
        ara::nm::proxy::NetworkStateProxy::m_proxyInstance = std::make_shared<ara::nm::proxy::NetworkStateProxy>();
        m_testConfigStorage                                = std::make_shared<ecucfg::CNMConfig>();
        m_testConfigStorage->addNetworkHandleToInstanceIdMapping("NM_PN1", 60000);
        m_testConfigStorage->addNetworkHandleToFunctionGroupStateMapping("NM_PN1", "UpdateFG;On");
    }

    void TearDown() override
    {
        ara::nm::proxy::NetworkStateProxy::m_proxyInstance = nullptr;
        m_testConfigStorage->clearStorage();
    }

    void SetExpectationOnStartFindService(bool f_status = true)
    {
        if (f_status)  // expectation set with return value success
        {
            ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{0};
            EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance), MockStartFindService())
                .Times(1)
                .WillOnce(Return(startFindServiceResult));
        }
        else  // expectation set with error code
        {
            ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{
                ara::core::Result<ara::com::FindServiceHandle>::FromError(
                    ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))};

            EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance), MockStartFindService())
                .Times(1)
                .WillOnce(Return(startFindServiceResult));
        }
    }

    void addProxy(std::unique_ptr<NetworkStateProxyImpl>& f_testObject, ara::com::InstanceIdentifier& f_instanceId)
    {
        f_testObject->m_proxies.insert({f_instanceId, ara::nm::proxy::NetworkStateProxy::m_proxyInstance});
    }

protected:
    testing::CMockEventHandler                                 m_eh;
    ecucfg::testing::CMockConfigManager                        m_ecucfg;
    std::vector<ara::nm::proxy::NetworkStateProxy::HandleType> m_serviceInstances;
    std::shared_ptr<ecucfg::CNMConfig>                         m_testConfigStorage;
};

/// <dt>Description</dt><dd>Test if code handles the case where both network states are subscribed </dd>
/// <dt>Expected result</dt><dd>GetSubscriptionState returns kSubscribed for both network states</dd>
TEST_F(NetworkStateProxyImplTest, BothNetworkStatesAreSubscribed)
{

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetSubscriptionState())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(ara::com::SubscriptionState::kSubscribed));
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, GetSubscriptionState())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(ara::com::SubscriptionState::kSubscribed));
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();
    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("1")));

    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};

    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, nullptr);
    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_findServiceHandler, nullptr);

    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test if code handles the case where both network states are not subscribed </dd>
/// <dt>Expected result</dt><dd>Subscribe will be called for both network states</dd>
TEST_F(NetworkStateProxyImplTest, SubscribingBothNetworkStates)
{

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, GetSubscriptionState())
        .Times(AtLeast(5))
        .WillOnce(Return(ara::com::SubscriptionState::kSubscriptionPending))
        .WillOnce(Return(ara::com::SubscriptionState::kSubscriptionPending))
        .WillOnce(Return(ara::com::SubscriptionState::kSubscriptionPending))
        .WillRepeatedly(Return(ara::com::SubscriptionState::kNotSubscribed));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetSubscriptionState())
        .Times(AtLeast(5))
        .WillOnce(Return(ara::com::SubscriptionState::kSubscriptionPending))
        .WillOnce(Return(ara::com::SubscriptionState::kSubscriptionPending))
        .WillOnce(Return(ara::com::SubscriptionState::kSubscriptionPending))
        .WillRepeatedly(Return(ara::com::SubscriptionState::kNotSubscribed));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Subscribe(1)).Times(0);
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Subscribe(1)).Times(0);
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));

    (*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState.Unsubscribe();

    SetExpectationOnStartFindService();
    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("1")));

    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    testObj->m_baseTimeout = std::chrono::milliseconds(10);

    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, nullptr);
    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_findServiceHandler, nullptr);

    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test if code handles the case where there is no proxy </dd>
/// <dt>Expected result</dt><dd>No method gets called and the proxy is on null</dd>
TEST_F(NetworkStateProxyImplTest, NetworkFailsToRegisterDueToNoProxy)
{
    SetExpectationOnStartFindService();
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::nm::proxy::NetworkStateProxy::m_proxyInstance = nullptr;
    ara::com::InstanceIdentifier inst("60000");
    testObj->subscribeNetworkStateFields(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    EXPECT_EQ(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, nullptr);

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test if code handles the event with kFullCom </dd>
/// <dt>Expected result</dt><dd>acceptEvent is called with EV_NM_SET_NMH_STATE_SUCCESS as a parameter</dd>
TEST_F(NetworkStateProxyImplTest, EventsCaseSucceskFullCom)
{
    ara::core::Promise<ara::nm::NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_value(ara::nm::NetworkStateType{ara::nm::NetworkStateType::kFullCom});
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Set(_))
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();
    EXPECT_CALL(m_eh, acceptEvent(EV_NM_SET_NMH_STATE_SUCCESS, "60000;kFullCom")).Times(AtLeast(1));

    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier           inst("60000");
    testObj->acceptEventFromEh(EV_NM_SET_NMH_STATE, "60000;kFullCom");
    addProxy(testObj, inst);
    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom");

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test if code handles the event with kNoCom </dd>
/// <dt>Expected result</dt><dd>acceptEvent is called with EV_NM_SET_NMH_STATE_SUCCESS as a parameter</dd>
TEST_F(NetworkStateProxyImplTest, EventsCaseSucceskNoCom)
{
    ara::core::Promise<ara::nm::NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_value(ara::nm::NetworkStateType{ara::nm::NetworkStateType::kNoCom});
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    EXPECT_CALL(m_eh, acceptEvent(EV_NM_SET_NMH_STATE_SUCCESS, "60000;kNoCom")).Times(AtLeast(1));

    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier           inst("60000");
    addProxy(testObj, inst);

    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60000;kNoCom");

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test if code handles the event when a timeout is reached</dd>
/// <dt>Expected result</dt><dd>acceptEvent is called with EV_NM_SET_NMH_STATE_FAILED as a parameter</dd>
TEST_F(NetworkStateProxyImplTest, EventsCaseFailedTimeoutReached)
{
    ara::core::Promise<ara::nm::NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_value(ara::nm::NetworkStateType{ara::nm::NetworkStateType::kNoCom});
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();
    EXPECT_CALL(m_eh, acceptEvent(EV_NM_SET_NMH_STATE_FAILED, "60000;kFullCom")).Times(1);

    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    testObj->m_baseTimeout         = std::chrono::milliseconds(10);
    testObj->m_nmGetRequestTimeout = std::chrono::milliseconds(30);
    ara::com::InstanceIdentifier inst("60000");
    addProxy(testObj, inst);
    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom");

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test if code handles the event with a default case</dd>
/// <dt>Expected result</dt><dd>acceptEvent is not called</dd>
TEST_F(NetworkStateProxyImplTest, EventDefaultCase)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_NM_SET_NMH_STATE_FAILED, "60000;kFullCom")).Times(0);
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier           inst("60000");
    addProxy(testObj, inst);

    testObj->handleEvent(0, "60000;kFullCom");

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Registration with EH in constructor failed</dd>
/// <dt>Expected result</dt><dd>Failed to register with EH </dd>
TEST_F(NetworkStateProxyImplTest, nmFailsToRegisterAtEh)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));

    SetExpectationOnStartFindService();

    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test if code handles invalid event data</dd>
/// <dt>Expected result</dt><dd>acceptEvent is not called</dd>
TEST_F(NetworkStateProxyImplTest, invalidDataInEvent)
{
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get()).Times(0);
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    SetExpectationOnStartFindService();
    EXPECT_CALL(m_eh, acceptEvent(EV_NM_SET_NMH_STATE_SUCCESS, "60000;kNoCom")).Times(0);
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));

    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};

    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60000kNoCom");

    testObj = nullptr;
}

/// <dt>Description</dt><dd> StartFindService failed to start </dd>
/// <dt>Expected result</dt><dd>StartFindService returns error </dd>
TEST_F(NetworkStateProxyImplTest, nmStartFindServiceReturnsError)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));

    SetExpectationOnStartFindService(false);

    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test if code will push elements inside the local pipc map</dd>
/// <dt>Expected result</dt><dd>Expect to have elements inside pipc map</dd>
TEST_F(NetworkStateProxyImplTest, pushElementsInsidePipcMap)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};

    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);

    EXPECT_EQ(testObj->m_pipcMappings.size(), 1);

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test if code will corectly handle the empthy network handles</dd>
/// <dt>Expected result</dt><dd>Expect proxy and pipc containers to be empthy</dd>
TEST_F(NetworkStateProxyImplTest, empthyNetworkHandles)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    ara::com::ServiceHandleContainer<ara::nm::proxy::NetworkStateProxy::HandleType> handles;
    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    testObj->serviceAvailabilityCallback(handles);

    EXPECT_EQ(testObj->m_pipcMappings.size(), 0);
    EXPECT_EQ(testObj->m_proxies.size(), 0);

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test if event EV_NM_NOTIFY_NMH_STATE will be sent</dd>
/// <dt>Expected result</dt><dd>Expect call on acceptEvent with EV_NM_NOTIFY_NMH_STATE</dd>
TEST_F(NetworkStateProxyImplTest, sendEventEV_NM_NOTIFY_NMH_STATE)
{
    ara::core::Result<std::size_t>                                            result(1);
    std::function<void(ara::com::SamplePtr<ara::nm::NetworkStateType const>)> f;
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetNewSamples(_))
        .Times(AtLeast(1))
        .WillOnce(DoAll(SaveArg<0>(&f), InvokeWithoutArgs([&f]() {
                            ASSERT_NE(f, nullptr);
                            auto sample = std::unique_ptr<ara::nm::NetworkStateType>{
                                new ara::nm::NetworkStateType{ara::nm::NetworkStateType::kFullCom}};
                            f(std::move(sample));
                        }),
                        Return(result)));
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, acceptEvent(EV_NM_NOTIFY_NMH_STATE, "UpdateFG;On")).Times(1);
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier           inst("60000");
    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
    testObj->NetworkCurrentStateNotifierHandler(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test that event EV_NM_NOTIFY_NMH_STATE is not broadcasted</dd>
/// <dt>Expected result</dt><dd>Expect that no call is made on acceptEvent with EV_NM_NOTIFY_NMH_STATE</dd>
TEST_F(NetworkStateProxyImplTest, doNotSendEventEV_NM_NOTIFY_NMH_STATE)
{
    ara::core::Result<std::size_t>                                            result(1);
    std::function<void(ara::com::SamplePtr<ara::nm::NetworkStateType const>)> f;
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetNewSamples(_))
        .Times(AtLeast(1))
        .WillOnce(DoAll(SaveArg<0>(&f), InvokeWithoutArgs([&f]() {
                            ASSERT_NE(f, nullptr);
                            auto sample = std::unique_ptr<ara::nm::NetworkStateType>{
                                new ara::nm::NetworkStateType{ara::nm::NetworkStateType::kNoCom}};
                            f(std::move(sample));
                        }),
                        Return(result)));
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, acceptEvent(EV_NM_NOTIFY_NMH_STATE, "UpdateFG;On")).Times(0);
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier           inst("60000");
    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
    testObj->NetworkCurrentStateNotifierHandler(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test that event EV_NM_NOTIFY_NMH_STATE is not broadcasted when GetNewSamples does not return
/// a proper result</dd> <dt>Expected result</dt><dd>Expect that no call is made on acceptEvent with
/// EV_NM_NOTIFY_NMH_STATE</dd>
TEST_F(NetworkStateProxyImplTest, doNotSendEventEV_NM_NOTIFY_NMH_STATE_invalidResult)
{
    ara::core::Result<std::size_t> result{
        ara::core::Result<std::size_t>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))};
    std::function<void(ara::com::SamplePtr<ara::nm::NetworkStateType const>)> f;
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetNewSamples(_))
        .Times(AtLeast(1))
        .WillOnce(DoAll(SaveArg<0>(&f), InvokeWithoutArgs([&f]() {
                            ASSERT_NE(f, nullptr);
                            auto sample = std::unique_ptr<ara::nm::NetworkStateType>{
                                new ara::nm::NetworkStateType{ara::nm::NetworkStateType::kNoCom}};
                            f(std::move(sample));
                        }),
                        Return(result)));
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, acceptEvent(EV_NM_NOTIFY_NMH_STATE, "UpdateFG;On")).Times(0);
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier           inst("60000");
    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
    testObj->NetworkCurrentStateNotifierHandler(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test getNetworkState when future is not ready or proxy is null </dd>
/// <dt>Expected result</dt><dd>acceptEvent is called with EV_NM_SET_NMH_STATE_FAILED 1 time</dd>
TEST_F(NetworkStateProxyImplTest, getNetworkStateFutureNotReadyOrNull)
{
    ara::core::Promise<ara::nm::NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_exception();
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Set(_))
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));

    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();
    EXPECT_CALL(m_eh, acceptEvent(EV_NM_SET_NMH_STATE_FAILED, "60000;kFullCom")).Times(1);

    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier           inst("60000");
    testObj->m_baseTimeout         = std::chrono::milliseconds(10);
    testObj->m_nmGetRequestTimeout = std::chrono::milliseconds(30);
    addProxy(testObj, inst);
    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom");

    ara::nm::proxy::NetworkStateProxy::m_proxyInstance = nullptr;
    EXPECT_EQ(testObj->getNetworkState(ara::nm::proxy::NetworkStateProxy::m_proxyInstance),
              ara::nm::NetworkStateType::kNoCom);

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test setNetworkState when proxy is null </dd>
/// <dt>Expected result</dt><dd>Expect that Set() method is never called</dd>
TEST_F(NetworkStateProxyImplTest, setProxyNull)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Set(_)).Times(0);
    SetExpectationOnStartFindService(false);

    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::nm::proxy::NetworkStateProxy::m_proxyInstance = nullptr;
    testObj->setNetworkState(ara::nm::NetworkStateType::kFullCom, ara::nm::proxy::NetworkStateProxy::m_proxyInstance);

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test subcription failed for both network handles </dd>
/// <dt>Expected result</dt><dd>Expect Subscribe to return an unusable result</dd>
TEST_F(NetworkStateProxyImplTest, subscriptionNotPossible)
{
    ara::core::Result<void> result;

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, GetSubscriptionState())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(ara::com::SubscriptionState::kNotSubscribed));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetSubscriptionState())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(ara::com::SubscriptionState::kNotSubscribed));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Subscribe(1))
        .Times(1)
        .WillOnce(Return(result));
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Subscribe(1))
        .Times(1)
        .WillOnce(Return(result));

    SetExpectationOnStartFindService();
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier           inst("60000");
    addProxy(testObj, inst);
    testObj->subscribeNetworkStateFields(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, nullptr);
    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_findServiceHandler, nullptr);

    testObj = nullptr;
}

/// <dt>Description</dt><dd>Test if code will push elements inside the local pipc map</dd>
/// <dt>Expected result</dt><dd>Expect to have elements inside pipc map</dd>
TEST_F(NetworkStateProxyImplTest, pushElementsInsidePipcMapWithErrorInGetNmConfig)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(nullptr));
    SetExpectationOnStartFindService();

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};

    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
}

/// <dt>Description</dt><dd>Test subscribe network state fields with many errors returning in proxy </dd>
/// <dt>Expected result</dt><dd>Error logs will be traced</dd>
TEST_F(NetworkStateProxyImplTest, subscribeNetworkStateFieldsWithProxyReturnError)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;

    SetExpectationOnStartFindService();
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_ecucfg, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, GetSubscriptionState())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(ara::com::SubscriptionState::kNotSubscribed));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetSubscriptionState())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(ara::com::SubscriptionState::kNotSubscribed));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, SetReceiveHandler(_))
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Subscribe(1))
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Subscribe(1))
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    std::unique_ptr<NetworkStateProxyImpl> testObj{new NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier           inst("60000");
    testObj->subscribeNetworkStateFields(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "RegisterGetHandler failed"));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "NetworkRequestedState.Subscribe(1) failed"));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "NetworkCurrentState.Subscribe(1) failed"));

    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, nullptr);
    testObj = nullptr;
}
}  // namespace testing
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
