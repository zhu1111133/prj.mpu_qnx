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
#include "com/testing/bt/multiclient/iapp1notification_proxy.h"
#include "utils_new.h"

#include "gtest/gtest.h"

namespace bt_multiclient = com::testing::bt::multiclient;

class BT_MultiClient : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        // Verify that we can run this app without root privileges
        SwitchToNonRoot(10000 + clientId);
        log_init();
        ara::Runtime::GetInstance(MQ_APP_NAME);
    }

    static void TearDownTestSuite()
    {
        // Root privileges still needed to write test result file
        SwitchToRootUser();
    }
};

TEST_F(BT_MultiClient, MultiClient)
{
    ara::com::InstanceIdentifier IApp1NotificationInstance("SOMEIP:802");
    INFO_PRINTF("IApp1NotificationProxy - FindService");
    auto app1NotificationProxy = GetProxy<bt_multiclient::proxy::IApp1NotificationProxy>(IApp1NotificationInstance);
    ASSERT_TRUE(app1NotificationProxy);

    ara::com::SampleContainer<ara::com::SamplePtr<DataMessage const>> samples;
    pipc::utils::Semaphore sampleSem{0, false};

    // Setup event handlers and subscribe
    ara::core::Result<void> result = app1NotificationProxy->DataApp1.SetReceiveHandler([&]() {
        auto result = app1NotificationProxy->DataApp1.GetNewSamples([&](ara::com::SamplePtr<DataMessage const> sample) {
            samples.push_back(std::move(sample));
            sampleSem.post();
        });
    });

    INFO_PRINTF("IApp1NotificationProxy - Subscribe");
    app1NotificationProxy->DataApp1.Subscribe(10);
    WaitForEventSubscription(app1NotificationProxy->DataApp1);

    app1NotificationProxy->SubscriptionOK();

    ASSERT_TRUE(sampleSem.waitFor(10s));

    ara::core::Future<bt_multiclient::OutputSetDataApp1> future = app1NotificationProxy->SetDataApp1(*samples[0],
                                                                                                     clientId);

    ASSERT_EQ(future.wait_for(std::chrono::seconds(10)), ara::core::future_status::kReady);
    EXPECT_EQ(future.get().ClientIdReply, clientId);
}
