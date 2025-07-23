/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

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
        : BaseClass(instanceID), countOfferService(0U), countStopOfferService(0U), testSkeleton(appInstance)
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
            countOfferService++;

            if(clientCount == countOfferService)
            {
                testSkeleton.OfferService();
                countOfferService = 0U;
            }

            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0U});
        }
        break;

        case TestControllerMsgs::kStopOfferService:
        {
            countStopOfferService++;

            if(clientCount == countStopOfferService)
            {
                testSkeleton.StopOfferService();
                countStopOfferService = 0U;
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
    uint8_t countOfferService, countStopOfferService;
    TestInterfaceSkeleton testSkeleton;
};

#endif
