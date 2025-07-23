//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef TEST_CONTROLLER_SKELETON_IMPL_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_HPP

// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "SkeletonImpls.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/testcontroller_skeleton.h"

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass          = com::testing::skeleton::TestControllerSkeleton;
    using InstanceIdentifier = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl(const com::InstanceSpecifier& instanceID)
        : BaseClass(instanceID), exampleSkeleton(instanceSpecifierServiceAProvided)
    {
        exampleSkeleton.fieldUint8.RegisterSetHandler([&](const TestData& dataToBeSet) {
            ara::core::Promise<TestData> promise;
            promise.set_value(dataToBeSet);
            return promise.get_future();
        });
    }

    ara::core::Future<com::testing::OutputcallCommand> callCommand(TestControllerMsgContainer myMsg) override
    {
        INFO_PRINTF("App2: callCommand");

        ara::core::Promise<com::testing::OutputcallCommand> promise;
        com::testing::OutputcallCommand returnValue;
        TestControllerMsg responseMsgContainer;

        TestControllerMsg* requestMsg = reinterpret_cast<TestControllerMsg*>(&myMsg);

        switch (requestMsg->index())
        {
        case TestControllerMsgs::kOfferService:
        {
            INFO_PRINTF("App2: callCommand: kOfferService");
            exampleSkeleton.fieldUint8.Update(228U);
            exampleSkeleton.OfferService();
            responseMsgContainer.emplace(TestControllerMsgs::Ok{});
        }
        break;

        case TestControllerMsgs::kStopOfferService:
        {
            INFO_PRINTF("App2: callCommand: kStopOfferService");
            exampleSkeleton.StopOfferService();
            responseMsgContainer.emplace(TestControllerMsgs::Ok{});
        }
        break;

        case TestControllerMsgs::kSendUint8Event:
        {
            INFO_PRINTF("App2: callCommand: kSendUint8Event");
            uint8_t value       = requestMsg->get<TestControllerMsgs::SendUint8Event>().value;
            uint8_t repetitions = requestMsg->get<TestControllerMsgs::SendUint8Event>().numberOfRepetitions;
            sendEvent(exampleSkeleton.eventUint8, value, repetitions);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReplySendUint8Event{0});
        }
        break;

        case TestControllerMsgs::kUpdateField:
        {
            uint8_t value = requestMsg->get<TestControllerMsgs::UpdateField>().value;
            exampleSkeleton.fieldUint8.Update(value);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReplyUpdateField{0U});
        }
        break;

        default:
            INFO_PRINTF("App2: callCommand: <unknown>");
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

    ServiceASkeletonImpl exampleSkeleton;
};

#endif
