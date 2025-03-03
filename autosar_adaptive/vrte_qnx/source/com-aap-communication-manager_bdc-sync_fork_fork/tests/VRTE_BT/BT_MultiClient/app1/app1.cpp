//================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH/ETAS GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH/ETAS GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//================================================================================

#include "RootlessExecution.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/core/initialization.h"
#include "com/testing/bt/multiclient/iapp1notification_skeleton.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <bitset>

static constexpr const char* MQ_APP_NAME = "/app1"; // unique identifier

namespace tests
{
namespace binarytests
{
namespace bt_multiclient
{
namespace
{
ara::com::InstanceIdentifier IApp1NotificationInstance("SOMEIP:802");

namespace bt_multiclient = com::testing::bt::multiclient;

class IApp1NotificationSkeletonImpl : public bt_multiclient::skeleton::IApp1NotificationSkeleton
{
public:
    using bt_multiclient::skeleton::IApp1NotificationSkeleton::IApp1NotificationSkeleton;

    ara::core::Future<com::testing::bt::multiclient::OutputSetDataApp1> SetDataApp1(const DataMessage data,
                                                                                    const uint8_t clientId) override
    {
        stock[clientId] = data;
        flags |= static_cast<uint8_t>(1U << clientId);
        if (flags == 0xFU)
        {
            dataSem.post();
        }

        ara::core::Promise<bt_multiclient::OutputSetDataApp1> promise;
        ara::core::Future<bt_multiclient::OutputSetDataApp1> future = promise.get_future();

        std::thread([clientId](ara::core::Promise<bt_multiclient::OutputSetDataApp1>&&
                                   p) { p.set_value(bt_multiclient::OutputSetDataApp1{clientId}); },
                    std::move(promise))
            .detach();

        return future;
    }

    ara::core::Future<void> SubscriptionOK() override
    {
        receivedSubscriptions++;
        if (receivedSubscriptions >= 4)
        {
            subscriptionSem.post();
        }
        ara::core::Promise<void> promise;
        promise.set_value();
        return promise.get_future();
    }

    /** @brief Collection of request message contents from clients. */
    std::array<DataMessage, 4> stock;
    /** @brief Collection of info who has already sent a request. */
    uint8_t flags{0};
    /** @brief Semaphore for checking all subscriptions received. */
    pipc::utils::Semaphore subscriptionSem{0, false};
    /** @brief Counter for received subscriptions. */
    size_t receivedSubscriptions{0};
    /** @brief Semaphore for checking all data received. */
    pipc::utils::Semaphore dataSem{0, false};
};
} // namespace

/// @brief Binary tests for MultiClient app.
/// @page BT_MultiClient
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_MultiClient
///     :id: TS_BT_MultiClient
///     :status: accepted
///     :tests: SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_interface
///
///         **Test Scope**
///             Testing that the multiple clients receive the Event of the same Service Interface and Service Instance
///             correctly.
///
///         **Test Design**
///             Create multiple clients and one server that offers a service, the clients receive the Event of that
///             Service Interface and Service Instance correctly.
///
///         .. doxygenpage:: BT_MultiClient_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}

namespace fixture
{
class BT_MultiClient : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        // Verify that we can run this app without root privileges
        SwitchToNonRoot(9999);
        log_init();
        ara::Runtime::GetInstance(MQ_APP_NAME);
    }

    static void TearDownTestSuite()
    {
        // Root privileges still needed to write test result file
        SwitchToRootUser();
    }
};
} // namespace fixture

using fixture::BT_MultiClient;

/// @page BT_MultiClient_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event Communication with the multiple client**
///
/// **Test Steps**
///     1. Server calls OfferService for IApp1Notification service and clients calls Subscribe
///     2. Server sends an event to clients
///     3. Each clients automatically send the received data back to server by using method
///     4. Server verifies the received data
///     5. Server calls StopOfferService
///
/// **Expected Result:**
///     1. Clients receive the event data and server receives the all method data correctly.
/// @endverbatim
/// @}
TEST_F(BT_MultiClient, EventMultiClient)
{
    INFO_PRINTF("IApp1NotificationSkeleton - OfferService");
    // HINT:
    // kEventSingleThread is required, as the Skeleton Methods need to be processed sequentially
    IApp1NotificationSkeletonImpl app1NotificationSkeleton(IApp1NotificationInstance,
                                                           ara::com::MethodCallProcessingMode::kEventSingleThread);
    app1NotificationSkeleton.OfferService();

    ASSERT_TRUE(app1NotificationSkeleton.subscriptionSem.waitFor(10s));

    // Send incremented data
    INFO_PRINTF("IApp1NotificationSkeleton - Sending event");
    auto data = app1NotificationSkeleton.DataApp1.Allocate();
    FillContainer(data.Value()->Data);
    data.Value()->Data[0] = 0;
    auto send_data        = *(data.Value());
    app1NotificationSkeleton.DataApp1.Send(std::move(data).Value());

    ASSERT_TRUE(app1NotificationSkeleton.dataSem.waitFor(10s))
        << "Not all method requests have been received, flags is: "
        << std::bitset<4>(app1NotificationSkeleton.flags).to_string();

    for (uint32_t j = 0; j < 4; j++)
    {
        // Check the received method data
        EXPECT_EQ(app1NotificationSkeleton.stock[j].Data, send_data.Data);
    }

    // Wait a bit for the other apps to get the reply before we go offline
    // HINT:
    // This is a 'natural' race condition, because going offline too early would result in the reply message being discarded.
    std::this_thread::sleep_for(1s);
}

} // namespace bt_multiclient
} // namespace binarytests
} // namespace tests
