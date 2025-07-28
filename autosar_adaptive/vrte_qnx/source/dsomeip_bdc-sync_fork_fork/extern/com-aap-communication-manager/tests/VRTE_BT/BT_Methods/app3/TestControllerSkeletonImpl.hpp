// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

#ifndef BT_METHODS_TEST_CONTROLLER_SKELETON_IMPL_HPP
#define BT_METHODS_TEST_CONTROLLER_SKELETON_IMPL_HPP

#include "Definitions.hpp"
#include "MethodSkeletonImpl.hpp"
#include "com/bosch/vrte/com/it/method/imethodapp1_proxy.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass          = com::testing::skeleton::TestControllerSkeleton;
    using MethodApp3Skeleton = IMethodApp3SkeletonImpl;
    using MethodApp1Proxy    = com::bosch::vrte::com::it::method::proxy::IMethodApp1Proxy;
    using InstanceIdentifier = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID)
        : BaseClass(instanceID),
          maxSlotsSkeleton(IMethodMaxSlotsInstance, ara::com::MethodCallProcessingMode::kPoll),
          pollModeSkeleton(pollModeInstance, ara::com::MethodCallProcessingMode::kPoll),
          eventModeSkeleton(eventModeInstance, ara::com::MethodCallProcessingMode::kEvent),
          eventSingleThreadModeSkeleton(eventSingleThreadModeInstance,
                                        ara::com::MethodCallProcessingMode::kEventSingleThread),
          defaultModeSkeleton(defaultModeInstance)
    {
        methodApp1Proxy = GetProxy<MethodApp1Proxy>(IMethodApp1Instance);
        maxSlotsSkeleton.OfferService();
    }

    ara::core::Future<com::testing::OutputcallCommand> callCommand(TestControllerMsgContainer myMsg) override
    {
        ara::core::Promise<com::testing::OutputcallCommand> promise;
        com::testing::OutputcallCommand returnValue;
        TestControllerMsg responseMsgContainer;
        MethodResult MtdResult;

        TestControllerMsg* requestMsg = reinterpret_cast<TestControllerMsg*>(&myMsg);

        switch (requestMsg->index())
        {
        case TestControllerMsgs::kInOut:
        {
            MtdResult.result = MethodKind::kInOut;
            methodApp1Proxy->MethodApp1CalledFromAppX(MtdResult);
            responseMsgContainer.emplace(TestControllerMsgs::InOut{});
        }
        break;

        case TestControllerMsgs::kInOutU8:
        {
            MtdResult.result = MethodKind::kInOutU8;
            methodApp1Proxy->MethodApp1CalledFromAppX(MtdResult);
            responseMsgContainer.emplace(TestControllerMsgs::InOutU8{});
        }
        break;

        case TestControllerMsgs::kInOutStruct:
        {
            MtdResult.result = MethodKind::kInOutStruct;
            methodApp1Proxy->MethodApp1CalledFromAppX(MtdResult);
            responseMsgContainer.emplace(TestControllerMsgs::InOutStruct{});
        }
        break;

        case TestControllerMsgs::kIn:
        {
            MtdResult.result = MethodKind::kIn;
            methodApp1Proxy->MethodApp1CalledFromAppX(MtdResult);
            responseMsgContainer.emplace(TestControllerMsgs::In{});
        }
        break;

        case TestControllerMsgs::kInU8:
        {
            MtdResult.result = MethodKind::kInU8;
            methodApp1Proxy->MethodApp1CalledFromAppX(MtdResult);
            responseMsgContainer.emplace(TestControllerMsgs::InU8{});
        }
        break;

        case TestControllerMsgs::kVoidRetMethod:
        {
            MtdResult.result = MethodKind::kVoidRetMethod;
            methodApp1Proxy->MethodApp1CalledFromAppX(MtdResult);
            responseMsgContainer.emplace(TestControllerMsgs::VoidRetMethod{});
        }
        break;

        case TestControllerMsgs::kInOutStructTlv:
        {
            MtdResult.result = MethodKind::kInOutStructTlv;
            methodApp1Proxy->MethodApp1CalledFromAppX(MtdResult);
            responseMsgContainer.emplace(TestControllerMsgs::InOutStructTlv{});
        }
        break;

        case TestControllerMsgs::kProcessMethodMaxSlots:
        {
            // Queue may be still empty, have to wait
            methodMaxSlotsCalled = false;
            while (!methodMaxSlotsCalled)
            {
                maxSlotsSkeleton.ProcessNextMethodCall();
            }
        }
        break;

        case TestControllerMsgs::kResponseDelay:
        {
            bool isDelay = requestMsg->get<TestControllerMsgs::ResponseDelay>().isDelay;
            if (!isDelay && isResponseDelay)
            {
                responseDelaySem.post();
            }
            isResponseDelay = isDelay;

            MtdResult.result = MethodKind::kResponseDelay;
            methodApp1Proxy->MethodApp1CalledFromAppX(MtdResult);
            responseMsgContainer.emplace(TestControllerMsgs::ResponseDelay{});
        }
        break;

        case TestControllerMsgs::kOfferService:
        {
            uint8_t mode = requestMsg->get<TestControllerMsgs::OfferService>().mode;

            switch (mode)
            {
            case kPoll:
                pollModeSkeleton.OfferService();
                break;
            case kEvent:
                eventModeSkeleton.OfferService();
                break;
            case kEventSingleThread:
                eventSingleThreadModeSkeleton.OfferService();
                break;
            case kDefault:
                defaultModeSkeleton.OfferService();
                break;
            }

            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kStopOfferService:
        {
            uint8_t mode = requestMsg->get<TestControllerMsgs::StopOfferService>().mode;

            switch (mode)
            {
            case kPoll:
                pollModeSkeleton.StopOfferService();
                break;
            case kEvent:
                eventModeSkeleton.StopOfferService();
                break;
            case kEventSingleThread:
                eventSingleThreadModeSkeleton.StopOfferService();
                break;
            case kDefault:
                defaultModeSkeleton.StopOfferService();
                break;
            }

            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kProcessNextMethodCall:
        {
            auto firstFuture = pollModeSkeleton.ProcessNextMethodCall();
            bool firstRet    = firstFuture.get();

            auto secondFuture = pollModeSkeleton.ProcessNextMethodCall();
            bool secondRet    = secondFuture.get();

            if ((firstRet == true) && (secondRet == false))
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
            }
            else
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
            }
        }
        break;
        }

        ara::core::Array<uint8_t, 64>* responseMsg = reinterpret_cast<ara::core::Array<uint8_t, 64>*>(
            &responseMsgContainer);
        returnValue.response = *responseMsg;
        promise.set_value(returnValue);
        return promise.get_future();
    }

    std::unique_ptr<MethodApp1Proxy> methodApp1Proxy = nullptr;
    IMethodMaxSlotsSkeletonImpl maxSlotsSkeleton;
    IMethodProcessingModeSkeletonImpl pollModeSkeleton;
    IMethodProcessingModeSkeletonImpl eventModeSkeleton;
    IMethodProcessingModeSkeletonImpl eventSingleThreadModeSkeleton;
    IMethodProcessingModeSkeletonImpl defaultModeSkeleton;
};

#endif // BT_METHODS_TEST_CONTROLLER_SKELETON_IMPL_HPP
