//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "client_sock_utils.h"
#include "com/testing/bt/test_changeconfig/bt_changeconfig_serviceinterface_proxy.h"
#include "com/testing/bt/test_changeconfig/bt_changeconfig_serviceinterface_skeleton.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <string.h>

#define APP_NAME "/BT_ChangeConfig_app1" // unique identifier

using namespace com::testing::bt::test_changeconfig;
using namespace com::testing::bt::test_changeconfig::proxy;
using namespace com::testing::bt::test_changeconfig::skeleton;

std::string progName;

/*
 * Control socket to control the tests.
 */
std::unique_ptr<sock_utils::ClientSock> controlSocket;

class BT_ChangeConfig_ServiceInterfaceSkeletonImpl : public BT_ChangeConfig_ServiceInterfaceSkeleton
{
public:
    BT_ChangeConfig_ServiceInterfaceSkeletonImpl(const ara::com::InstanceIdentifier& instanceID)
        : BT_ChangeConfig_ServiceInterfaceSkeleton(instanceID)
    {
    }

    ara::core::Future<OutputmethodUint8> methodUint8(const uint8_t input0) override
    {
        ara::core::Promise<OutputmethodUint8> promise;
        promise.set_value(OutputmethodUint8{static_cast<uint8_t>(input0 + 1u)});
        return promise.get_future();
    }
};

///
/// @defgroup BT_ChangeConfig_tests ChangeConfig tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_ChangeConfig
///     :id: TS_BT_ChangeConfig
///     :status: accepted
///     :tests: SWS_CM_10386,
///             SC_COM_BINDING, SC_COM_GEN_SERVICE_IF, SC_COM_GEN_MAPPING, SC_COM_GEN_SERIALIZERS,
///             BP_DEP_ARA_SOMEIP, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR
///
///         **Test Design**
///             The same test program works correctly before and after changing network configuration.
///
///         .. doxygengroup:: BT_ChangeConfig_Test_Cases
///             :project: VRTE
/// @endverbatim
class BT_ChangeConfig : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);

        // The ip must be the ip of the scapy machine, and the port must be the same one
        // as in test_changeconfig.py.
        if (progName.find("fs2") != std::string::npos)
        {
            controlSocket.reset(new sock_utils::ClientSock("192.168.111.10", 5200));
        }
        else
        {
            controlSocket.reset(new sock_utils::ClientSock("192.168.111.11", 5200));
        }
        controlSocket->set_timeout(10);
    }

    // The general timeout used throughout the whole test for sem_wait or future_wait.
    const std::chrono::seconds timeout{100};
};

/// @addtogroup BT_ChangeConfig_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Change the network configuration(tcpPort, udpPort, udpCollectionBufferSizeThreshold) of proxy.**
///
/// **Test Steps**
///     #. App1 requests scapy to send OfferService.
///     #. App1 sends StartFindService.
///     #. App1 sends Subscribe.
///     #. App1 requests scapy to send Event.
///     #. App1 receives Event and verifies received data.
///     #. App1 requests scapy to wait for Method call.
///     #. App1 sends Method call twice.
///     #. App1 waits Method reply twice.
///     #. App1 verifies Method reply twice.
///     #. App1 requests scapy to send StopOfferService.
///
/// **Expected Result:**
///     #. App1 receives Event correctly.
///     #. App1 receives the response of the called Method correctly.
/// @endverbatim
TEST_F(BT_ChangeConfig, TestProxy)
{
    // Notify the other machine to offer ChangeConfigService.
    controlSocket->send_message(RequestType{OFFER_SERVICE});

    // Start finding ChangeConfigService.
    std::unique_ptr<BT_ChangeConfig_ServiceInterfaceProxy> changeConfigProxy
        = GetProxy<BT_ChangeConfig_ServiceInterfaceProxy>(changeConfigProxyInstance);
    ASSERT_NE(changeConfigProxy, nullptr);

    const size_t nrOfExpectedEvents = 1u;
    pipc::utils::Semaphore sem{0, false};
    std::vector<ara::com::SamplePtr<uint8_t>> samples;

    // Setup event handlers and subscribe
    SetEventHandlerToStoreReceivedData(changeConfigProxy->eventUint8, samples, sem, nrOfExpectedEvents);
    controlSocket->send_message(RequestType{EXPECT_EVENT_SUBSCRIBE});
    ASSERT_TRUE(SubscribeEvents(changeConfigProxy->eventUint8))
        << "Subscription to ChangeConfigService::eventUint8 did not complete";

    // Notify the other machine to send events with value 1.
    controlSocket->send_message(RequestType{SEND_EVENT});

    // Check that we didnt timeout and we got the correct values.
    EXPECT_TRUE(sem.waitFor(timeout));
    for (auto& sample : samples)
    {
        EXPECT_EQ(*sample, 1u);
    }

    // Notify the other machine to wait for method call.
    controlSocket->send_message(RequestType{EXPECT_METHOD_CALL});

    // Perform the method call.
    auto methodFuture1 = changeConfigProxy->methodUint8(2u);
    auto methodFuture2 = changeConfigProxy->methodUint8(3u);

    // Wait for the reply.
    ASSERT_EQ(methodFuture1.wait_for(timeout), ara::core::future_status::kReady);
    ASSERT_EQ(methodFuture2.wait_for(timeout), ara::core::future_status::kReady);

    // Check the reply.
    try
    {
        ASSERT_EQ(methodFuture1.get().outArg, 3u);
        ASSERT_EQ(methodFuture2.get().outArg, 4u);
    }
    catch (const ara::core::Exception& e)
    {
        ASSERT_TRUE(false) << e.Error();
    }

    controlSocket->send_message(RequestType{STOP_OFFER_SERVICE});
    ASSERT_TRUE(WaitForServiceUnavailable<BT_ChangeConfig_ServiceInterfaceProxy>(changeConfigProxyInstance));
}

/// @addtogroup BT_ChangeConfig_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Change the network configuration(tcpPort, udpPort, udpCollectionBufferSizeThreshold) of skeleton.**
///
/// **Test Steps**
///     #. App1 sends OfferService.
///     #. App1 requests scapy to send Subscribe.
///     #. App1 sends Event.
///     #. App1 requests scapy to send Method call twice.
///
/// **Expected Result:**
///     #. Scapy receives Event correctly.
///     #. Scapy receives the response of the called Method correctly.
/// @endverbatim
TEST_F(BT_ChangeConfig, TestSkeleton)
{
    BT_ChangeConfig_ServiceInterfaceSkeletonImpl changeConfigSkeleton(changeConfigSkeletonInstance);
    controlSocket->send_message(RequestType{EXPECT_OFFER_SERVICE});
    changeConfigSkeleton.OfferService();
    // Check the feedback from the scapy machine
    bool requestOk = false;
    controlSocket->get_message(requestOk);
    ASSERT_TRUE(requestOk);

    controlSocket->send_message(RequestType{SEND_EVENT_SUBSCRIBE});
    requestOk = false;
    controlSocket->get_message(requestOk);
    ASSERT_TRUE(requestOk);

    // Small sleep to avoid race condition in the gateway(someip) between subscribe and send event
    std::this_thread::sleep_for(5ms);
    controlSocket->send_message(RequestType{EXPECT_SEND_EVENT});
    changeConfigSkeleton.eventUint8.Send(1u);
    requestOk = false;
    controlSocket->get_message(requestOk);
    ASSERT_TRUE(requestOk);

    controlSocket->send_message(RequestType{SEND_METHOD});
    requestOk = false;
    controlSocket->get_message(requestOk);
    ASSERT_TRUE(requestOk);
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    progName = argv[0];
    return RUN_ALL_TESTS();
}
