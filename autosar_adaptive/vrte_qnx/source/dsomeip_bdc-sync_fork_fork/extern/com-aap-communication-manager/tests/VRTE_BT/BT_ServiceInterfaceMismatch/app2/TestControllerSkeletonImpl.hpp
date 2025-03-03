//================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------
// Copyright (c) 2022-24 Robert Bosch GmbH/ETAS GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH/ETAS GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//================================================================================

#ifndef TEST_CONTROLLER_SKELETON_IMPL_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_HPP

// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "ara/com/com_error_domain.h"
#include "com/testing/bt/ipc/interface_2_proxy.h"
#include "com/testing/bt/ipc/interface_5_proxy.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass          = com::testing::skeleton::TestControllerSkeleton;
    using InstanceIdentifier = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID) : BaseClass(instanceID)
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
        case TestControllerMsgs::kFindService:
        {
            interface2_proxy = GetProxy<com::testing::bt::ipc::proxy::Interface_2Proxy>(serviceIdentifierInterface1);
            // interface 5 but instance specifier 4 is not a typo, its there to show the mismatch and that interface 5
            // points to apps 2 interface 4 deployment.
            interface5_proxy = GetProxy<com::testing::bt::ipc::proxy::Interface_5Proxy>(serviceIdentifierInterface4);
            if (interface2_proxy || interface5_proxy)
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
            }
            else
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
            }
        }
        break;
        case TestControllerMsgs::kSubscribe:
        {
            auto res_subscribe = interface2_proxy->testEvent.Subscribe(5UL);
            if (res_subscribe.HasValue() && WaitForEventSubscription(interface2_proxy->testEvent))
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
            }
            else
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
            }
        }
        break;
        case TestControllerMsgs::kGetEventSamples:
        {
            // Note: This part is related to TEST_F(BT_ServiceInterfaceMismatch,
            // Uint8Array_To_Uint32_and_Uint64_t_Event_Mismatch) in app1
            // This check explicitly checks for an expectedValue and returns success if the expected wrongly
            // deserialized value is received.

            ara::core::Result<std::size_t> res;
            bool value_check_successful = false;
            ara::com::SamplePtr<uint32_t> samplePtr;
            do
            {
                res = interface2_proxy->testEvent.GetNewSamples([&](ara::com::SamplePtr<uint32_t> sample) {
                    samplePtr = std::move(sample);
                    // The expected value is 4 as this is the
                    // array length field value. Due to the datatype mismatch the deserializer takes the four bytes
                    // length field.
                    *samplePtr == 4 ? value_check_successful = true : value_check_successful = false;
                });
                // if this while takes too long App1 will exit after timeout_ reached.
            } while (interface2_proxy->testEvent.GetFreeSampleCount() >= 5UL);

            if (res.HasValue())
            {
                auto value = res.Value();
                std::cout << "Value: " << value << std::endl;
                if (value == 1 && value_check_successful)
                {
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
                }
                else
                {
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
                }
            }
            else
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
            }
        }
        break;
        case TestControllerMsgs::kCallMethod:
        {
            // Note: This part is related to TEST_F(BT_ServiceInterfaceMismatch, Method_Mismatch) in app1

            DataMessage_1 data{};
            data.data.fill(255U);
            future_interface2_proxy_method = interface2_proxy->testMethod(data);
        }
        break;
        case TestControllerMsgs::kCallFFMethod:
        {
            // Note: This part is related to TEST_F(BT_ServiceInterfaceMismatch, MethodFF_Mismatch) in app1

            interface2_proxy->testMethodFireAndForget(0x9876543210);
        }
        break;
        case TestControllerMsgs::kCheckMethodCallReturnValue:
        {
            // Note: This part is related to TEST_F(BT_ServiceInterfaceMismatch, Method_Mismatch) in app1
            // This check expects, that the method call leads to a ready future which carries an error.

            std::cout << "CheckMethodCallReturnValue future ready " << future_interface2_proxy_method.is_ready()
                      << std::endl;
            if (future_interface2_proxy_method.wait_for(10s) == ara::core::future_status::kTimeout)
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
                break;
            }

            auto future_res = future_interface2_proxy_method.GetResult();
            if (!future_res.HasValue())
            {
                if (future_res.Error() == ara::com::ComErrc::kCommunicationStackError)
                {
                    std::cout << "Method future carried an expected error" << std::endl;
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
                }
                else if (future_res.Error() == ara::com::ComErrc::kNetworkBindingFailure)
                {
                    std::cout << "Method future carried an expected error while deserialization" << std::endl;
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
                }
                else
                {
                    std::cout << "Method future carried an unexpected error" << std::endl;
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
                }
            }
            else
            {
                auto value = future_res.Value();
                std::cout << "Method Value interface2: " << value.outData.data[0] << std::endl;
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
            }
        }
        break;
        case TestControllerMsgs::kSubscribeField:
        {
            auto res_subscribe = interface2_proxy->testField.Subscribe(5UL);
            if (res_subscribe.HasValue() && WaitForEventSubscription(interface2_proxy->testField))
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
            }
            else
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
            }
        }
        break;
        case TestControllerMsgs::kGetFieldSamples:
        {
            // Note: This part is related to TEST_F(BT_ServiceInterfaceMismatch, Field_Mismatch) in app1
            // This check expects, that GetNewSamples returns a network binding failure.

            std::cout << "Get Field Samples case" << std::endl;
            ara::core::Result<std::size_t> res = ara::core::Result<std::size_t>::FromValue(0UL);
            do
            {
                std::cout << "Get Field Samples" << std::endl;
                res = interface2_proxy->testField.GetNewSamples([&](ara::com::SamplePtr<TestFieldData_2>) {
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
                });
                // if this while takes too long App1 will exit after timeout_ reached.
            } while (!res.CheckError(ara::com::ComErrc::kNetworkBindingFailure));

            std::cout << "res has " << ((res.HasValue() == true) ? std::to_string(res.Value()) : res.Error().Message())
                      << std::endl;

            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;
        case TestControllerMsgs::kCallFieldGetter:
        {
            // Note: This part is related to TEST_F(BT_ServiceInterfaceMismatch, Field_Mismatch) in app1
            // This check expects, that Get() returns a communication stack failure.

            auto returnedResult = interface2_proxy->testField.Get();
            if (returnedResult.wait_for(15s) == ara::core::future_status::kReady)
            {
                auto res = returnedResult.GetResult();
                if (!res.HasValue())
                {
                    if (res.Error() == ara::com::ComErrc::kCommunicationStackError)
                    {
                        std::cout << "Method future carried an expected error" << std::endl;
                        responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
                    }
                    else if (res.Error() == ara::com::ComErrc::kNetworkBindingFailure)
                    {
                        std::cout << "Method future carried an expected error while deserialization" << std::endl;
                        responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
                    }
                    else
                    {
                        std::cout << "Method future carried an unexpected error" << std::endl;
                        responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
                    }
                }
                else
                {
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
                }
            }
            else
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
            }
        }
        break;
        case TestControllerMsgs::kCallFieldSetter:
        {
            // Note: This part is related to TEST_F(BT_ServiceInterfaceMismatch, Field_Mismatch) in app1
            // This check expects, that Set() returns a communication stack failure.

            TestFieldData_2 data{};
            auto returnedResult = interface2_proxy->testField.Set(data);
            if (returnedResult.wait_for(15s) == ara::core::future_status::kReady)
            {
                auto res = returnedResult.GetResult();
                if (!res.HasValue())
                {
                    if (res.Error() == ara::com::ComErrc::kCommunicationStackError)
                    {
                        std::cout << "Method future carried an expected error" << std::endl;
                        responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
                    }
                    else if (res.Error() == ara::com::ComErrc::kNetworkBindingFailure)
                    {
                        std::cout << "Method future carried an expected error while deserialization" << std::endl;
                        responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
                    }
                    else
                    {
                        std::cout << "Method future carried an unexpected error" << std::endl;
                        responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
                    }
                }
                else
                {
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
                }
            }
            else
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
            }
        }
        break;
        case TestControllerMsgs::kCallWrongMethodComponent:
        {
            // Note: This part is related to TEST_F(BT_ServiceInterfaceMismatch, service_interface_component_mismatch) in app1

            future_interface5_proxy_method = interface5_proxy->testMethod_5(0x9876543210);
            if (future_interface5_proxy_method.wait_for(5s) != ara::core::future_status::kReady)
            {
                std::cout << "Method future not ready as expected" << std::endl;
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
            }
            else
            {
                auto res = future_interface5_proxy_method.GetResult();
                if (!res.HasValue())
                {
                    std::cout << "Not expected Error received: " << res.Error().Message() << std::endl;
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
                }
                else
                {
                    std::cout << "Method Value interface5: " << res.Value().outData << std::endl;
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
                }
            }
        }
        break;
        case TestControllerMsgs::kTearDownSD:
        {
            interface2_proxy.reset();
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;
        case TestControllerMsgs::kMsgReply:
        {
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

    std::unique_ptr<com::testing::bt::ipc::proxy::Interface_2Proxy> interface2_proxy{nullptr};
    std::unique_ptr<com::testing::bt::ipc::proxy::Interface_5Proxy> interface5_proxy{nullptr};

    ara::core::Future<com::testing::bt::ipc::OutputtestMethod> future_interface2_proxy_method;
    ara::core::Future<com::testing::bt::ipc::OutputtestMethod_5> future_interface5_proxy_method;
};

#endif
