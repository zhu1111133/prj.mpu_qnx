/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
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

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID) : BaseClass(instanceID)
    {
        methodApp1Proxy = GetProxy<MethodApp1Proxy>(IMethodApp1Instance);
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
        }

        ara::core::Array<uint8_t, 64>* responseMsg = reinterpret_cast<ara::core::Array<uint8_t, 64>*>(
            &responseMsgContainer);
        returnValue.response = *responseMsg;
        promise.set_value(returnValue);
        return promise.get_future();
    }

    std::unique_ptr<MethodApp1Proxy> methodApp1Proxy = nullptr;
};

#endif // BT_METHODS_TEST_CONTROLLER_SKELETON_IMPL_HPP
