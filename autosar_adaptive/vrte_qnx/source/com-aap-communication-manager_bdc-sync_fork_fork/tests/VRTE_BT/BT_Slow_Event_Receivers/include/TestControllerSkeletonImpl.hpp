/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef TEST_CONTROLLER_SKELETON_IMPL_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_HPP

// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/ipc/testuint8notification_proxy.h"
#include "com/testing/bt/ipc/testuint8notification_skeleton.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

using namespace com::testing::bt::ipc::proxy;
using namespace com::testing::bt::ipc;

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass          = com::testing::skeleton::TestControllerSkeleton;
    using InstanceIdentifier = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID) : BaseClass(instanceID)
    {
    }

    uint8_t performFindService(uint8_t maxSampleCount)
    {
        uint8NotificationProxy = GetProxy<TestUint8NotificationProxy>(app1Uint8NotificationInstance);
        if (uint8NotificationProxy == nullptr)
        {
            std::cout << "Proxy not found" << std::endl;
            return 1;
        }
        auto subscribeSuccessful = uint8NotificationProxy->testUint8.Subscribe(maxSampleCount);
        if (!subscribeSuccessful)
        {
            std::cout << "Subscribe not successful with errorCode " << subscribeSuccessful.Error() << std::endl;
            return 1;
        }

        if (!WaitForEventSubscription(uint8NotificationProxy->testUint8))
        {
            std::cout << "Subscription pending -> TIMEOUT " << std::endl;
            return 1;
        }

        return 0;
    }

    uint8_t pollSamples()
    {
        auto res = uint8NotificationProxy->testUint8.GetNewSamples(
            [&](ara::com::SamplePtr<uint8_t const> sample) {
                auto temp_sample = std::move(sample);
                received.push_back(*temp_sample);
            },
            1UL);
        if (res.HasValue())
        {
            return static_cast<uint8_t>(res.Value());
        }
        return 0UL;
    }

    uint8_t checkValue(uint8_t expectedValue, uint8_t valueIdx)
    {
        if (expectedValue == received.at(valueIdx))
        {
            return EVENT_VALUE_CORRECT;
        }
        else
        {
            std::cout << "Actual vs Expected" << +received.at(valueIdx) << " - " << +expectedValue << std::endl;
            return EVENT_VALUE_INCORRECT;
        }
        return 255;
    }

    uint8_t checkFreeSampleCount(uint8_t freeSampleCount)
    {
        if (freeSampleCount == static_cast<uint8_t>(uint8NotificationProxy->testUint8.GetFreeSampleCount()))
        {
            return FREE_SAMPLE_COUNT_CORRECT;
        }
        else
        {
            return FREE_SAMPLE_COUNT_INCORRECT;
        }

        return 255;
    }

    ara::core::Future<com::testing::OutputcallCommand> callCommand(TestControllerMsgContainer myMsg) override
    {
        ara::core::Promise<com::testing::OutputcallCommand> promise;
        com::testing::OutputcallCommand returnValue;
        TestControllerMsg responseMsgContainer;

        TestControllerMsg* requestMsg = reinterpret_cast<TestControllerMsg*>(&myMsg);

        switch (requestMsg->index())
        {
        case TestControllerMsgs::kPerformFindService:
        {
            auto returnCode = performFindService(
                requestMsg->get<TestControllerMsgs::PerformFindService>().maxSampleCount);

            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{returnCode});
        }
        break;

        case TestControllerMsgs::kPollSamples:
        {
            auto res = pollSamples();
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{res});
        }
        break;

        case TestControllerMsgs::kCheckValue:
        {
            auto expected_value = requestMsg->get<TestControllerMsgs::CheckValue>().expectedValue;
            auto valueIdx       = requestMsg->get<TestControllerMsgs::CheckValue>().valueIdx;

            uint8_t returnCode  = checkValue(expected_value, valueIdx);
            std::cout << "Received: ";
            for (auto i : received)
            {
                std::cout << (unsigned)i << " : ";
            }
            std::cout << std::endl;

            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{returnCode});
        }
        break;

        case TestControllerMsgs::kCheckFreeSampleCount:
        {
            uint8_t returnCode = checkFreeSampleCount(
                requestMsg->get<TestControllerMsgs::CheckFreeSampleCount>().freeSampleCount);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{returnCode});
        }

        break;

        case TestControllerMsgs::kResetProxy:
        {
            uint8NotificationProxy->testUint8.Unsubscribe();
            uint8NotificationProxy.reset();
            received.clear();
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        default:
            LOG_WARN("Unknown Command!");
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
            break;
        }

        ara::core::Array<uint8_t, 64>* responseMsg = reinterpret_cast<ara::core::Array<uint8_t, 64>*>(
            &responseMsgContainer);
        returnValue.response = *responseMsg;
        promise.set_value(returnValue);
        return promise.get_future();
    }

    std::unique_ptr<TestUint8NotificationProxy> uint8NotificationProxy{nullptr};
    std::vector<uint8_t> received;
};
#endif
