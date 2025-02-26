/// © 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#ifndef TEST_CONTROLLER_SKELETON_IMPL_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_HPP

#define STDOUT_MAX_LOG_LEVEL 100

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/multipledeployments/testinterface_skeleton.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass    = com::testing::skeleton::TestControllerSkeleton;
    using TestSkeleton = com::testing::bt::multipledeployments::skeleton::TestInterfaceSkeleton;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceId)
        : BaseClass(instanceId),
          testSkeletonImplicit(ipcImplicitInstanceId),
          testSkeletonExplicit(ipcExplicitInstanceId)
    {
    }

    ara::core::Future<com::testing::OutputcallCommand> callCommand(TestControllerMsgContainer myMsg) override
    {
        ara::core::Promise<com::testing::OutputcallCommand> promise;
        com::testing::OutputcallCommand returnValue;
        TestControllerMsg responseMsgContainer;

        TestControllerMsg* requestMsg = reinterpret_cast<TestControllerMsg*>(&myMsg);

        ServiceType service    = requestMsg->get<TestControllerMsgs::SendEvents>().service;
        TestSkeleton* skeleton = nullptr;
        switch (service)
        {
        case ServiceType::kIpcExplicit:
            skeleton = &testSkeletonExplicit;
            break;

        case ServiceType::kIpcImplicit:
            skeleton = &testSkeletonImplicit;
            break;

        case ServiceType::kSomeip1:
        case ServiceType::kSomeip2:
        default:
            break;
        }

        if (skeleton != nullptr)
        {
            switch (requestMsg->index())
            {
            case TestControllerMsgs::kOfferService:
            {
                skeleton->OfferService();
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0U});
            }
            break;

            case TestControllerMsgs::kSendEvents:
            {
                uint8_t nrOfTimes = requestMsg->get<TestControllerMsgs::SendEvents>().nrOfEvents;
                auto& event       = skeleton->testEvent;
                for (uint8_t i = 0U; i < nrOfTimes; i++)
                {
                    auto data     = event.Allocate();
                    *data.Value() = static_cast<uint8_t>(i + 127U);
                    event.Send(std::move(data).Value());
                }
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0U});
            }
            break;

            default:
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1U});
                break;
            }
        }
        else
        {
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1U});
        }

        ara::core::Array<uint8_t, 64>* responseMsg = reinterpret_cast<ara::core::Array<uint8_t, 64>*>(
            &responseMsgContainer);
        returnValue.response = *responseMsg;
        promise.set_value(returnValue);
        return promise.get_future();
    }

    TestSkeleton testSkeletonImplicit;
    TestSkeleton testSkeletonExplicit;
};

#endif
