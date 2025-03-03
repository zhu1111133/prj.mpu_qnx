/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef TEST_CONTROLLER_SKELETON_IMPL_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_HPP

#define STDOUT_MAX_LOG_LEVEL 100

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/e2e/idatae2eprotection_skeleton.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass                     = com::testing::skeleton::TestControllerSkeleton;
    using ProtectedEventSkeleton        = com::testing::bt::e2e::skeleton::IDataE2EProtectionSkeleton;
    using InstanceIdentifier            = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID)
        : BaseClass(instanceID), dataE2EProtectionSkeleton(dataE2EProtectionInstance)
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
            dataE2EProtectionSkeleton.OfferService();
            responseMsgContainer.emplace(TestControllerMsgs::Ok{});
        }
        break;

        case TestControllerMsgs::kStopOfferService:
        {
            dataE2EProtectionSkeleton.StopOfferService();
            responseMsgContainer.emplace(TestControllerMsgs::Ok{});
        }
        break;

        case TestControllerMsgs::kSendProtectedEvent:
        {
            ProfileType profile = requestMsg->get<TestControllerMsgs::SendProtectedEvent>().profile;
            uint8_t repetitions = requestMsg->get<TestControllerMsgs::SendProtectedEvent>().numberOfRepetitions;

            switch(profile)
            {
                case kProfile4:
                    sendEvent(dataE2EProtectionSkeleton.ProtectMe_Profile4, repetitions);
                    break;
                case kProfile5:
                    sendEvent(dataE2EProtectionSkeleton.ProtectMe_Profile5, repetitions);
                    break;
                case kProfile6:
                    sendEvent(dataE2EProtectionSkeleton.ProtectMe_Profile6, repetitions);
                    break;
                case kProfile7:
                    sendEvent(dataE2EProtectionSkeleton.ProtectMe_Profile7, repetitions);
                    break;
                case kProfile11Nibble:
                    sendEvent(dataE2EProtectionSkeleton.ProtectMe_Profile11DataModeNibble, repetitions);
                    break;
                case kProfile11Both:
                    sendEvent(dataE2EProtectionSkeleton.ProtectMe_Profile11DataModeBoth, repetitions);
                    break;
            }

            responseMsgContainer.emplace(TestControllerMsgs::MsgReplySendProtectedEvent{0});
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

    template<typename Event>
    void sendEvent(Event& event, uint32_t numOfTimes)
    {
        for (uint32_t i = 0; i < numOfTimes; i++)
        {
            auto data = event.Allocate();
            assert(data.HasValue());
            FillContainer(data.Value()->Data);
            event.Send(std::move(data).Value());
        }
    }

    ProtectedEventSkeleton dataE2EProtectionSkeleton;
};

#endif
