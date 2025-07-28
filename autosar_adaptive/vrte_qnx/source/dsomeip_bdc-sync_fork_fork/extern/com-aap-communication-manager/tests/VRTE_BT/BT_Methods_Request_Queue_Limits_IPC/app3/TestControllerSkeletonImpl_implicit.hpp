//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef TEST_CONTROLLER_SKELETON_IMPL_IMPLICIT_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_IMPLICIT_HPP

#include "Definitions.hpp"
#include "SkeletonImpls.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

using namespace com::testing::bt::methodsrequestqueuelimitsipc::skeleton;
using namespace com::testing::bt::methodsrequestqueuelimitsipc;

class TestControllerSkeletonImpl_implicit : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass          = com::testing::skeleton::TestControllerSkeleton;
    using InstanceIdentifier = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl_implicit(const InstanceIdentifier& instanceID)
        : BaseClass(instanceID),
          methodSkeleton_implicit_(ipcImplicitInstanceId, ara::com::MethodCallProcessingMode::kPoll)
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
            auto res = methodSkeleton_implicit_.OfferService();
            if (res.HasValue())
            {
                responseMsgContainer.emplace(TestControllerMsgs::Ok{});
            }
            else
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReplyGeneralErrorCode{1});
            }
        }
        break;

        case TestControllerMsgs::kProcessNextMethodCall:
        {
            uint8_t expectedNrOfCalls = requestMsg->get<TestControllerMsgs::ProcessNextMethodCall>().expectedNrOfCalls;
            uint8_t initialNrOfCalls  = realMethodCalls;

            bool queueNotEmpty = true;
            do
            {
                // ProcessNextMethodCall returns false if there are no requests at the time of call or if there is one
                // but then the queue gets empty. We should wait for all the requests to come by checking realMethodCalls cnt
                queueNotEmpty = methodSkeleton_implicit_.ProcessNextMethodCall().GetResult().Value();
                // It's not guaranteed that there are request before calling ProcessNextMethodCall
                if (queueNotEmpty)
                {
                    ProcessNextMethodCallCount++;
                }
            } while (queueNotEmpty == true || realMethodCalls < initialNrOfCalls + expectedNrOfCalls);

            if (realMethodCalls == initialNrOfCalls + expectedNrOfCalls)
            {
                responseMsgContainer.emplace(TestControllerMsgs::Ok{});
            }
            else
            {
                printf("Wrong expected values %d vs %d\n", realMethodCalls, initialNrOfCalls + expectedNrOfCalls);
                responseMsgContainer.emplace(TestControllerMsgs::MsgReplyGeneralErrorCode{1});
            }
        }
        break;

        case TestControllerMsgs::kProcessNextMethodCallCount:
        {
            uint8_t checkCounter = requestMsg->get<TestControllerMsgs::ProcessNextMethodCallCount>().checkCounter;
            std::cout << "ProcessNextMethodCallCount: " << +ProcessNextMethodCallCount << std::endl;
            std::cout << "checkCounter: " << +checkCounter << std::endl;
            std::cout << "methodSkeleton_implicit_.onlyInFF_Counter: " << +methodSkeleton_implicit_.onlyInFF_Counter
                      << std::endl;
            if (ProcessNextMethodCallCount == (checkCounter - 1) // The -1 is because the last call empties the queue
                && methodSkeleton_implicit_.onlyInFF_Counter
                       == (checkCounter - 1)) // The -1 is because the start of the count is 0 indexed
            {
                responseMsgContainer.emplace(TestControllerMsgs::Ok{});
            }
            else
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReplyGeneralErrorCode{1});
            }
        }
        break;

        case TestControllerMsgs::kResetCounter:
        {
            ProcessNextMethodCallCount = 0;
            realMethodCalls            = 0;
            responseMsgContainer.emplace(TestControllerMsgs::Ok{});
        }
        break;

        default:
            LOG_WARN("Unknown Command!");
            responseMsgContainer.emplace(TestControllerMsgs::MsgReplyGeneralErrorCode{1});
            break;
        }

        ara::core::Array<uint8_t, 64>* responseMsg = reinterpret_cast<ara::core::Array<uint8_t, 64>*>(
            &responseMsgContainer);
        returnValue.response = *responseMsg;
        promise.set_value(returnValue);
        return promise.get_future();
    }

    IMethodAppSkeletonImpl methodSkeleton_implicit_;
    uint8_t ProcessNextMethodCallCount = 0;
};

#endif
