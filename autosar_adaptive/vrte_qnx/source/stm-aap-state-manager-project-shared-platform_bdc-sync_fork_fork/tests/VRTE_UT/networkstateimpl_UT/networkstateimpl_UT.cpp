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
/// @file      tests/VRTE_UT/networkstateimpl_UT/networkstateimpl_UT.cpp
/// @brief     Unit test of NetworkStateProxyImpl
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the NetworkStateProxyImpl class.</ts_dd>

#include <gtest/gtest.h>

#define STM_LOG_CONTEXT ALL
#include "bosch/vrte/stm/logging.hpp"

#include "ara/core/core_error_domain.h"
#include "ara/core/mock_abort.hpp"
#include "ara/core/promise.hpp"
#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/mock_nmconfig.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"
#include "bosch/vrte/stm/mock_thread.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "std/mock_mutex.hpp"

#define lock_guard Mock_lock_guardDelegate
#define private public
#define protected public
#include "external_interfaces/network_state/network_state_impl.cpp"
#undef private
#undef protected
#undef lock_guard

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::AtLeast;
using ::testing::ByMove;
using ::testing::DoAll;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SaveArg;
using ::testing::SetArgReferee;

bosch::vrte::stm::ecucfg::CConfigManager::CConfigManager() {}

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

using namespace bosch::vrte::stm;

/// @defgroup NetworkStateProxyImpl_Test NetworkStateProxyImpl unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: NetworkStateProxyImplTest
///     :id: TS_UNIT_NetworkStateProxyImplTest
///     :tags: test_interface
///
///     Tests implementation of NetworkStateProxy under different scenarios
///
///     .. doxygengroup:: NetworkStateProxyImpl_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class NetworkStateProxyImplTest : public StateManagementTest
{
public:
    static void SetUpTestCase()
    {
        StateManagementTest::SetUpTestCase();
        SetUpConstructorExpectations();
    }
    void SetUp() override
    {
        EXPECT_CALL(*std::g_mockmutex, lock()).Times(AnyNumber());
        EXPECT_CALL(*std::g_mockmutex, unlock()).Times(AnyNumber());
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());

        ara::nm::proxy::NetworkStateProxy::m_proxyInstance = std::make_shared<ara::nm::proxy::NetworkStateProxy>();
        m_testConfigStorage                                = std::make_shared<ecucfg::CNMConfig>();
        EXPECT_CALL(*ecucfg::g_mockCNMConfig, getNetworkHandleToInstanceIdMappings())
            .WillRepeatedly(ReturnRef(m_instanceIdMap));
        EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getDuration(_, _))
            .WillRepeatedly(Return(std::chrono::milliseconds(0U)));
        EXPECT_CALL(*eh::g_mockCIEventHandler, getEventInfo(_, _)).WillRepeatedly(Return(""));
    }

    void TearDown() override
    {
        ara::nm::proxy::NetworkStateProxy::m_proxyInstance = nullptr;
        StateManagementTest::TearDown();
        SetUpConstructorExpectations();
    }

    static void SetUpConstructorExpectations()
    {
        EXPECT_CALL(*g_mockCEventLoop, start()).Times(AnyNumber());
        EXPECT_CALL(*g_mockCEventLoop, stop()).Times(AnyNumber());
        EXPECT_CALL(*g_mockCThread, join()).Times(AnyNumber());
    }
    void SetExpectationOnStartFindService(bool f_status = true)
    {
        if (f_status)  // expectation set with return value success
        {
            ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{0};
            EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance), MockStartFindService())
                .WillOnce(Return(startFindServiceResult));
        }
        else  // expectation set with error code
        {
            ara::core::Result<ara::com::FindServiceHandle> startFindServiceResult{
                ara::core::Result<ara::com::FindServiceHandle>::FromError(
                    ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))};

            EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance), MockStartFindService())
                .WillOnce(Return(startFindServiceResult));
        }
    }

    void addProxy(std::unique_ptr<eh::NetworkStateProxyImpl>& f_testObject, ara::com::InstanceIdentifier& f_instanceId)
    {
        f_testObject->m_proxies.insert({f_instanceId, ara::nm::proxy::NetworkStateProxy::m_proxyInstance});
        std::ostringstream oss;
        oss << f_instanceId.ToString();
        bosch::vrte::stm::String threadName = "IF_NetworkStateProxyImpl_" + bosch::vrte::stm::String(oss.str());

        auto eventLoop = std::make_shared<CEventLoop>([this, &threadName](uint64_t, const bosch::vrte::stm::String&) {},
                                                      CLogger::Context::EH, threadName);

        f_testObject->m_events.insert({f_instanceId, eventLoop});
    }

protected:
    eh::CIEventHandlerMockDelegate                             m_eh;
    ecucfg::CConfigManagerProject                              m_ecucfg;
    std::vector<ara::nm::proxy::NetworkStateProxy::HandleType> m_serviceInstances;
    std::shared_ptr<ecucfg::CNMConfig>                         m_testConfigStorage;

    Map<bosch::vrte::stm::String, uint32_t> m_instanceIdMap = {{"NM_PN1", 60000U}};
};

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: BothNetworkStatesAreSubscribed**
///
/// Description:
///       Test if code handles the case where both network states are subscribed 
/// Expected Result:
///       GetSubscriptionState returns kSubscribed for both network states
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, BothNetworkStatesAreSubscribed)
{
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetSubscriptionState())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(ara::com::SubscriptionState::kSubscribed));
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, GetSubscriptionState())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(ara::com::SubscriptionState::kSubscribed));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();
    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("1")));

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};

    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, nullptr);
    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_findServiceHandler, nullptr);

    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SubscribingBothNetworkStates**
///
/// Description:
///       Test if code handles the case where both network states are not subscribed 
/// Expected Result:
///       Subscribe will be called for both network states
///
/// @endverbatim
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

    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));

    (*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState.Unsubscribe();

    SetExpectationOnStartFindService();
    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("1")));

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    testObj->m_baseTimeout = std::chrono::milliseconds(10);

    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, nullptr);
    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_findServiceHandler, nullptr);

    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NetworkFailsToRegisterDueToNoProxy**
///
/// Description:
///       Test if code handles the case where there is no proxy 
/// Expected Result:
///       No method gets called and the proxy is on null
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, NetworkFailsToRegisterDueToNoProxy)
{
    SetExpectationOnStartFindService();
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::nm::proxy::NetworkStateProxy::m_proxyInstance = nullptr;
    ara::com::InstanceIdentifier inst("60000");
    testObj->subscribeNetworkStateFields(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    EXPECT_EQ(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, nullptr);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: EventsCaseSucceskFullCom**
///
/// Description:
///       Test if code handles the event with kFullCom 
/// Expected Result:
///       acceptEvent is called with EV_NM_SET_NMH_STATE_SUCCESS as a parameter
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, EventsCaseSucceskFullCom)
{
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_value(NetworkStateType{NetworkStateType::kFullCom});
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Set(_))
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_NM_SET_NMH_STATE_SUCCESS, bosch::vrte::stm::String("60000;kFullCom")))
        .Times(AtLeast(1));
    EXPECT_CALL(*g_mockCEventLoop, push(EV_NM_SET_NMH_STATE, bosch::vrte::stm::String("60000;kFullCom")))
        .Times(AtLeast(1));

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};

    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);

    ara::com::InstanceIdentifier inst("60000");
    testObj->acceptEventFromEh(EV_NM_SET_NMH_STATE, "60000;kFullCom");
    addProxy(testObj, inst);
    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom");

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: EventsCaseSucceskNoCom**
///
/// Description:
///       Test if code handles the event with kNoCom 
/// Expected Result:
///       acceptEvent is called with EV_NM_SET_NMH_STATE_SUCCESS as a parameter
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, EventsCaseSucceskNoCom)
{
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_value(NetworkStateType{NetworkStateType::kNoCom});
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_NM_SET_NMH_STATE_SUCCESS, bosch::vrte::stm::String("60000;kNoCom")))
        .Times(AtLeast(1));

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    addProxy(testObj, inst);

    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60000;kNoCom");

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: EventsCaseFailedTimeoutReached**
///
/// Description:
///       Test if code handles the event when a timeout is reached
/// Expected Result:
///       acceptEvent is called with EV_NM_SET_NMH_STATE_FAILED as a parameter
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, EventsCaseFailedTimeoutReached)
{
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_value(NetworkStateType{NetworkStateType::kNoCom});
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_NM_SET_NMH_STATE_FAILED, bosch::vrte::stm::String("60000;kFullCom")))
        .Times(1);

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    testObj->m_baseTimeout         = std::chrono::milliseconds(10);
    testObj->m_nmGetRequestTimeout = std::chrono::milliseconds(30);
    ara::com::InstanceIdentifier inst("60000");
    addProxy(testObj, inst);
    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom");

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: EventDefaultCase**
///
/// Description:
///       Test if code handles the event with a default case
/// Expected Result:
///       acceptEvent is not called
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, EventDefaultCase)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    addProxy(testObj, inst);

    testObj->handleEvent(0, "60000;kFullCom");

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: InvalidCase**
///
/// Description:
///       Test if code handles the event with a invalid case
/// Expected Result:
///       Invalid id
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, InvalidCase)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    addProxy(testObj, inst);

    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60001;kFullCom");

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: nmFailsToRegisterAtEh**
///
/// Description:
///       Registration with EH in constructor failed
/// Expected Result:
///       Failed to register with EH 
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, nmFailsToRegisterAtEh)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));

    SetExpectationOnStartFindService();

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: invalidDataInEvent**
///
/// Description:
///       Test if code handles invalid event data
/// Expected Result:
///       acceptEvent is not called
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, invalidDataInEvent)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    SetExpectationOnStartFindService();
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};

    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60000kNoCom");

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: nmStartFindServiceReturnsError**
///
/// Description:
///       StartFindService failed to start 
/// Expected Result:
///       StartFindService returns error 
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, nmStartFindServiceReturnsError)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));

    SetExpectationOnStartFindService(false);

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: pushElementsInsidePipcMap**
///
/// Description:
///       Test if code will push elements inside the local pipc map
/// Expected Result:
///       Expect to have elements inside pipc map
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, pushElementsInsidePipcMap)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};

    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);

    EXPECT_EQ(testObj->m_pipcMappings.size(), 1U);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: empthyNetworkHandles**
///
/// Description:
///       Test if code will corectly handle the empthy network handles
/// Expected Result:
///       Expect proxy and pipc containers to be empthy
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, empthyNetworkHandles)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    ara::com::ServiceHandleContainer<ara::nm::proxy::NetworkStateProxy::HandleType> handles;
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    testObj->serviceAvailabilityCallback(handles);

    EXPECT_EQ(testObj->m_pipcMappings.size(), 0U);
    EXPECT_EQ(testObj->m_proxies.size(), 0U);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: networkHandles**
///
/// Description:
///       Test if code will corectly handle the same network handler
/// Expected Result:
///       Expect proxy and pipc container 
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, networkHandles)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    ara::com::InstanceIdentifier                                                    inst("60000");
    ara::com::InstanceIdentifier                                                    identifier("networkHandles");
    ara::nm::proxy::NetworkStateProxy::HandleType                                   handleType1(identifier);
    ara::nm::proxy::NetworkStateProxy::HandleType                                   handleType2(inst);
    ara::com::ServiceHandleContainer<ara::nm::proxy::NetworkStateProxy::HandleType> handles;
    handles.push_back(handleType1);
    handles.push_back(handleType2);
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    addProxy(testObj, inst);
    testObj->serviceAvailabilityCallback(handles);

    EXPECT_EQ(testObj->m_pipcMappings.size(), 0U);
    EXPECT_EQ(testObj->m_proxies.size(), 2U);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: sendEventEV_NM_NOTIFY_NMH_STATE_kFullCom**
///
/// Description:
///       Test if event EV_NM_NOTIFY_NMH_STATE with kFullCom will be sent
/// Expected Result:
///       Expect call on acceptEvent with EV_NM_NOTIFY_NMH_STATE
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, sendEventEV_NM_NOTIFY_NMH_STATE_kFullCom)
{
    ara::core::Result<std::size_t>                                   result(1);
    std::function<void(ara::com::SamplePtr<NetworkStateType const>)> f;
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetNewSamples(_))
        .Times(AtLeast(1))
        .WillOnce(DoAll(SaveArg<0>(&f), InvokeWithoutArgs([&f]() {
                            ASSERT_NE(f, nullptr);
                            auto sample =
                                std::unique_ptr<NetworkStateType>{new NetworkStateType{NetworkStateType::kFullCom}};
                            f(std::move(sample));
                        }),
                        Return(result)));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_NM_NOTIFY_NMH_STATE, bosch::vrte::stm::String("60000;kFullCom")))
        .Times(1);
    SetExpectationOnStartFindService();

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
    testObj->NetworkCurrentStateNotifierHandler(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: sendEventEV_NM_NOTIFY_NMH_STATE_kNoCom**
///
/// Description:
///       Test if event EV_NM_NOTIFY_NMH_STATE with kNoCom will be sent
/// Expected Result:
///       Expect call on acceptEvent with EV_NM_NOTIFY_NMH_STATE
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, sendEventEV_NM_NOTIFY_NMH_STATE_kNoCom)
{
    ara::core::Result<std::size_t>                                   result(1);
    std::function<void(ara::com::SamplePtr<NetworkStateType const>)> f;
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetNewSamples(_))
        .Times(AtLeast(1))
        .WillOnce(DoAll(SaveArg<0>(&f), InvokeWithoutArgs([&f]() {
                            ASSERT_NE(f, nullptr);
                            auto sample =
                                std::unique_ptr<NetworkStateType>{new NetworkStateType{NetworkStateType::kNoCom}};
                            f(std::move(sample));
                        }),
                        Return(result)));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).Times(1).WillOnce(Return(m_testConfigStorage));
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_NM_NOTIFY_NMH_STATE, bosch::vrte::stm::String("60000;kNoCom")))
        .Times(1);
    SetExpectationOnStartFindService();

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
    testObj->NetworkCurrentStateNotifierHandler(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: GetNewSamples_invalid**
///
/// Description:
///       Test if GetNewSamples return invalid
/// Expected Result:
///       Expect not call on acceptEvent with EV_NM_NOTIFY_NMH_STATE
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, GetNewSamples_invalid)
{
    ara::core::Result<std::size_t>                                   result(1);
    std::function<void(ara::com::SamplePtr<NetworkStateType const>)> f;
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetNewSamples(_))
        .Times(AtLeast(1))
        .WillOnce(DoAll(SaveArg<0>(&f), InvokeWithoutArgs([&f]() {
                            ASSERT_NE(f, nullptr);
                            auto sample = std::unique_ptr<NetworkStateType>{
                                new NetworkStateType{static_cast<NetworkStateType>(2)}};
                            f(std::move(sample));
                        }),
                        Return(result)));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
    testObj->NetworkCurrentStateNotifierHandler(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: networkConfig_null**
///
/// Description:
///       Test if networkConfig is null
/// Expected Result:
///       Expect not call on acceptEvent with EV_NM_NOTIFY_NMH_STATE
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, networkConfig_null)
{
    ara::core::Result<std::size_t>                                   result(1);
    std::function<void(ara::com::SamplePtr<NetworkStateType const>)> f;
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetNewSamples(_))
        .Times(AtLeast(1))
        .WillOnce(DoAll(SaveArg<0>(&f), InvokeWithoutArgs([&f]() {
                            ASSERT_NE(f, nullptr);
                            auto sample =
                                std::unique_ptr<NetworkStateType>{new NetworkStateType{NetworkStateType::kFullCom}};
                            f(std::move(sample));
                        }),
                        Return(result)));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
    testObj->m_configStorage.reset();
    testObj->NetworkCurrentStateNotifierHandler(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);
    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: identifier_not_found**
///
/// Description:
///       Test if networkConfig is null
/// Expected Result:
///       Expect not call on acceptEvent with EV_NM_NOTIFY_NMH_STATE
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, identifier_not_found)
{
    ara::core::Result<std::size_t>                                   result(1);
    std::function<void(ara::com::SamplePtr<NetworkStateType const>)> f;
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetNewSamples(_))
        .Times(AtLeast(1))
        .WillOnce(DoAll(SaveArg<0>(&f), InvokeWithoutArgs([&f]() {
                            ASSERT_NE(f, nullptr);
                            auto sample =
                                std::unique_ptr<NetworkStateType>{new NetworkStateType{NetworkStateType::kFullCom}};
                            f(std::move(sample));
                        }),
                        Return(result)));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    // m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    // ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
    testObj->NetworkCurrentStateNotifierHandler(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);
    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: doNotSendEventEV_NM_NOTIFY_NMH_STATE**
///
/// Description:
///       Test that event EV_NM_NOTIFY_NMH_STATE is not broadcasted
/// Expected Result:
///       Expect that no call is made on acceptEvent with EV_NM_NOTIFY_NMH_STATE
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, doNotSendEventEV_NM_NOTIFY_NMH_STATE)
{
    ara::core::Result<std::size_t>                                   result(1);
    std::function<void(ara::com::SamplePtr<NetworkStateType const>)> f;
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetNewSamples(_))
        .Times(AtLeast(1))
        .WillOnce(DoAll(SaveArg<0>(&f), InvokeWithoutArgs([&f]() {
                            ASSERT_NE(f, nullptr);
                            auto sample =
                                std::unique_ptr<NetworkStateType>{new NetworkStateType{NetworkStateType::kNoCom}};
                            f(std::move(sample));
                        }),
                        Return(result)));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
    testObj->NetworkCurrentStateNotifierHandler(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: doNotSendEventEV_NM_NOTIFY_NMH_STATE_invalidResult**
///
/// Description:
///       Test that event EV_NM_NOTIFY_NMH_STATE is not broadcasted when GetNewSamples does not return
/// a proper result
/// Expected Result:
///       Expect that no call is made on acceptEvent with
/// EV_NM_NOTIFY_NMH_STATE
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, doNotSendEventEV_NM_NOTIFY_NMH_STATE_invalidResult)
{
    ara::core::Result<std::size_t> result{
        ara::core::Result<std::size_t>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))};
    std::function<void(ara::com::SamplePtr<NetworkStateType const>)> f;
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetNewSamples(_))
        .Times(AtLeast(1))
        .WillOnce(DoAll(SaveArg<0>(&f), InvokeWithoutArgs([&f]() {
                            ASSERT_NE(f, nullptr);
                            auto sample =
                                std::unique_ptr<NetworkStateType>{new NetworkStateType{NetworkStateType::kNoCom}};
                            f(std::move(sample));
                        }),
                        Return(result)));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
    testObj->NetworkCurrentStateNotifierHandler(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    testObj = nullptr;
}

TEST_F(NetworkStateProxyImplTest, getNetworkStateFutureErrorResult)
{
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_exception();
    netStateStatusPromise.m_future.setResultToError();
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Set(_))
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));

    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_NM_SET_NMH_STATE_FAILED, bosch::vrte::stm::String("60000;kFullCom")))
        .Times(1);

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    testObj->m_baseTimeout         = std::chrono::milliseconds(10);
    testObj->m_nmGetRequestTimeout = std::chrono::milliseconds(30);
    addProxy(testObj, inst);
    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom");

    EXPECT_EQ(testObj->getNetworkState(ara::nm::proxy::NetworkStateProxy::m_proxyInstance), NetworkStateType::kNoCom);

    testObj = nullptr;
}

TEST_F(NetworkStateProxyImplTest, getNetworkStateFutureWrongResult)
{
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_exception();
    netStateStatusPromise.m_future.setResultToTimeOut();
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Set(_))
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));

    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_NM_SET_NMH_STATE_FAILED, bosch::vrte::stm::String("60000;kFullCom")))
        .Times(1);

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    testObj->m_baseTimeout         = std::chrono::milliseconds(10);
    testObj->m_nmGetRequestTimeout = std::chrono::milliseconds(30);
    addProxy(testObj, inst);
    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom");

    EXPECT_EQ(testObj->getNetworkState(ara::nm::proxy::NetworkStateProxy::m_proxyInstance), NetworkStateType::kNoCom);

    testObj = nullptr;
}

TEST_F(NetworkStateProxyImplTest, getNetworkStateFutureInvalid)
{
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_exception();
    netStateStatusPromise.m_future.setValid(false);
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Set(_))
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.m_future));
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.m_future));

    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_NM_SET_NMH_STATE_FAILED, bosch::vrte::stm::String("60000;kFullCom")))
        .Times(1);

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    testObj->m_baseTimeout         = std::chrono::milliseconds(10);
    testObj->m_nmGetRequestTimeout = std::chrono::milliseconds(30);
    addProxy(testObj, inst);
    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom");

    EXPECT_EQ(testObj->getNetworkState(ara::nm::proxy::NetworkStateProxy::m_proxyInstance), NetworkStateType::kNoCom);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: getNetworkStateFutureNotReadyOrNull**
///
/// Description:
///       Test getNetworkState when future is not ready or proxy is null 
/// Expected Result:
///       acceptEvent is called with EV_NM_SET_NMH_STATE_FAILED 1 time
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, getNetworkStateFutureNotReadyOrNull)
{
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    netStateStatusPromise.set_exception();
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Set(_))
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));

    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_NM_SET_NMH_STATE_FAILED, bosch::vrte::stm::String("60000;kFullCom")))
        .Times(1);

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    testObj->m_baseTimeout         = std::chrono::milliseconds(10);
    testObj->m_nmGetRequestTimeout = std::chrono::milliseconds(30);
    addProxy(testObj, inst);
    testObj->handleEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom");

    ara::nm::proxy::NetworkStateProxy::m_proxyInstance = nullptr;
    EXPECT_EQ(testObj->getNetworkState(ara::nm::proxy::NetworkStateProxy::m_proxyInstance), NetworkStateType::kNoCom);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: getNetworkState**
///
/// Description:
///       Test getNetworkState when future is ready 
/// Expected Result:
///       acceptEvent is called with EV_NM_SET_NMH_STATE_FAILED 1 time
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, getNetworkState)
{
    uint8_t                              kInvalid = 2U;
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    NetworkStateType                     stateType = static_cast<NetworkStateType>(kInvalid);
    netStateStatusPromise.set_value(stateType);
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Get())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));

    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    auto result = testObj->getNetworkState(ara::nm::proxy::NetworkStateProxy::m_proxyInstance);
    EXPECT_NE(result, NetworkStateType::kNoCom);
    EXPECT_NE(result, NetworkStateType::kFullCom);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: setProxyNull**
///
/// Description:
///       Test setNetworkState when proxy is null 
/// Expected Result:
///       Expect that Set() method is never called
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, setProxyNull)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService(false);

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::nm::proxy::NetworkStateProxy::m_proxyInstance = nullptr;
    testObj->setNetworkState(NetworkStateType::kFullCom, ara::nm::proxy::NetworkStateProxy::m_proxyInstance);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: setNetworkState**
///
/// Description:
///       Test setNetworkState when proxy is not null 
/// Expected Result:
///       Expect that Set() method is called
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, setNetworkState)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));

    uint8_t                              kInvalid = 2U;
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    NetworkStateType                     stateType = static_cast<NetworkStateType>(kInvalid);
    netStateStatusPromise.set_value(stateType);
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Set(_))
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    SetExpectationOnStartFindService();

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    testObj->setNetworkState(NetworkStateType::kFullCom, ara::nm::proxy::NetworkStateProxy::m_proxyInstance);

    testObj = nullptr;
}

TEST_F(NetworkStateProxyImplTest, setNetworkStateFutureToTimeout)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));

    uint8_t                              kInvalid = 2U;
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    NetworkStateType                     stateType = static_cast<NetworkStateType>(kInvalid);
    netStateStatusPromise.set_value(stateType);
    netStateStatusPromise.m_future.setResultToTimeOut();
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Set(_))
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    SetExpectationOnStartFindService();

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    testObj->setNetworkState(NetworkStateType::kFullCom, ara::nm::proxy::NetworkStateProxy::m_proxyInstance);

    testObj = nullptr;
}

TEST_F(NetworkStateProxyImplTest, setNetworkStateFutureToError)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));

    uint8_t                              kInvalid = 2U;
    ara::core::Promise<NetworkStateType> netStateStatusPromise;
    NetworkStateType                     stateType = static_cast<NetworkStateType>(kInvalid);
    netStateStatusPromise.set_value(stateType);
    netStateStatusPromise.m_future.setResultToError();
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Set(_))
        .Times(AtLeast(1))
        .WillRepeatedly(Return(netStateStatusPromise.get_future()));
    SetExpectationOnStartFindService();

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    testObj->setNetworkState(NetworkStateType::kFullCom, ara::nm::proxy::NetworkStateProxy::m_proxyInstance);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: subscriptionNotPossible**
///
/// Description:
///       Test subcription failed for both network handles 
/// Expected Result:
///       Expect Subscribe to return an unusable result
///
/// @endverbatim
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
        .WillOnce(Return(result));
    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Subscribe(1))
        .WillOnce(Return(result));

    SetExpectationOnStartFindService();
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    addProxy(testObj, inst);
    testObj->subscribeNetworkStateFields(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, nullptr);
    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_findServiceHandler, nullptr);

    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: pushElementsInsidePipcMapWithErrorInGetNmConfig**
///
/// Description:
///       Test if code will push elements inside the local pipc map
/// Expected Result:
///       Expect to have elements inside pipc map
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, pushElementsInsidePipcMapWithErrorInGetNmConfig)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(nullptr));
    SetExpectationOnStartFindService();

    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(ara::com::InstanceIdentifier("60000")));
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};

    ara::nm::proxy::NetworkStateProxy::m_findServiceHandler(m_serviceInstances, 0x0);
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: subscribeNetworkStateFieldsWithProxyReturnError**
///
/// Description:
///       Test subscribe network state fields with many errors returning in proxy 
/// Expected Result:
///       Error logs will be traced
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, subscribeNetworkStateFieldsWithProxyReturnError)
{
    SetExpectationOnStartFindService();
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, GetSubscriptionState())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(ara::com::SubscriptionState::kNotSubscribed));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, GetSubscriptionState())
        .Times(AtLeast(1))
        .WillRepeatedly(Return(ara::com::SubscriptionState::kNotSubscribed));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, SetReceiveHandler(_))
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkRequestedState, Subscribe(1))
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    EXPECT_CALL((*ara::nm::proxy::NetworkStateProxy::m_proxyInstance).NetworkCurrentState, Subscribe(1))
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))));

    bosch::vrte::stm::String error1 =
        "RegisterGetHandler failed: Invalid argument [0](network_state_impl.cpp:233,subscribeNetworkStateFields)";
    bosch::vrte::stm::String error2 =
        "NetworkRequestedState.Subscribe(1) failed: Core:22:0(network_state_impl.cpp:241,subscribeNetworkStateFields)";
    bosch::vrte::stm::String error3 =
        "NetworkCurrentState.Subscribe(1) failed: Core:22:0(network_state_impl.cpp:250,subscribeNetworkStateFields)";
    EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AtLeast(1));
    EXPECT_CALL(*g_mockCLogger, trace(CLogger::Context::EH, CLogger::LogLevel::Error,
                                      HasSubstr("RegisterGetHandler failed: Invalid argument [0]")));
    EXPECT_CALL(*g_mockCLogger, trace(CLogger::Context::EH, CLogger::LogLevel::Error,
                                      HasSubstr("NetworkRequestedState.Subscribe(1) failed: Invalid argument")));
    EXPECT_CALL(*g_mockCLogger, trace(CLogger::Context::EH, CLogger::LogLevel::Error,
                                      HasSubstr("NetworkCurrentState.Subscribe(1) failed: Invalid argument")));

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    testObj->subscribeNetworkStateFields(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, inst);

    ASSERT_NE(ara::nm::proxy::NetworkStateProxy::m_proxyInstance, nullptr);
    testObj = nullptr;
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: acceptEventFromEhErrorCases**
///
/// Description:
///       Test error cases handling in acceptEventFromEh
/// Expected Result:
///       Error/warn logs will be traced
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, acceptEventFromEhErrorCases)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(nullptr));
    SetExpectationOnStartFindService();

    ara::com::InstanceIdentifier inst("60000");
    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(inst));
    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    addProxy(testObj, inst);

    // Invalid event data
    EXPECT_CALL(*g_mockCLogger, trace(CLogger::Context::EH, CLogger::LogLevel::Error, HasSubstr("Invalid data:")));
    testObj->acceptEventFromEh(EV_NM_SET_NMH_STATE, "invalid_data");

    // network interface is not ready
    EXPECT_CALL(*g_mockCLogger,
                trace(CLogger::Context::EH, CLogger::LogLevel::Warn,
                      HasSubstr("Service interface from NM for instance ID: 50000 is not yet available")));
    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
    EXPECT_CALL(*g_mockCThread, start(_));
    testObj->acceptEventFromEh(EV_NM_SET_NMH_STATE, "50000;kFullCom");

    // Not support event
    EXPECT_CALL(*g_mockCLogger,
                trace(CLogger::Context::EH, CLogger::LogLevel::Debug, "<EV_NM_SET_NMH_STATE_SUCCESS><60000;kFullCom>"))
        .Times(0);
    testObj->acceptEventFromEh(EV_NM_SET_NMH_STATE_SUCCESS, "60000;kFullCom");
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: acceptEventFromEh_notFoundEventloop_RetryThreadIsNotRunning_startThreadSucess**
///
/// Description:
///       Test retry cases when NM sevice is not available, thread is not running
/// Expected Result:
///       Logs Warn will be traced, CThread::start() successfully
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, acceptEventFromEh_notFoundEventloop_RetryThreadIsNotRunning_startThreadSucess)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(nullptr));
    SetExpectationOnStartFindService();

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};

    EXPECT_CALL(*g_mockCLogger,
                trace(CLogger::Context::EH, CLogger::LogLevel::Warn,
                      HasSubstr("Service interface from NM for instance ID: 60000 is not yet available")));
    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
    EXPECT_CALL(*g_mockCThread, start(_)).WillOnce(Return(true));
    testObj->acceptEventFromEh(EV_NM_SET_NMH_STATE, "60000;kFullCom");
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: acceptEventFromEh_notFoundEventloop_RetryThreadIsNotRunning_startThreadFail**
///
/// Description:
///       Test retry cases when NM sevice is not available, thread is not running
/// Expected Result:
///       Logs Warn will be traced, CThread::start() unsuccessfully
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, acceptEventFromEh_notFoundEventloop_RetryThreadIsNotRunning_startThreadFail)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(nullptr));
    SetExpectationOnStartFindService();

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};

    EXPECT_CALL(*g_mockCLogger,
                trace(CLogger::Context::EH, CLogger::LogLevel::Warn,
                      HasSubstr("Service interface from NM for instance ID: 60000 is not yet available")));
    EXPECT_CALL(*g_mockCLogger, trace(CLogger::Context::EH, CLogger::LogLevel::Error,
                                      HasSubstr("Retry find NM service thread start error")));
    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(false));
    EXPECT_CALL(*g_mockCThread, start(_)).WillOnce(Return(false));
    testObj->acceptEventFromEh(EV_NM_SET_NMH_STATE, "60000;kFullCom");
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: acceptEventFromEh_notFoundEventloop_retryThreadRunning**
///
/// Description:
///       Test retry cases when NM sevice is not available, thread is running
/// Expected Result:
///       Logs Warn will be traced, CThread::start() won't be called
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, acceptEventFromEh_notFoundEventloop_retryThreadRunning)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(nullptr));
    SetExpectationOnStartFindService();

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};

    EXPECT_CALL(*g_mockCLogger, trace(CLogger::Context::EH, CLogger::LogLevel::Warn,
                                      HasSubstr("Service interface from NM for instance ID: 60000")));
    EXPECT_CALL(*g_mockCThread, isRunning()).WillOnce(Return(true));
    testObj->acceptEventFromEh(EV_NM_SET_NMH_STATE, "60000;kFullCom");
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleRetryFindNMService_foundServiceWhileRetrying**
///
/// Description:
///       Test handleRetryFindNMService, retry successfully at first time
/// Expected Result:
///       Logs Warn will be traced, CEventloop::push() is called
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, handleRetryFindNMService_foundServiceWhileRetrying)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    m_serviceInstances.push_back(ara::nm::proxy::NetworkStateProxy::HandleType(inst));
    addProxy(testObj, inst);
    testObj->m_retryEvents[inst] = {0U, "test", 0};

    EXPECT_CALL(*g_mockCLogger, trace(CLogger::Context::EH, CLogger::LogLevel::Warn,
                                      HasSubstr("Retry finding NM Service for instance ID: 60000 (1)")));
    EXPECT_CALL(*g_mockCEventLoop, push(0U, String("test"))).Times(1);
    testObj->handleRetryFindNMService();
}

/// @addtogroup NetworkStateProxyImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleRetryFindNMService_retryButNotFoundService**
///
/// Description:
///       Test handleRetryFindNMService, retry max time, delete event
/// Expected Result:
///       Logs Warn will be traced.
///
/// @endverbatim
TEST_F(NetworkStateProxyImplTest, handleRetryFindNMService_retryButNotFoundService)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillOnce(Return(m_testConfigStorage));
    SetExpectationOnStartFindService();

    std::unique_ptr<eh::NetworkStateProxyImpl> testObj{new eh::NetworkStateProxyImpl(m_eh, m_ecucfg)};
    ara::com::InstanceIdentifier               inst("60000");
    testObj->m_retryEvents[inst] = {0U, "test", 0};

    EXPECT_CALL(*g_mockCLogger, trace(CLogger::Context::EH, CLogger::LogLevel::Warn,
                                      HasSubstr("Retry finding NM Service for instance ID: 60000 (1)")));
    EXPECT_CALL(*g_mockCLogger, trace(CLogger::Context::EH, CLogger::LogLevel::Warn,
                                      HasSubstr("Retry finding NM Service for instance ID: 60000 (2)")));
    EXPECT_CALL(*g_mockCLogger, trace(CLogger::Context::EH, CLogger::LogLevel::Warn,
                                      HasSubstr("NM Service for instance ID: 60000 reached maximum times retry")));
    testObj->handleRetryFindNMService();
}
