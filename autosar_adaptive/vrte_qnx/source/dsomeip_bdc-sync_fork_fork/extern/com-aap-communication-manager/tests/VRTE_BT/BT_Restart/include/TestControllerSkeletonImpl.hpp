//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, ETAS GmbH and DENSO Corporation. All rights reserved.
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
#include "RestartSkeletonImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/test_restart/bt_restart_serviceinterface_proxy.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

#include <signal.h>

using namespace com::testing::bt::test_restart::proxy;

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass          = com::testing::skeleton::TestControllerSkeleton;
    using InstanceIdentifier = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID,
                               const InstanceIdentifier& restartInstance,
                               const InstanceIdentifier& app1SkeletonInstance)
        : BaseClass(instanceID), restartSkeleton(restartInstance), app1Instance(app1SkeletonInstance)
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
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kStopOfferService:
        {
            INFO_PRINTF("RestartSkeleton stop offer");
            restartSkeleton.StopOfferService();
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kShutdown:
        {
            INFO_PRINTF("RestartSkeleton shutdown(Normal)");
            raise(SIGTERM);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kAbort:
        {
            INFO_PRINTF("RestartSkeleton shutdown(Abort)");
            _Exit(0);
        }
        break;

        case TestControllerMsgs::kSendUint8Event:
        {
            INFO_PRINTF("RestartSkeleton send event");
            uint8_t value       = requestMsg->get<TestControllerMsgs::SendUint8Event>().value;
            uint8_t repetitions = requestMsg->get<TestControllerMsgs::SendUint8Event>().numberOfRepetitions;
            sendEvent(restartSkeleton.eventUint8, value, repetitions);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kProxyInit:
        {
            INFO_PRINTF("RestartProxy start find service");

            uint8_t replyReturn = 0U;
            restartProxy        = GetProxy<BT_Restart_ServiceInterfaceProxy>(app1Instance, 10s);
            if (!restartProxy)
            {
                replyReturn = 1U;
            }
            else
            {
                restartProxy->eventUint8.Subscribe(10UL);
                if (!WaitForEventSubscription(restartProxy->eventUint8, 10s))
                {
                    replyReturn = 1U;
                }
                else
                {
                    restartProxy->eventUint8.SetReceiveHandler([&]() {
                        restartProxy->eventUint8.GetNewSamples(
                            [](auto) { INFO_PRINTF("RestartProxy got event value"); });
                    });
                }
            }

            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{replyReturn});
        }
        break;

        case TestControllerMsgs::kMethodCall:
        {
            INFO_PRINTF("RestartProxy call method");

            auto m_future       = restartProxy->Increment(123U);
            uint8_t replyReturn = 0U;
            if (m_future.wait_for(10s) != ara::core::future_status::kReady || m_future.get().outData != 124U)
            {
                LOG_ERR("Method future error");
                replyReturn = 1U;
            }

            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{replyReturn});
        }
        break;

        default:
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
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
    std::unique_ptr<BT_Restart_ServiceInterfaceProxy> restartProxy;
    const InstanceIdentifier& app1Instance;
};

#endif
