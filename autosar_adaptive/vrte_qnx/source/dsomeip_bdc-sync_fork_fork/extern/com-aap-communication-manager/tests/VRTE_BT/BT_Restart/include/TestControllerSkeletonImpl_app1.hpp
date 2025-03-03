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

#ifndef TEST_CONTROLLER_SKELETON_IMPL_APP1_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_APP1_HPP

#include "ProcUtil.hpp"

// #define STDOUT_MAX_LOG_LEVEL 6
#include "Definitions.hpp"
#include "TestControllerImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

#include <signal.h>

class TestControllerSkeletonImpl_app1 : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass          = com::testing::skeleton::TestControllerSkeleton;
    using InstanceIdentifier = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl_app1(const InstanceIdentifier& instanceID,
                                    const InstanceIdentifier& testControllerInstance,
                                    const std::string& otherAppExe,
                                    const char* otherAppName)
        : BaseClass(instanceID),
          testControllerInstanceId(testControllerInstance),
          otherAppExe(otherAppExe),
          otherAppName(otherAppName)
    {
        testControllerProxy = GetProxy<TestControllerProxyImpl>(testControllerInstanceId, timeout);
        if (testControllerProxy == nullptr)
        {
            std::cout << "Could not find other app test controller proxy!" << std::endl;
            std::abort();
        }
    }

    ara::core::Future<com::testing::OutputcallCommand> callCommand(TestControllerMsgContainer myMsg) override
    {
        ara::core::Promise<com::testing::OutputcallCommand> promise;
        com::testing::OutputcallCommand returnValue;
        TestControllerMsg responseMsgContainer;

        TestControllerMsg* requestMsg = reinterpret_cast<TestControllerMsg*>(&myMsg);

        switch (requestMsg->index())
        {
        case TestControllerMsgs::kStopOfferService:
        {
            INFO_PRINTF("Redirect stop offer");
            testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{}, timeout);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kStartApp:
        {
            INFO_PRINTF("Start other app");
            std::this_thread::sleep_for(300ms);
            setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/rb-com/etc/flat-cfg/bt_restart_app2/", 1);
            SpawnProcess(otherAppExe.c_str(), otherAppName);
            testControllerProxy = GetProxy<TestControllerProxyImpl>(testControllerInstanceId, timeout);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{testControllerProxy == nullptr});
        }
        break;

        case TestControllerMsgs::kShutdown:
        {
            INFO_PRINTF("Redirect shutdown(Normal)");
            testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::Shutdown{}, timeout);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kAbort:
        {
            INFO_PRINTF("Redirect shutdown(Abort)");
            testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::Abort{}, timeout);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kSendUint8Event:
        {
            INFO_PRINTF("Redirect send event");
            uint8_t repetitions = requestMsg->get<TestControllerMsgs::SendUint8Event>().numberOfRepetitions;
            uint8_t value       = requestMsg->get<TestControllerMsgs::SendUint8Event>().value;
            testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendUint8Event{repetitions, value},
                                                               timeout);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kProxyInit:
        {
            INFO_PRINTF("Redirect start find service");
            auto result = testControllerProxy->callActionWithResult<TestControllerMsg>(TestControllerMsgs::ProxyInit{},
                                                                                       timeout * 2);
            auto resultValue = result.Value();
            responseMsgContainer.emplace(
                TestControllerMsgs::MsgReply{resultValue.get<TestControllerMsgs::MsgReply>().errorCode});
        }
        break;

        case TestControllerMsgs::kMethodCall:
        {
            INFO_PRINTF("Redirect call method");
            auto result = testControllerProxy->callActionWithResult<TestControllerMsg>(TestControllerMsgs::MethodCall{},
                                                                                       timeout * 2);
            auto resultValue = result.Value();
            responseMsgContainer.emplace(
                TestControllerMsgs::MsgReply{resultValue.get<TestControllerMsgs::MsgReply>().errorCode});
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

    // The general timeout used throughout the whole test for sem_wait or future_wait
    const std::chrono::seconds timeout{10};
    // Controller to redirect messages from app1
    std::unique_ptr<TestControllerProxyImpl> testControllerProxy;
    const ara::com::InstanceIdentifier& testControllerInstanceId;
    // Other application info where controller messages are redirected
    const std::string& otherAppExe;
    const char* otherAppName;
};

#endif
