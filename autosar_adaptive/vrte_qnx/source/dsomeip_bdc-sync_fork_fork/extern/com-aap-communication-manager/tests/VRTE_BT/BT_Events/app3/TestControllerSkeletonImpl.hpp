/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef TEST_CONTROLLER_SKELETON_IMPL_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_HPP

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "SkeletonImpls.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/api/iapp3notification_skeleton.h"
#include "com/testing/bt/api/setgethandlertest_skeleton.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

using namespace com::testing::bt::api::skeleton;
using namespace com::testing::bt::api;

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass          = com::testing::skeleton::TestControllerSkeleton;
    using InstanceIdentifier = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID)
        : BaseClass(instanceID),
          app3NotificationSkeleton(IApp3NotificationInstance),
          setGetHandlerTestSkeleton(SetGetHandlerTestInstance)
    {
        INFO_PRINTF("Offering IApp3Notification");
        app3NotificationSkeleton.OfferService();
        setGetHandlerTestSkeleton.OfferService();
    }

    ara::core::Future<com::testing::OutputcallCommand> callCommand(TestControllerMsgContainer myMsg) override
    {
        ara::core::Promise<com::testing::OutputcallCommand> promise;
        com::testing::OutputcallCommand returnValue;
        TestControllerMsg responseMsgContainer;

        TestControllerMsg* requestMsg = reinterpret_cast<TestControllerMsg*>(&myMsg);

        switch (requestMsg->index())
        {
        case TestControllerMsgs::kSendDataApp3Event:
        {
            size_t repetitions = requestMsg->get<TestControllerMsgs::SendDataApp3Event>().numberOfRepetitions;
            bool success       = true;
            for (size_t i = 0; i < repetitions; i++)
            {
                auto data = app3NotificationSkeleton.DataApp3.Allocate();
                FillContainer(data.Value()->Data);
                auto sendResult = app3NotificationSkeleton.DataApp3.Send(std::move(data).Value());
                success &= sendResult.HasValue();

                // Send a nullptr which shouldn't get an error
                sendResult = app3NotificationSkeleton.DataApp3.Send(std::move(data).Value());
                success &= sendResult.HasValue();
            }
            if (success)
            {
                responseMsgContainer.emplace(TestControllerMsgs::Ok{});
            }
            else
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReplyGeneralErrorCode{1});
            }
        }
        break;

        case TestControllerMsgs::kSendDataApp3MultipleAllocates:
        {
            size_t repetitions = requestMsg->get<TestControllerMsgs::SendDataApp3MultipleAllocates>().numberOfAllocates;
            for (size_t i = 0; i < repetitions; i++)
            {
                auto allocatedDataResult = app3NotificationSkeleton.DataApp3.Allocate();
                auto& dataContainer      = allocatedDataResult.Value()->Data;
                for (size_t j = 0U; j < dataContainer.size(); j++)
                {
                    size_t offset    = i;
                    dataContainer[j] = static_cast<uint8_t>((j + offset) % 255);
                }

                if (i == repetitions - 1U)
                {
                    auto sendResult = app3NotificationSkeleton.DataApp3.Send(std::move(allocatedDataResult).Value());
                    bool success    = sendResult.HasValue();
                    if (success)
                    {
                        responseMsgContainer.emplace(TestControllerMsgs::Ok{});
                    }
                    else
                    {
                        responseMsgContainer.emplace(TestControllerMsgs::MsgReplyGeneralErrorCode{1});
                    }
                }
            }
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

    IApp3NotificationSkeleton app3NotificationSkeleton;
    SetGetHandlerTestSkeletonImpl setGetHandlerTestSkeleton;
};

#endif
