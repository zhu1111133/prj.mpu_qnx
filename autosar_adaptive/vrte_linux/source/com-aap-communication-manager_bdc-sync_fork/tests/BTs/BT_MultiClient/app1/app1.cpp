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

#include "RootlessExecution.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/core/initialization.h"
#include "com/testing/bt/multiclient/iapp1notification_skeleton.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <bitset>

static constexpr const char* MQ_APP_NAME = "/server"; // unique identifier
ara::com::InstanceIdentifier IApp1NotificationInstance("802");

namespace bt_multiclient = com::testing::bt::multiclient;

///
/// @defgroup BT_EventMultiClient_tests EventMultiClient tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_EventMultiClient
///     :id: TS_BT_EventMultiClient
///     :status: accepted
///     :tests:
///
///         **Test Design**
///             Testing that the multiple clients receive the Event of the same Service Interface and Service Instance
///             correctly.
///
///         .. doxygengroup:: BT_EventMultiClient_Test_Cases
///             :project: VRTE
/// @endverbatim
class BT_EventMultiClient : public testing::Test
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
        SwitchToRoot();
    }
};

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
        promise.set_value(bt_multiclient::OutputSetDataApp1{clientId});

        return promise.get_future();
    }

    void SubscriptionOK() override
    {
        receivedSubscriptions++;
        if (receivedSubscriptions >= 4)
        {
            subscriptionSem.post();
        }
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

/// @addtogroup BT_EventMultiClient_Test_Cases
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
TEST_F(BT_EventMultiClient, EventMultiClient)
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
