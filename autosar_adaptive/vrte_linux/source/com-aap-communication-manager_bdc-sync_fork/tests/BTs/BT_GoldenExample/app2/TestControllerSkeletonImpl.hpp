/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef TEST_CONTROLLER_SKELETON_IMPL_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_HPP

// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "com/testing/bt/test_example/bt_example_serviceinterface_skeleton.h"
#include "com/testing/testcontroller_skeleton.h"

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass          = com::testing::skeleton::TestControllerSkeleton;
    using ExampleSkeleton    = com::testing::bt::test_example::skeleton::BT_Example_ServiceInterfaceSkeleton;
    using InstanceIdentifier = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID)
        : BaseClass(instanceID), exampleSkeleton(exampleInstance)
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
            exampleSkeleton.OfferService();
            responseMsgContainer.emplace(TestControllerMsgs::Ok{});
        }
        break;

        case TestControllerMsgs::kStopOfferService:
        {
            exampleSkeleton.StopOfferService();
            responseMsgContainer.emplace(TestControllerMsgs::Ok{});
        }
        break;

        case TestControllerMsgs::kSendUint8Event:
        {
            uint8_t value       = requestMsg->get<TestControllerMsgs::SendUint8Event>().value;
            uint8_t repetitions = requestMsg->get<TestControllerMsgs::SendUint8Event>().numberOfRepetitions;
            sendEvent(exampleSkeleton.eventUint8, value, repetitions);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReplySendUint8Event{0});
        }
        break;

        default:
            responseMsgContainer.emplace(TestControllerMsgs::MsgReplyGeneralErrorCode{1});
            break;
        }

        ara::core::Array<uint8_t, 64>* responseMsg = reinterpret_cast<ara::core::Array<uint8_t, 64>*>(
            &responseMsgContainer);
        returnValue.response = *responseMsg;
        promise.set_value(returnValue);
        return promise.get_future();
    }

    template<typename Event, typename ValueType>
    void sendEvent(Event& event, const ValueType& value, uint32_t numOfTimes)
    {
        for (uint32_t i = 0; i < numOfTimes; i++)
        {
            event.Send(value);
        }
    }

    ExampleSkeleton exampleSkeleton;
};

#endif
