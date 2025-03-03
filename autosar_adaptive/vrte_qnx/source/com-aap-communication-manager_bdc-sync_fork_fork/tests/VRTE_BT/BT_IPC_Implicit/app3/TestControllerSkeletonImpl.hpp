//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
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
#include "SkeletonImpls.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/ipc/testemptyinterface_proxy.h"
#include "com/testing/bt/ipc/testemptystructnotification_proxy.h"
#include "com/testing/bt/ipc/testemptystructnotification_skeleton.h"
#include "com/testing/bt/ipc/teststringnotification_proxy.h"
#include "com/testing/bt/ipc/teststringnotification_skeleton.h"
#include "com/testing/bt/ipc/testuint8notification_proxy.h"
#include "com/testing/bt/ipc/testuint8notification_skeleton.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

using namespace com::testing::bt::ipc::skeleton;
using namespace com::testing::bt::ipc::proxy;
using namespace com::testing::bt::ipc;

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass          = com::testing::skeleton::TestControllerSkeleton;
    using InstanceIdentifier = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID)
        : BaseClass(instanceID),
          uint8NotificationSkeleton(app3Uint8NotificationInstance),
          stringNotificationSkeleton(app3StringNotificationInstance),
          emptyStructNotificationSkeleton(app3EmptyStructNotificationInstance),
          fieldSkeleton(app3FieldInstance),
          fieldOverflowSkeleton(app3FieldOverflowInstance),
          methodSkeleton(app3MethodInstance),
          fieldStructSkeleton(app3EmptyStructFieldInstance)
    {
        uint8NotificationSkeleton.OfferService();
        stringNotificationSkeleton.OfferService();
        fieldSkeleton.OfferService();
        fieldOverflowSkeleton.OfferService();
        methodSkeleton.OfferService();
        emptyStructNotificationSkeleton.OfferService();
        fieldStructSkeleton.OfferService();
    }

    ara::core::Future<com::testing::OutputcallCommand> callCommand(TestControllerMsgContainer myMsg) override
    {
        ara::core::Promise<com::testing::OutputcallCommand> promise;
        com::testing::OutputcallCommand returnValue;
        TestControllerMsg responseMsgContainer;

        TestControllerMsg* requestMsg = reinterpret_cast<TestControllerMsg*>(&myMsg);

        switch (requestMsg->index())
        {
        case TestControllerMsgs::kPerformFindService:
        {
            uint8_t returnCode = performFindService(
                requestMsg->get<TestControllerMsgs::PerformFindService>().serviceType);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{returnCode});
        }
        break;
        case TestControllerMsgs::kResetFieldData:
        {
            FillContainer(fieldSkeleton.fieldData.values);
        }
        break;
        case TestControllerMsgs::kVerifyOnlyInMethod:
        {
            bool ok = methodSkeleton.onlyInOk;
            responseMsgContainer.emplace(ok ? TestControllerMsgs::MsgReply{0} : TestControllerMsgs::MsgReply{1});
        }
        break;
        case TestControllerMsgs::kTriggerFieldUpdate:
        {
            triggerFieldUpdate(requestMsg->get<TestControllerMsgs::TriggerFieldUpdate>().fieldCase);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;
        case TestControllerMsgs::kResponseDelay:
        {
            bool isDelay = requestMsg->get<TestControllerMsgs::ResponseDelay>().isDelay;
            if (!isDelay && methodSkeleton.isResponseDelay)
            {
                methodSkeleton.responseDelaySem.post();
            }
            methodSkeleton.isResponseDelay = isDelay;
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;
        case TestControllerMsgs::kFieldResponseDelay:
        {
            bool isDelay = requestMsg->get<TestControllerMsgs::FieldResponseDelay>().isDelay;
            if (!isDelay && fieldSkeleton.isResponseDelay)
            {
                fieldSkeleton.responseDelaySem.post();
            }
            fieldSkeleton.isResponseDelay = isDelay;
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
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

    uint8_t performFindService(FindServiceType service)
    {
        switch (service)
        {
        case FindServiceType::kFindServiceUint8:
        {
            uint8NotificationProxy = GetProxy<TestUint8NotificationProxy>(app1Uint8NotificationInstance);
            uint8NotificationProxy->testUint8.SetReceiveHandler([&]() {
                uint8NotificationProxy->testUint8.GetNewSamples([&](ara::com::SamplePtr<DataMessage const> sample) {
                    auto data = uint8NotificationSkeleton.testUint8.Allocate();
                    for (uint32_t i = 0, end = sizeof(sample->data); i < end; i++)
                    {
                        data.Value()->data[i] = static_cast<uint8_t>(~sample->data[i]);
                    }
                    uint8NotificationSkeleton.testUint8.Send(std::move(data).Value());
                });
            });
            uint8NotificationProxy->testUint8.Subscribe(1);
        }
        break;
        case FindServiceType::kFindServiceString:
        {
            stringNotificationProxy = GetProxy<TestStringNotificationProxy>(app1StringNotificationInstance);
            stringNotificationProxy->testString.SetReceiveHandler([&]() {
                stringNotificationProxy->testString.GetNewSamples(
                    [&](ara::com::SamplePtr<DataMessageText const> sample) {
                        auto data          = stringNotificationSkeleton.testString.Allocate();
                        data.Value()->data = sample->data;
                        stringNotificationSkeleton.testString.Send(std::move(data).Value());
                    });
            });
            stringNotificationProxy->testString.Subscribe(1);
        }
        break;
        case FindServiceType::kFindServiceEmpty:
        {
            emptyProxy = GetProxy<TestEmptyInterfaceProxy>(app1EmptyInstance);
            if (!emptyProxy)
            {
                return 1;
            }
        }
        break;
        case FindServiceType::kFindServiceEmptyStruct:
        {
            emptyStructNotificationProxy = GetProxy<TestEmptyStructNotificationProxy>(
                app1EmptyStructNotificationInstance);
            emptyStructNotificationProxy->testEmptyStruct.SetReceiveHandler([&]() {
                emptyStructNotificationProxy->testEmptyStruct.GetNewSamples(
                    [&](ara::com::SamplePtr<EmptyStruct const> sample) {
                        auto data     = emptyStructNotificationSkeleton.testEmptyStruct.Allocate();
                        *data.Value() = *sample;
                        emptyStructNotificationSkeleton.testEmptyStruct.Send(std::move(data).Value());
                    });
            });
            emptyStructNotificationProxy->testEmptyStruct.Subscribe(1);
        }
        break;
        }

        return 0;
    }

    void triggerFieldUpdate(FieldTriggerCase triggerCase)
    {
        TestFieldData fieldData;
        FillContainer(fieldData.values);

        switch (triggerCase)
        {
        case FieldTriggerCase::kField:
            fieldSkeleton.fieldTest.Update(fieldData);
            break;
        case FieldTriggerCase::kFieldNoGet:
            fieldSkeleton.fieldNoGet.Update(fieldData);
            break;
        case FieldTriggerCase::kFieldNoSet:
            fieldSkeleton.fieldNoSet.Update(fieldData);
            break;
        case FieldTriggerCase::kFieldGet:
            fieldSkeleton.fieldGet.Update(fieldData);
            break;
        case FieldTriggerCase::kFieldOverflow:
            for (uint8_t i = 0; i < 30; i++)
            {
                fieldOverflowSkeleton.fieldTest.Update(fieldData);
            }
            break;
        }
    }

    TestUint8NotificationSkeleton uint8NotificationSkeleton;
    TestStringNotificationSkeleton stringNotificationSkeleton;
    TestEmptyStructNotificationSkeleton emptyStructNotificationSkeleton;
    TestFieldsSkeletonImpl fieldSkeleton;
    TestFieldsSkeletonImpl fieldOverflowSkeleton;
    TestMethodsSkeletonImpl methodSkeleton;
    TestEmptyStructFieldSkeletonImpl fieldStructSkeleton;

    std::unique_ptr<TestUint8NotificationProxy> uint8NotificationProxy{nullptr};
    std::unique_ptr<TestStringNotificationProxy> stringNotificationProxy{nullptr};
    std::unique_ptr<TestEmptyInterfaceProxy> emptyProxy{nullptr};
    std::unique_ptr<TestEmptyStructNotificationProxy> emptyStructNotificationProxy{nullptr};
};

#endif
