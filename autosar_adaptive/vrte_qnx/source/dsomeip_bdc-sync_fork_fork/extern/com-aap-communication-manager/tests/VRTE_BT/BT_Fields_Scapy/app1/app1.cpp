//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#include "FieldSkeletonImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/exception.h"
#include "ara/core/initialization.h"
#include "client_sock_utils.h"
#include "com/testing/bt/fields/ifield_proxy.h"
#include "utils_new.h"

using namespace com::testing::bt::fields;
using namespace com::testing::bt::fields::proxy;
// using SMState = ara::com::e2e::SMState;
// using E2EErrc = ara::com::e2e::E2EErrorDomain::Errc;

#define MQ_APP_NAME "/app1" // unique identifier

namespace tests
{
namespace binarytests
{
namespace bt_fields_scapy
{
namespace
{
enum RequestType : uint8_t
{
    WAIT_FOR_OFFER_SERVICE           = 1,
    WAIT_FOR_STOP_OFFER              = 2,
    OFFER_SERVICE                    = 3,
    PERFORM_GET_CALL                 = 4,
    PERFORM_SET_CALL                 = 5,
    SUBSCRIBE_FIELD_NOTIFY           = 6,
    EXPECT_SUBSCRIPTION_FIELD_NOTIFY = 7,
    EXPECT_GET_CALL                  = 8,
    EXPECT_SET_CALL                  = 9
};

std::unique_ptr<sock_utils::ClientSock> controlSocket;
} // namespace

/// @brief Binary scapy tests for COM Fields
/// @page BT_Fields_Scapy
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_Fields_Scapy
///     :id: TS_BT_Fields_Scapy
///     :status: accepted
///     :tests: SWS_CM_EXT_10293_1, SWS_CM_EXT_10323_1, SWS_CM_EXT_10325_1, SWS_CM_EXT_10333_1, SWS_CM_EXT_10335_1,
///             SWS_CM_EXT_10344_1, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///             Testing that the COM Fields APIs are working properly between different machines using scapy python lib.
///
///         **Test Design**
///             Test fields using scapy. Test setup consists of starting two machines. One which will contain adaptive
///             applications, and one which will run python scripts which uses Scapy for SOMEIP message creation. Once
///             the adaptive test application is ready, it will use the controlSocket as a syncronization mechanism to
///             perform the test cases. This test will verify requirements, related to fields, that cannot be verified
///             using adaptive to adaptive tests, eg:
///             * correct message structure on the network
///             * correct message information on the network
///
///             !Note: Skeleton tests should come first then the proxy ones. If the tests are mixed,
///             the tests will fail at the session id check in scapy.
///
///         .. doxygenpage:: BT_Fields_Scapy_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}

namespace fixture
{
class BT_Fields_Scapy : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(MQ_APP_NAME);

        controlSocket.reset(new sock_utils::ClientSock("192.168.111.11", 5200));
        controlSocket->set_timeout(5);
    }
};
} // namespace fixture

using fixture::BT_Fields_Scapy;

/// @page  BT_Fields_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Server test for Field Communication when the get and set and are requested by the proxy
/// and notifications are received from the field event**
///
/// **Test Steps**
///     1. Server offer service that has a Field with a getter, setter and notify.
///     2. FS2 (Scapy) calls the Field getter and checks received payload.
///     3. FS2 (Scapy) calls the Field setter and checks received payload.
///     4. FS2 (Scapy) subscribes to the Field Event, received notification and checks received data.
///
/// **Expected Result:**
///     1. When FS2 performs the getter call, the payload is the same as the expected data
///     2. When FS2 performs the setter call, the payload is the same as the expected data
///     3. When FS2 receives a notification, the payload is the same as the expected data
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10293_1, SWS_CM_EXT_10323_1, SWS_CM_EXT_10325_1, SWS_CM_EXT_10333_1, SWS_CM_EXT_10335_1,
/// SWS_CM_EXT_10344_1]}
/// @}
namespace server
{
TEST_F(BT_Fields_Scapy, TestGetSetNotifyFieldServer)
{
    INFO_PRINTF("Create Skeleton with the processing mode kEventSingleThread");
    FieldSkeleton fieldPublisher(ara::com::InstanceIdentifier("SOMEIP:1111"),
                                 ara::com::MethodCallProcessingMode::kEventSingleThread);

    fieldPublisher.Field.RegisterGetHandler([&]() {
        ara::core::Promise<uint16_t> promise;
        promise.set_value(7);
        return promise.get_future();
    });

    fieldPublisher.Field.RegisterSetHandler([&](const uint16_t& valueToBeSet) {
        ara::core::Promise<uint16_t> promise;
        promise.set_value(valueToBeSet);
        return promise.get_future();
    });

    fieldPublisher.Field.Update(0);
    controlSocket->send_message(RequestType{WAIT_FOR_OFFER_SERVICE});
    fieldPublisher.OfferService();

    // Send Subscribe request and receive acknowledgement response
    controlSocket->send_message(RequestType{SUBSCRIBE_FIELD_NOTIFY});
    // Wait for request
    fieldPublisher.sem.waitFor(1s);

    // Sent get request and receives response
    controlSocket->send_message(RequestType{PERFORM_GET_CALL});
    // Wait for request
    fieldPublisher.sem.waitFor(1s);

    // Send set request and receives notification message and setter response
    controlSocket->send_message(RequestType{PERFORM_SET_CALL});
    // Wait for request
    fieldPublisher.sem.waitFor(1s);

    controlSocket->send_message(RequestType{WAIT_FOR_STOP_OFFER});
}
} // namespace server

/// @page BT_Fields_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Client test Field Communication when the get and set and are requested by the proxy
/// and notifications are received from the field event**
///
/// **Test Steps**
///     1. Server (Scapy) offer service that has a Field with a getter, setter and notify.
///     2. FS2 subscribes to the Field Event, server receives the request and sends the acknowledgement.
///     3. FS2 calls the Field getter, server gets the request, sends the notification and the response.
///     4. FS2 calls the Field setter and checks received payload.
///
/// **Expected Result:**
///     1. When server receives the subscription request, checks the message to have the required info.
///     2. When server receives the getter call, the payload is the same as the expected data
///     3. When server receives the setter call, the payload is the same as the expected data
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10323_1, SWS_CM_EXT_10333_1, SWS_CM_EXT_10344_1]}
/// @}
namespace client
{
TEST_F(BT_Fields_Scapy, TestGetSetNotifyFieldClient)
{
    controlSocket->send_message(RequestType{OFFER_SERVICE});

    INFO_PRINTF("IFieldProxy - GetProxy");
    auto proxy = GetProxy<IFieldProxy>(ara::com::InstanceIdentifier("SOMEIP:1112"));
    ASSERT_TRUE(proxy);

    proxy->Field.Subscribe(10);
    controlSocket->send_message(RequestType{EXPECT_SUBSCRIPTION_FIELD_NOTIFY});
    WaitForEventSubscription(proxy->Field);

    controlSocket->send_message(RequestType{EXPECT_GET_CALL});

    auto future_get = proxy->Field.Get();
    ASSERT_EQ(future_get.wait_for(10s), ara::core::future_status::kReady) << "Get call timed out.";
    auto result_get = future_get.GetResult();

    controlSocket->send_message(RequestType{EXPECT_SET_CALL});

    std::uint16_t valueToSet = 3;
    auto future_set          = proxy->Field.Set(valueToSet);
    ASSERT_EQ(future_set.wait_for(10s), ara::core::future_status::kReady) << "Set call timed out.";
    auto result_set = future_set.GetResult();
}
} // namespace client

} // namespace bt_fields_scapy
} // namespace binarytests
} // namespace tests
