/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef TEST_CONTROLLER_SKELETON_IMPL_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_HPP

// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/ipc/testfields_proxy.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

using namespace com::testing::bt::ipc::proxy;
using namespace com::testing::bt::ipc;

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass            = com::testing::skeleton::TestControllerSkeleton;
    using InstanceIdentifier   = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID) : BaseClass(instanceID)
    {
        fieldTestProxy = GetProxy<TestFieldsProxy>(app3FieldInstance);
        eventSubscribe(fieldTestProxy->fieldTest);
        eventSubscribe(fieldTestProxy->fieldNoGet);
        eventSubscribe(fieldTestProxy->fieldNoSet);
    }

    template<typename Event>
    void eventSubscribe(Event& e)
    {
        e.SetReceiveHandler([&]() {
            e.GetNewSamples(
                [&](ara::com::SamplePtr<TestFieldData const> sample) { samples.push_back(std::move(sample)); });
            sem.post();
        });
        e.Subscribe(10);
    }

    ara::core::Future<com::testing::OutputcallCommand> callCommand(TestControllerMsgContainer myMsg) override
    {
        ara::core::Promise<com::testing::OutputcallCommand> promise;
        com::testing::OutputcallCommand returnValue;
        TestControllerMsg responseMsgContainer;

        TestControllerMsg* requestMsg = reinterpret_cast<TestControllerMsg*>(&myMsg);

        switch (requestMsg->index())
        {
        case TestControllerMsgs::kClearFieldEventCache:
            samples.clear();
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
            break;
        case TestControllerMsgs::kVerifyFieldUpdate:
        {
            bool inverted = requestMsg->get<TestControllerMsgs::VerifyFieldUpdate>().inverted;

            while (samples.empty())
            {
                sem.wait();
            }

            auto& data = samples.front();
            bool ok    = CheckPayload(data->values, inverted);
            samples.clear();
            responseMsgContainer.emplace(ok ? TestControllerMsgs::MsgReply{0} : TestControllerMsgs::MsgReply{1});
        }
        break;
        default:
            LOG_WARN("Unknown Command!");
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
            break;
        }

        ara::core::Array<uint8_t, 64>* responseMsg = reinterpret_cast<ara::core::Array<uint8_t, 64>*>(
            &responseMsgContainer);
        returnValue.response = *responseMsg;
        promise.set_value(returnValue);
        return promise.get_future();
    }

    std::unique_ptr<TestFieldsProxy> fieldTestProxy;
    pipc::utils::Semaphore sem{0, false};
    ara::com::SampleContainer<ara::com::SamplePtr<TestFieldData const>> samples;
};

#endif
