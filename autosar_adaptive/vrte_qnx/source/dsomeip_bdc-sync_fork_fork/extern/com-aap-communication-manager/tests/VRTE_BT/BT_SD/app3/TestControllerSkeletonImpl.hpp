//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#ifndef TEST_CONTROLLER_SKELETON_IMPL_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_HPP

#define STDOUT_MAX_LOG_LEVEL 100

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/sd/testinterface_skeleton.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass             = com::testing::skeleton::TestControllerSkeleton;
    using TestInterfaceSkeleton = com::testing::bt::sd::skeleton::TestInterfaceSkeleton;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID)
        : BaseClass(instanceID),
          countOfferService1(0U),
          countOfferService2(0U),
          countStopOfferService1(0U),
          countStopOfferService2(0U),
          testSkeleton1(appInstance),
          testSkeleton2(appInstance2)
    {
    }

    ara::core::Future<com::testing::OutputcallCommand> callCommand(TestControllerMsgContainer myMsg) override
    {
        ara::core::Promise<com::testing::OutputcallCommand> promise;
        com::testing::OutputcallCommand returnValue;
        TestControllerMsg responseMsgContainer;

        TestControllerMsg* requestMsg = reinterpret_cast<TestControllerMsg*>(&myMsg);

        switch (requestMsg->index())
        {
        case TestControllerMsgs::kOfferService:
        {
            uint8_t instanceId = requestMsg->get<TestControllerMsgs::OfferService>().instanceId;
            if (instanceId == kInstance1)
            {
                countOfferService1++;
                if (clientCount == countOfferService1)
                {
                    testSkeleton1.OfferService();
                    countOfferService1 = 0U;
                }
            }
            if (instanceId == kInstance2)
            {
                countOfferService2++;
                if (clientCount == countOfferService2)
                {
                    testSkeleton2.OfferService();
                    countOfferService2 = 0U;
                }
            }
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0U});
        }
        break;

        case TestControllerMsgs::kStopOfferService:
        {
            uint8_t instanceId = requestMsg->get<TestControllerMsgs::StopOfferService>().instanceId;
            if (instanceId == kInstance1)
            {
                countStopOfferService1++;
                if (clientCount == countStopOfferService1)
                {
                    testSkeleton1.StopOfferService();
                    countStopOfferService1 = 0U;
                }
            }
            if (instanceId == kInstance2)
            {
                countStopOfferService2++;
                if (clientCount == countStopOfferService2)
                {
                    testSkeleton2.StopOfferService();
                    countStopOfferService2 = 0U;
                }
            }
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0U});
        }
        break;

        default:
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1U});
            break;
        }

        ara::core::Array<uint8_t, 64>* responseMsg = reinterpret_cast<ara::core::Array<uint8_t, 64>*>(
            &responseMsgContainer);
        returnValue.response = *responseMsg;
        promise.set_value(returnValue);
        return promise.get_future();
    }

    const uint8_t clientCount = 2U;
    uint8_t countOfferService1, countOfferService2, countStopOfferService1, countStopOfferService2;
    TestInterfaceSkeleton testSkeleton1, testSkeleton2;
};

#endif
