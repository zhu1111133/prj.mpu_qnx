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

#ifndef TEST_CONTROLLER_SKELETON_IMPL_EXPLICIT_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_EXPLICIT_HPP

#include "Definitions.hpp"
#include "SkeletonImpls.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

using namespace com::testing::bt::arapipcdaemonlimits::skeleton;
using namespace com::testing::bt::arapipcdaemonlimits;

class TestControllerSkeletonImpl_explicit : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass          = com::testing::skeleton::TestControllerSkeleton;
    using InstanceIdentifier = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl_explicit(const InstanceIdentifier& instanceID)
        : BaseClass(instanceID), methodSkeleton_explicit_(ipcExplicitInstanceId)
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
            auto res = methodSkeleton_explicit_.OfferService();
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

    IMethodAppSkeletonImpl methodSkeleton_explicit_;
};

#endif
