/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef TEST_CONTROLLER_SKELETON_IMPL_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_HPP

// #define STDOUT_MAX_LOG_LEVEL 6
#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/test_restart/bt_restart_serviceinterface_skeleton.h"
#include "com/testing/testcontroller_skeleton.h"

#include <signal.h>

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass          = com::testing::skeleton::TestControllerSkeleton;
    using RestartSkeleton    = com::testing::bt::test_restart::skeleton::BT_Restart_ServiceInterfaceSkeleton;
    using InstanceIdentifier = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID)
        : BaseClass(instanceID), restartSkeleton(restartInstance)
    {
        restartSkeleton.OfferService();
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
            INFO_PRINTF("RestartSkeleton offer");
            restartSkeleton.OfferService();
            responseMsgContainer.emplace(TestControllerMsgs::Ok{});
        }
        break;

        case TestControllerMsgs::kStopOfferService:
        {
            INFO_PRINTF("RestartSkeleton stop offer");
            restartSkeleton.StopOfferService();
            responseMsgContainer.emplace(TestControllerMsgs::Ok{});
        }
        break;

        case TestControllerMsgs::kShutdown:
        {
            INFO_PRINTF("RestartSkeleton shutdown(SIGTERM)");
            raise(SIGTERM);
            responseMsgContainer.emplace(TestControllerMsgs::Ok{});
        }
        break;

        case TestControllerMsgs::kSendUint8Event:
        {
            INFO_PRINTF("RestartSkeleton send event");
            uint8_t value       = requestMsg->get<TestControllerMsgs::SendUint8Event>().value;
            uint8_t repetitions = requestMsg->get<TestControllerMsgs::SendUint8Event>().numberOfRepetitions;
            sendEvent(restartSkeleton.eventUint8, value, repetitions);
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

    RestartSkeleton restartSkeleton;
};

#endif
