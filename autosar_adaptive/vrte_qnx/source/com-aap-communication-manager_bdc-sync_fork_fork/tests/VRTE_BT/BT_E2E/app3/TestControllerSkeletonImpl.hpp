// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

#ifndef TEST_CONTROLLER_SKELETON_IMPL_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_HPP

#include "Definitions.hpp"
#include "com/testing/bt/e2e/idatae2eprotection_skeleton.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass              = com::testing::skeleton::TestControllerSkeleton;
    using ProtectedEventSkeleton = com::testing::bt::e2e::skeleton::IDataE2EProtectionSkeleton;
    using InstanceIdentifier     = ara::com::InstanceIdentifier;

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

            switch (profile)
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
                sendEvent(dataE2EProtectionSkeleton.ProtectMe_Profile7, repetitions, false);
                break;
            case kProfile11Nibble:
                sendEvent(dataE2EProtectionSkeleton.ProtectMe_Profile11DataModeNibble, repetitions, false);
                break;
            case kProfile11Both:
                sendEvent(dataE2EProtectionSkeleton.ProtectMe_Profile11DataModeBoth, repetitions, false);
                break;
            case kProfileNoE2E:
                sendEvent(dataE2EProtectionSkeleton.ProtectMe_NoE2E, repetitions);
                break;
            case kTlvProfile4:
                sendEventWithTlv(dataE2EProtectionSkeleton.ProtectMeTlv_Profile4, repetitions);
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
    void sendEvent(Event& event, uint32_t numOfTimes, bool useConstParameter = true)
    {
        if (useConstParameter)
        {
            for (uint32_t i = 0; i < numOfTimes; i++)
            {
                ProtectMeMessage data;
                FillContainer(data.Data);
                event.Send(data);
            }
        }
        else
        {
            for (uint32_t i = 0; i < numOfTimes; i++)
            {
                auto data = event.Allocate();
                assert(data.HasValue());
                FillContainer(data.Value()->Data);
                event.Send(std::move(data).Value());
            }
        }
    }

    template<typename Event>
    void sendEventWithTlv(Event& event, uint32_t numOfTimes)
    {
        ProtectMeMessageTlv data{ara::core::Optional<uint16_t>(0x3412),
                                 ara::core::Optional<ara::core::String>({"This is a test string!"}),
                                 ara::core::Optional<ara::core::Vector<uint16_t>>(
                                     ara::core::Vector<uint16_t>(7, 0x3333U))};

        for (uint32_t i = 0; i < numOfTimes; i++)
        {
            event.Send(data);
        }
    }

    ProtectedEventSkeleton dataE2EProtectionSkeleton;
};

#endif
