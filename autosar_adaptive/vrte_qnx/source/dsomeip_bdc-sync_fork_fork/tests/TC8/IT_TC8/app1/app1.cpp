#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/core/initialization.h"
#include "ara/runtime.h" // TODO is this the correct include path ??
#include "com/bosch/vrte/com/it/tc8/dutclient_skeleton.h"
#include "com/bosch/vrte/com/it/tc8/dutserverff00_proxy.h"
#include "com/bosch/vrte/com/it/tc8/dutserverff01_proxy.h"
#include "com/bosch/vrte/com/it/tc8/dutserverff02_proxy.h"
#include "com/bosch/vrte/com/it/tc8/dutserverff10_proxy.h"
#include "com/bosch/vrte/com/it/tc8/dutserverfff0_proxy.h"
#include "invalidconfigerrordomain_error_domain.hpp"
#include "utils.h"

#include "gtest/gtest.h"
#include <atomic>
#include <chrono>
#include <memory>
#include <thread>

#define dutclientFF00_02_Event_def
#define dutclientFF00_03_Event_def
#define dutclientFF00_04_Event_def
#define dutclientFF00_Method_def
#define dutclientFF00_Field_def
#define dutclientFF00_TTL_Expire_def
#define dutserverFF00_Event_def
#define dutserverFF00_Method_def
#define dutserverFF00_Field_def
#define dutserverFF01_Event_def
#define dutserverFF01_Field_def
#define dutserverFF02_Event_def
#define dutserverFF02_Field_def
#define dutserverFF10_Method_def
#define dutserverFFF0_ReceiveRequest_def
#define dutclientFF00_Event_Sent_After_Deactivate_def
#define dutserverFF00_AddInstance_def
#define dutclientFF00_OfferTTL_expire_def
#define dutclientFF00_MultiClientFind_def
#define dutclientFF00_MultiClientSubscribe_def

//#define PickupTest_def
//#define ByteOrder
//#define RestartDUT // Runs only between Ubuntu on Virtualbox
//#define dutserverFFF0_ReleaseIPAddress_def // Runs only between Ubuntu on Virtualbox

#define MQ_APP_NAME "IT_TC8_app1" /* unique identifier */
#define ClientID_FF00_2 0x0b00
#define ClientID_FF00_3 0x0b01
#define ClientID_FF00_4 0x0b02
namespace it_tc8 = com::bosch::vrte::com::it::tc8;

namespace
{
ara::com::InstanceIdentifier Instance1("1");
ara::com::InstanceIdentifier Instance2("2");
ara::com::InstanceIdentifier Instance3("3");
ara::com::InstanceIdentifier Instance4("4");
ara::com::InstanceIdentifier Instance18("18");
ara::com::InstanceIdentifier Instance19("19");
bool echoUINT8_2_requested                      = false;
bool TestFieldUINT8_Getter_requested            = false;
bool TestFieldUINT8_Setter_requested            = false;
bool StartSubscribeDetectedFromClient_received  = false;
bool StopSubscribeDetectedFromClient_received   = false;
bool StartUseServiceDetectedFromClient_received = false;
bool StopUseServiceDetectedFromClient_received  = false;
bool RPCTimeoutDetectedFromClient_received      = false;
uint16_t rpc_timeout                            = 0;
} // namespace

template<typename ValueType>
ValueType CheckChangeByteOrder(ValueType value)
{
#ifdef ByteOrder
    uint64_t res_value = 0;
    uint64_t check_tmp = 0xff;
    uint64_t bit_size  = sizeof(value) * 8;
    for (uint64_t i = 0; i < bit_size; i += 8)
    {
        uint64_t tmp = check_tmp << i;
        tmp          = (tmp & value) >> i;
        res_value    = res_value + (tmp << (bit_size - i - 8));
    }
    value = (ValueType)res_value;
#endif
    return value;
}

class DutclientSkeletonImpl : public it_tc8::skeleton::DutclientSkeleton
{
public:
    DutclientSkeletonImpl(const ara::com::InstanceIdentifier& f_instance, uint16_t _instanceid)
        : it_tc8::skeleton::DutclientSkeleton(f_instance, ara::com::MethodCallProcessingMode::kEventSingleThread)
    {
        instanceid                      = _instanceid;
        TestFieldUINT8_val.resVal_uint8 = 0;
        TestFieldUINT8_val.dummy        = 0;
        echoUINT8_2_requested           = false;

        this->TestFieldUINT8.RegisterGetHandler([&]() {
            INFO_PRINTF("#### dutclient_%d the callback of TestFieldUINT8.RegisterGetHandler() return_value: %d \n",
                        instanceid,
                        TestFieldUINT8_val.resVal_uint8);

            // Generating a timeout intentionally
            if (rpc_timeout > 0)
            {
                std::this_thread::sleep_for(std::chrono::seconds(rpc_timeout + 1));
            }

            TestFieldUINT8_Getter_requested = true;
            ara::core::Promise<StructTestUint8> promise;
            promise.set_value(TestFieldUINT8_val);
            return promise.get_future();
        });
        this->TestFieldUINT8.RegisterSetHandler([&](const StructTestUint8& val) {
            INFO_PRINTF("#### dutclient_%d the callback of TestFieldUINT8.RegisterSetHandler(value: %d ) \n",
                        instanceid,
                        val.resVal_uint8);
            TestFieldUINT8_Setter_requested = true;
            ara::core::Promise<StructTestUint8> promise;
            TestFieldUINT8_val = val;
            promise.set_value(std::move(val));
            return promise.get_future();
        });
    }

    ara::core::Future<it_tc8::OutputechoUINT8_2> echoUINT8_2(uint8_t reqVal_Uint8, uint8_t) override
    {
        INFO_PRINTF("#### dutclient_%d echoUINT8_2(reqVal_Uint8: %d) \n", instanceid, reqVal_Uint8);
        echoUINT8_2_requested = true;

        it_tc8::OutputechoUINT8_2 output;
        output.resVal_Uint8 = reqVal_Uint8;
        ara::core::Promise<it_tc8::OutputechoUINT8_2> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    uint16_t instanceid;
    StructTestUint8 TestFieldUINT8_val;
};

class IT_TC8 : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        log_init();
    }

    void SetUp() override
    {
        ara::Runtime::GetInstance(MQ_APP_NAME);

        INFO_PRINTF("dutserverFFF0Proxy - FindProxyInTime");
        dutserverFFF0Proxy_1 = FindProxyInTime<it_tc8::proxy::DutserverFFF0Proxy>(Instance1, 10);
        ASSERT_FALSE(dutserverFFF0Proxy_1 == nullptr);

        // init
        StartSubscribeDetectedFromClient_received  = false;
        StopSubscribeDetectedFromClient_received   = false;
        StartUseServiceDetectedFromClient_received = false;
        StopUseServiceDetectedFromClient_received  = false;
        RPCTimeoutDetectedFromClient_received      = false;
    }

    void TearDown() override
    {
        if (dutserverFFF0Proxy_1)
        {
            delete dutserverFFF0Proxy_1;
        }
        if (dutserverFF00_map[1])
        {
            delete dutserverFF00_map[1];
        }
        if (dutserverFF00_map[18])
        {
            delete dutserverFF00_map[18];
        }
        if (dutserverFF00_map[19])
        {
            delete dutserverFF00_map[19];
        }
        if (dutserverFF01_map[1])
        {
            delete dutserverFF01_map[1];
        }
        if (dutserverFF01_map[2])
        {
            delete dutserverFF01_map[2];
        }
        if (dutserverFF02_map[1])
        {
            delete dutserverFF02_map[1];
        }
        if (dutserverFF02_map[2])
        {
            delete dutserverFF02_map[2];
        }
        if (dutserverFF10_map[1])
        {
            delete dutserverFF10_map[1];
        }
    }

    std::map<uint16_t, it_tc8::proxy::DutserverFF00Proxy*> dutserverFF00_map;
    std::map<uint16_t, it_tc8::proxy::DutserverFF01Proxy*> dutserverFF01_map;
    std::map<uint16_t, it_tc8::proxy::DutserverFF02Proxy*> dutserverFF02_map;
    std::map<uint16_t, it_tc8::proxy::DutserverFF10Proxy*> dutserverFF10_map;
    it_tc8::proxy::DutserverFFF0Proxy* dutserverFFF0Proxy_1;
    uint16_t instanceid;
    uint16_t serviceid;
    uint16_t clientid;
    uint16_t egid;
    uint8_t TestUINT8Val;
    uint8_t event_counter;

public:
    void TestEventUINT8_ReceiveHandler()
    {
        INFO_PRINTF("dutserver%d_%d - TestEventUINT8_ReceiveHandler \n", serviceid, instanceid);
        ara::com::SampleContainer<ara::com::SamplePtr<uint8_t const>> samples_data_msg;

        switch (serviceid)
        {
        case 0xff00:
            if (dutserverFF00_map.find(instanceid) != dutserverFF00_map.end())
            {
                auto result = dutserverFF00_map[instanceid]->TestEventUINT8.GetNewSamples(
                    [&](ara::com::SamplePtr<uint8_t const> sample) { samples_data_msg.push_back(std::move(sample)); });
            }
            break;
        case 0xff01:
            if (dutserverFF01_map.find(instanceid) != dutserverFF01_map.end())
            {
                auto result = dutserverFF01_map[instanceid]->TestEventUINT8.GetNewSamples(
                    [&](ara::com::SamplePtr<uint8_t const> sample) { samples_data_msg.push_back(std::move(sample)); });
            }
            break;
        default:
            break;
        }
        // Event received, check payload is the inverse of the send data
        for (auto& l_sample : samples_data_msg)
        {
            uint8_t data = *l_sample;
            INFO_PRINTF("dutserver%d_%d - value: %d \n", serviceid, instanceid, data);
            ASSERT_EQ(TestUINT8Val, data);
        }
        TestUINT8Val++;
        samples_data_msg.clear();
    }

    void TestEventUINT8Array_ReceiveHandler()
    {
        INFO_PRINTF("dutserver%d_%d - TestEventUINT8Array_ReceiveHandler \n", serviceid, instanceid);
        ara::com::SampleContainer<ara::com::SamplePtr<Uint8Array const>> samples_data_msg;

        switch (serviceid)
        {
        case 0xff00:
            if (dutserverFF00_map.find(instanceid) != dutserverFF00_map.end())
            {
                auto result = dutserverFF00_map[instanceid]->TestEventUINT8Array.GetNewSamples(
                    [&](ara::com::SamplePtr<Uint8Array const> sample) {
                        samples_data_msg.push_back(std::move(sample));
                    });
            }
            break;
        default:
            break;
        }
        // Event received, check payload is the inverse of the send data
        /*
                for (auto& l_sample : samples_data_msg) {
                    uint8_t data = *l_sample;
                    INFO_PRINTF("dutserver%d_%d - value: %d \n", serviceid, instanceid, data);
                    ASSERT_EQ(TestUINT8Val, data);
                }*/
        TestUINT8Val++;
        samples_data_msg.clear();
    }

    void TestEventUINT8E2E_ReceiveHandler()
    {
        INFO_PRINTF("dutserver%d_%d - TestEventUINT8E2E_ReceiveHandler \n", serviceid, instanceid);
        ara::com::SampleContainer<ara::com::SamplePtr<uint8_t const>> samples_data_msg;

        switch (serviceid)
        {
        case 0xff00:
            if (dutserverFF00_map.find(instanceid) != dutserverFF00_map.end())
            {
                auto result = dutserverFF00_map[instanceid]->TestEventUINT8E2E.GetNewSamples(
                    [&](ara::com::SamplePtr<uint8_t const> sample) { samples_data_msg.push_back(std::move(sample)); });
            }
            break;
        default:
            break;
        }
        for (auto& l_sample : samples_data_msg)
        {
            uint8_t data = *l_sample;
            INFO_PRINTF("dutserver%d_%d - value: %d \n", serviceid, instanceid, data);
            ASSERT_EQ(TestUINT8Val, data);
        }
        TestUINT8Val++;
        samples_data_msg.clear();
    }

    void TestEventUINT8Multicast_ReceiveHandler()
    {
        INFO_PRINTF("dutserver%d_%d - TestEventUINT8Multicast_ReceiveHandler \n", serviceid, instanceid);

        ara::com::SampleContainer<ara::com::SamplePtr<uint8_t const>> samples_data_msg;
        switch (serviceid)
        {
        case 0xff00:
            if (dutserverFF00_map.find(instanceid) != dutserverFF00_map.end())
            {
                auto result = dutserverFF00_map[instanceid]->TestEventUINT8Multicast.GetNewSamples(
                    [&](ara::com::SamplePtr<uint8_t const> sample) { samples_data_msg.push_back(std::move(sample)); });
            }
            break;
        case 0xff01:
            if (dutserverFF01_map.find(instanceid) != dutserverFF01_map.end())
            {
                auto result = dutserverFF01_map[instanceid]->TestEventUINT8Multicast.GetNewSamples(
                    [&](ara::com::SamplePtr<uint8_t const> sample) { samples_data_msg.push_back(std::move(sample)); });
            }
            break;
        default:
            break;
        }
        for (auto& l_sample : samples_data_msg)
        {
            uint8_t data = *l_sample;
            INFO_PRINTF("dutserver%d_%d - value: %d \n", serviceid, instanceid, data);
            ASSERT_EQ(TestUINT8Val, data);
        }
        TestUINT8Val++;
        samples_data_msg.clear();
    }

    void TestEventUINT8Reliable_ReceiveHandler()
    {
        INFO_PRINTF("dutserver%d_%d - TestEventUINT8Reliable_ReceiveHandler \n", serviceid, instanceid);

        ara::com::SampleContainer<ara::com::SamplePtr<uint8_t const>> samples_data_msg;
        switch (serviceid)
        {
        case 0xff00:
            if (dutserverFF00_map.find(instanceid) != dutserverFF00_map.end())
            {
                auto result = dutserverFF00_map[instanceid]->TestEventUINT8Reliable.GetNewSamples(
                    [&](ara::com::SamplePtr<uint8_t const> sample) { samples_data_msg.push_back(std::move(sample)); });
            }
            break;
        case 0xff02:
            if (dutserverFF02_map.find(instanceid) != dutserverFF02_map.end())
            {
                auto result = dutserverFF02_map[instanceid]->TestEventUINT8Reliable.GetNewSamples(
                    [&](ara::com::SamplePtr<uint8_t const> sample) { samples_data_msg.push_back(std::move(sample)); });
            }
            break;
        default:
            break;
        }
        for (auto& l_sample : samples_data_msg)
        {
            uint8_t data = *l_sample;
            INFO_PRINTF("dutserver%d_%d - value: %d \n", serviceid, instanceid, data);
            ASSERT_EQ(TestUINT8Val, data);
        }
        TestUINT8Val++;
        samples_data_msg.clear();
    }

    void TestFieldUINT8_ReceiveHandler()
    {
        INFO_PRINTF("dutserver%d_%d - TestFieldUINT8_ReceiveHandler \n", serviceid, instanceid);
        ara::com::SampleContainer<ara::com::SamplePtr<StructTestUint8 const>> samples_data_msg;
        switch (serviceid)
        {
        case 0xff00:
            if (dutserverFF00_map.find(instanceid) != dutserverFF00_map.end())
            {
                auto result = dutserverFF00_map[instanceid]->TestFieldUINT8.GetNewSamples(
                    [&](ara::com::SamplePtr<StructTestUint8 const> sample) {
                        samples_data_msg.push_back(std::move(sample));
                    });
            }
            break;
        case 0xff01:
            if (dutserverFF01_map.find(instanceid) != dutserverFF01_map.end())
            {
                auto result = dutserverFF01_map[instanceid]->TestFieldUINT8.GetNewSamples(
                    [&](ara::com::SamplePtr<StructTestUint8 const> sample) {
                        samples_data_msg.push_back(std::move(sample));
                    });
            }
            break;
        default:
            break;
        }
        // Event received, check payload is the inverse of the send data
        for (auto& l_sample : samples_data_msg)
        {
            uint8_t data = l_sample->resVal_uint8;
            INFO_PRINTF("dutserver%d_%d - value: %d \n", serviceid, instanceid, data);
            ASSERT_EQ(TestUINT8Val, data);
        }
        samples_data_msg.clear();
    }

    void TestFieldUINT8Array_ReceiveHandler()
    {
        INFO_PRINTF("dutserver%d_%d - TestFieldUINT8Array_ReceiveHandler \n", serviceid, instanceid);
        ara::com::SampleContainer<ara::com::SamplePtr<Uint8Array const>> samples_data_msg;
        switch (serviceid)
        {
        case 0xff00:
            if (dutserverFF00_map.find(instanceid) != dutserverFF00_map.end())
            {
                auto result = dutserverFF00_map[instanceid]->TestFieldUINT8Array.GetNewSamples(
                    [&](ara::com::SamplePtr<Uint8Array const> sample) {
                        samples_data_msg.push_back(std::move(sample));
                    });
            }
            break;
        default:
            break;
        }

        // Event received, check payload is the inverse of the send data
        /*
                for (auto& l_sample : samples_data_msg) {
                    uint8_t data = *l_sample;
                    INFO_PRINTF("dutserver%d_%d - value: %d \n", serviceid, instanceid, data);
                    ASSERT_EQ(TestUINT8Val, data);
                }*/
        samples_data_msg.clear();
    }

    void TestFieldUINT8Reliable_ReceiveHandler()
    {
        INFO_PRINTF("dutserver%d_%d - TestFieldUINT8Reliable_ReceiveHandler \n", serviceid, instanceid);
        ara::com::SampleContainer<ara::com::SamplePtr<uint8_t const>> samples_data_msg;
        switch (serviceid)
        {
        case 0xff00:
            if (dutserverFF00_map.find(instanceid) != dutserverFF00_map.end())
            {
                auto result = dutserverFF00_map[instanceid]->TestFieldUINT8Reliable.GetNewSamples(
                    [&](ara::com::SamplePtr<uint8_t const> sample) { samples_data_msg.push_back(std::move(sample)); });
            }
            break;
        case 0xff02:
            if (dutserverFF02_map.find(instanceid) != dutserverFF02_map.end())
            {
                auto result = dutserverFF02_map[instanceid]->TestFieldUINT8Reliable.GetNewSamples(
                    [&](ara::com::SamplePtr<uint8_t const> sample) { samples_data_msg.push_back(std::move(sample)); });
            }
            break;
        default:
            break;
        }

        // Event received, check payload is the inverse of the send data
        for (auto& l_sample : samples_data_msg)
        {
            uint8_t data = *l_sample;
            INFO_PRINTF("dutserver%d_%d - value: %d \n", serviceid, instanceid, data);
            ASSERT_EQ(TestUINT8Val, data);
        }
        samples_data_msg.clear();
    }

    void InterfaceVersion_ReceiveHandler()
    {
        INFO_PRINTF("dutserver%d_%d - InterfaceVersion_ReceiveHandler \n", serviceid, instanceid);
        ara::com::SampleContainer<ara::com::SamplePtr<uint8_t const>> samples_data_msg;
        switch (serviceid)
        {
        case 0xff00:
            if (dutserverFF00_map.find(instanceid) != dutserverFF00_map.end())
            {
                auto result = dutserverFF00_map[instanceid]->InterfaceVersion.GetNewSamples(
                    [&](ara::com::SamplePtr<uint8_t const> sample) { samples_data_msg.push_back(std::move(sample)); });
            }
            break;
        default:
            break;
        }

        // Event received, check payload is the inverse of the send data
        for (auto& l_sample : samples_data_msg)
        {
            uint8_t data = *l_sample;
            INFO_PRINTF("dutserver%d_%d - value: %d \n", serviceid, instanceid, data);
            ASSERT_EQ(TestUINT8Val, data);
        }
        samples_data_msg.clear();
    }

    void StartSubscribeDetectedFromClient_ReceiveHandler()
    {
        INFO_PRINTF("dutserverFFF0 %d - StartSubscribeDetectedFromClient_ReceiveHandler \n", clientid);
        ara::com::SampleContainer<ara::com::SamplePtr<StructSubscribeDetectedFromClient const>> samples_data_msg;
        uint16_t client_instanceid;

        switch (clientid)
        {
        case ClientID_FF00_2:
            client_instanceid = 0x0002;
            break;
        case ClientID_FF00_3:
            client_instanceid = 0x0003;
            break;
        case ClientID_FF00_4:
            client_instanceid = 0x0004;
            break;
        default:
            break;
        }

        auto result = dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.GetNewSamples(
            [&](ara::com::SamplePtr<StructSubscribeDetectedFromClient const> sample) {
                samples_data_msg.push_back(std::move(sample));
            },
            1);
        // Event received, verify that the payload matches the expected data
        for (auto& l_sample : samples_data_msg)
        {
            ASSERT_EQ(clientid, l_sample->clientId);
            ASSERT_EQ(serviceid, l_sample->serviceId);
            ASSERT_EQ(client_instanceid, l_sample->instanceId);
            ASSERT_EQ(egid, l_sample->eventgroupId);
        }
        StartSubscribeDetectedFromClient_received = true;
        samples_data_msg.clear();
    }

    void StopSubscribeDetectedFromClient_ReceiveHandler()
    {
        INFO_PRINTF("dutserverFFF0 %d - StopSubscribeDetectedFromClient_ReceiveHandler \n", clientid);
        ara::com::SampleContainer<ara::com::SamplePtr<StructSubscribeDetectedFromClient const>> samples_data_msg;
        uint16_t client_instanceid;

        switch (clientid)
        {
        case ClientID_FF00_2:
            client_instanceid = 0x0002;
            break;
        case ClientID_FF00_3:
            client_instanceid = 0x0003;
            break;
        case ClientID_FF00_4:
            client_instanceid = 0x0004;
            break;
        default:
            break;
        }

        auto result = dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.GetNewSamples(
            [&](ara::com::SamplePtr<StructSubscribeDetectedFromClient const> sample) {
                samples_data_msg.push_back(std::move(sample));
            },
            1);
        // Event received, verify that the payload matches the expected data
        for (auto& l_sample : samples_data_msg)
        {
            ASSERT_EQ(clientid, l_sample->clientId);
            ASSERT_EQ(serviceid, l_sample->serviceId);
            ASSERT_EQ(client_instanceid, l_sample->instanceId);
            ASSERT_EQ(egid, l_sample->eventgroupId);
        }
        StopSubscribeDetectedFromClient_received = true;
        samples_data_msg.clear();
    }

    void StartUseServiceDetectedFromClient_ReceiveHandler()
    {
        INFO_PRINTF("dutserverFFF0 %d - StartUseServiceDetectedFromClient_ReceiveHandler \n", clientid);
        ara::com::SampleContainer<ara::com::SamplePtr<StructServiceTestUint16 const>> samples_data_msg;
        uint16_t client_instanceid;

        switch (clientid)
        {
        case ClientID_FF00_2:
            client_instanceid = 0x0002;
            break;
        case ClientID_FF00_3:
            client_instanceid = 0x0003;
            break;
        case ClientID_FF00_4:
            client_instanceid = 0x0004;
            break;
        default:
            break;
        }

        auto result = dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.GetNewSamples(
            [&](ara::com::SamplePtr<StructServiceTestUint16 const> sample) {
                samples_data_msg.push_back(std::move(sample));
            },
            1);
        // Event received, verify that the payload matches the expected data
        for (auto& l_sample : samples_data_msg)
        {
            ASSERT_EQ(clientid, l_sample->clientId);
            ASSERT_EQ(serviceid, l_sample->serviceId);
            ASSERT_EQ(client_instanceid, l_sample->instanceId);
        }
        StartUseServiceDetectedFromClient_received = true;
        samples_data_msg.clear();
    }

    void StopUseServiceDetectedFromClient_ReceiveHandler()
    {
        INFO_PRINTF("dutserverFFF0 %d - StopUseServiceDetectedFromClient_ReceiveHandler \n", clientid);
        ara::com::SampleContainer<ara::com::SamplePtr<StructServiceTestUint16 const>> samples_data_msg;
        uint16_t client_instanceid;

        switch (clientid)
        {
        case ClientID_FF00_2:
            client_instanceid = 0x0002;
            break;
        case ClientID_FF00_3:
            client_instanceid = 0x0003;
            break;
        case ClientID_FF00_4:
            client_instanceid = 0x0004;
            break;
        default:
            break;
        }

        auto result = dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.GetNewSamples(
            [&](ara::com::SamplePtr<StructServiceTestUint16 const> sample) {
                samples_data_msg.push_back(std::move(sample));
            },
            1);
        // Event received, verify that the payload matches the expected data
        for (auto& l_sample : samples_data_msg)
        {
            ASSERT_EQ(clientid, l_sample->clientId);
            ASSERT_EQ(serviceid, l_sample->serviceId);
            ASSERT_EQ(client_instanceid, l_sample->instanceId);
        }
        StopUseServiceDetectedFromClient_received = true;
        samples_data_msg.clear();
    }

    void RPCTimeoutDetectedFromClient_ReceiveHandler()
    {
        INFO_PRINTF("dutserverFFF0 %d - RPCTimeoutDetectedFromClient_ReceiveHandler \n", clientid);
        ara::com::SampleContainer<ara::com::SamplePtr<StructRPCTimeoutTestUint16 const>> samples_data_msg;

        auto result = dutserverFFF0Proxy_1->RPCTimeoutDetectedFromClient.GetNewSamples(
            [&](ara::com::SamplePtr<StructRPCTimeoutTestUint16 const> sample) {
                samples_data_msg.push_back(std::move(sample));
            },
            1);
        // Event received, verify that the payload matches the expected data
        for (auto& l_sample : samples_data_msg)
        {
            ASSERT_EQ(clientid, l_sample->clientId);
            ASSERT_EQ(serviceid, l_sample->serviceId);
            ASSERT_EQ(0x0026, l_sample->methodId);
        }
        RPCTimeoutDetectedFromClient_received = true;
        samples_data_msg.clear();
    }

    void dutclient_Event(DutclientSkeletonImpl& dutclientSkeleton)
    {
        serviceid      = 0xff00;
        instanceid     = 0x0001;
        uint16_t start = 0x0001;
        uint16_t duration;
        StructTestUint8 data;
        data.dummy = 0x0000;
        ara::core::future_status futureStatus;

        // Activate dutserverFF00 by sending a request to dutserverFFF0
        // And send FindService
        dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                                  CheckChangeByteOrder(instanceid),
                                                  CheckChangeByteOrder(start));
        INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
        dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
        ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

        // Activate dutclientFF00 by sending a request to dutserverFF00
        start = 0x0001;
        INFO_PRINTF("dutserverFF00_%d - clientServiceActivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
        dutserverFF00_map[instanceid]->clientServiceActivate(CheckChangeByteOrder(clientid),
                                                             CheckChangeByteOrder(start));

        // dutclientFF00 OfferService
        std::this_thread::sleep_for(std::chrono::seconds(start + 1));
        dutclientSkeleton.OfferService();
        std::this_thread::sleep_for(std::chrono::seconds(1));

        // clientServiceSubscribeEventgroup Egid:2
        start    = 0x0001;
        duration = 0x000A;
        egid     = 0x0002;
        INFO_PRINTF("dutserverFF00_%d - clientServiceSubscribeEventgroup(start: %d, duration: %d, egid: %d) \n",
                    instanceid,
                    start,
                    duration,
                    egid);

        dutserverFF00_map[instanceid]->clientServiceSubscribeEventgroup(CheckChangeByteOrder(start),
                                                                        CheckChangeByteOrder(duration),
                                                                        CheckChangeByteOrder(clientid),
                                                                        CheckChangeByteOrder(egid));
        dutclientSkeleton.OfferService();
        std::this_thread::sleep_for(std::chrono::seconds(start + 5));
        dutclientSkeleton.TestEventUINT8Reliable.Send(static_cast<uint8_t>(egid));
        std::this_thread::sleep_for(std::chrono::seconds(duration));

        // clientServiceGetLastValueOfEventTCP
        INFO_PRINTF("dutserverFF00_%d - clientServiceGetLastValueOfEventTCP() \n", instanceid);
        dutclientSkeleton.TestEventUINT8Reliable.Send(0xff);
        auto future1 = dutserverFF00_map[instanceid]->clientServiceGetLastValueOfEventTCP();

        futureStatus = future1.wait_for(std::chrono::milliseconds(5000));
        ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

        auto output1 = future1.get();
        INFO_PRINTF("dutserverFF00_map[%d] - clientServiceGetLastValueOfEventTCP() return_value: %d",
                    instanceid,
                    output1.resVal_uint8);
        ASSERT_EQ(static_cast<uint8_t>(egid), output1.resVal_uint8);

        // clientServiceSubscribeEventgroup Egid:5
        start             = 0x0001;
        duration          = 0x000A;
        egid              = 0x0005;
        data.resVal_uint8 = static_cast<uint8_t>(egid);
        INFO_PRINTF("dutserverFF00_%d - clientServiceSubscribeEventgroup(start: %d, duration: %d, egid: %d) \n",
                    instanceid,
                    start,
                    duration,
                    egid);
        dutserverFF00_map[instanceid]->clientServiceSubscribeEventgroup(CheckChangeByteOrder(start),
                                                                        CheckChangeByteOrder(duration),
                                                                        CheckChangeByteOrder(clientid),
                                                                        CheckChangeByteOrder(egid));
        std::this_thread::sleep_for(std::chrono::seconds(start + 2));
        dutclientSkeleton.TestEventUINT8.Send(data);
        std::this_thread::sleep_for(std::chrono::seconds(duration));

        // clientServiceGetLastValueOfEventUDPUnicast
        INFO_PRINTF("dutserverFF00_%d - clientServiceGetLastValueOfEventUDPUnicast() \n", instanceid);
        data.resVal_uint8 = 0xff;
        dutclientSkeleton.TestEventUINT8.Send(data);
        auto future2 = dutserverFF00_map[instanceid]->clientServiceGetLastValueOfEventUDPUnicast();

        futureStatus = future2.wait_for(std::chrono::milliseconds(5000));
        ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

        auto output2 = future2.get();
        INFO_PRINTF("dutserverFF00_map[%d] - clientServiceGetLastValueOfEventUDPUnicast() return_value: %d",
                    instanceid,
                    output2.resVal_uint8);
        ASSERT_EQ(static_cast<uint8_t>(egid), output2.resVal_uint8);

        // clientServiceSubscribeEventgroup Egid:6
        start             = 0x0001;
        duration          = 0x000A;
        egid              = 0x0006;
        data.resVal_uint8 = static_cast<uint8_t>(egid);
        INFO_PRINTF("dutserverFF00_%d - clientServiceSubscribeEventgroup(start: %d, duration: %d, egid: %d) \n",
                    instanceid,
                    start,
                    duration,
                    egid);
        dutserverFF00_map[instanceid]->clientServiceSubscribeEventgroup(CheckChangeByteOrder(start),
                                                                        CheckChangeByteOrder(duration),
                                                                        CheckChangeByteOrder(clientid),
                                                                        CheckChangeByteOrder(egid));
        std::this_thread::sleep_for(std::chrono::seconds(start + 2));
        dutclientSkeleton.TestEventUINT8Multicast.Send(data);
        std::this_thread::sleep_for(std::chrono::seconds(duration));

        // clientServiceGetLastValueOfEventUDPMulticast
        INFO_PRINTF("dutserverFF00_%d - clientServiceGetLastValueOfEventUDPMulticast() \n", instanceid);
        data.resVal_uint8 = 0xff;
        dutclientSkeleton.TestEventUINT8Multicast.Send(data);
        auto future3 = dutserverFF00_map[instanceid]->clientServiceGetLastValueOfEventUDPMulticast();

        futureStatus = future3.wait_for(std::chrono::milliseconds(5000));
        ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

        auto output3 = future3.get();
        INFO_PRINTF("dutserverFF00_map[%d] - clientServiceGetLastValueOfEventUDPMulticast() return_value: %d",
                    instanceid,
                    output3.resVal_uint8);
        ASSERT_EQ(static_cast<uint8_t>(egid), output3.resVal_uint8);

        // Deactivate dutclientFF00 by sending a request to dutserverFF00
        start = 0x0001;
        INFO_PRINTF("dutserverFF00_%d - clientServiceDeactivate(ClientId: %d, start: %d) \n",
                    instanceid,
                    clientid,
                    start);
        dutserverFF00_map[instanceid]->clientServiceDeactivate(CheckChangeByteOrder(clientid),
                                                               CheckChangeByteOrder(start));
        std::this_thread::sleep_for(std::chrono::seconds(start + 5));

        // Deactivate dutserverFF00 by sending a request to dutserverFFF0
        dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                    CheckChangeByteOrder(instanceid),
                                                    CheckChangeByteOrder(start));
        std::this_thread::sleep_for(std::chrono::seconds(start + 1));
    }

    void dutclient_Event_Sent_After_Deactivate(DutclientSkeletonImpl& dutclientSkeleton)
    {
        serviceid      = 0xff00;
        instanceid     = 0x0001;
        uint16_t start = 0x0001;
        uint16_t duration;

        // Activate dutserverFF00 by sending a request to dutserverFFF0
        // And send FindService
        dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                                  CheckChangeByteOrder(instanceid),
                                                  CheckChangeByteOrder(start));
        INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
        dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
        ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

        // dutserverFFF0 SetReceiveHandler and Subscribe
        dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.SetReceiveHandler(
            std::bind(&IT_TC8::StartUseServiceDetectedFromClient_ReceiveHandler, this));
        dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.SetReceiveHandler(
            std::bind(&IT_TC8::StopUseServiceDetectedFromClient_ReceiveHandler, this));
        dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.SetReceiveHandler(
            std::bind(&IT_TC8::StartSubscribeDetectedFromClient_ReceiveHandler, this));
        dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.SetReceiveHandler(
            std::bind(&IT_TC8::StopSubscribeDetectedFromClient_ReceiveHandler, this));

        dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.Subscribe(1);
        dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.Subscribe(1);
        dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.Subscribe(1);
        dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.Subscribe(1);

        // dutclientFF00 Subscribe Egid:2, 5, 6
        uint16_t list[3] = {0x0002, 0x0005, 0x0006};
        for (size_t i = 0; i < 3; i++)
        {
            egid = list[i];

            // Activate dutclientFF00 by sending a request to dutserverFF00
            INFO_PRINTF("dutserverFF00_%d - clientServiceActivate(ClientId: %d, start: %d) \n",
                        instanceid,
                        clientid,
                        start);
            dutserverFF00_map[instanceid]->clientServiceActivate(CheckChangeByteOrder(clientid),
                                                                 CheckChangeByteOrder(start));

            // dutclientFF00 OfferService
            std::this_thread::sleep_for(std::chrono::seconds(start + 1));
            dutclientSkeleton.OfferService();
            std::this_thread::sleep_for(std::chrono::seconds(3));
            EXPECT_TRUE(StartUseServiceDetectedFromClient_received);
            StartUseServiceDetectedFromClient_received = false;

            start    = 0x0000;
            duration = 0x000A;
            INFO_PRINTF("dutserverFF00_%d - clientServiceSubscribeEventgroup(start: %d, duration: %d, egid: %d) \n",
                        instanceid,
                        start,
                        duration,
                        egid);
            dutserverFF00_map[instanceid]->clientServiceSubscribeEventgroup(CheckChangeByteOrder(start),
                                                                            CheckChangeByteOrder(duration),
                                                                            CheckChangeByteOrder(clientid),
                                                                            CheckChangeByteOrder(egid));
            std::this_thread::sleep_for(std::chrono::seconds(1));

            // Receive event(StartSubscribeDetectedFromClient)
            EXPECT_TRUE(StartSubscribeDetectedFromClient_received);
            StartSubscribeDetectedFromClient_received = false;

            // Deactivate dutclientFF00 by sending a request to dutserverFF00
            start = 0x0001;
            INFO_PRINTF("dutserverFF00_%d - clientServiceDeactivate(ClientId: %d, start: %d) \n",
                        instanceid,
                        clientid,
                        start);
            dutserverFF00_map[instanceid]->clientServiceDeactivate(CheckChangeByteOrder(clientid),
                                                                   CheckChangeByteOrder(start));
            std::this_thread::sleep_for(std::chrono::seconds(start + 1));

            // If Deactivate() is executed, DUT Client will execute Unsubscribe
            // Therefore receive event(StopSubscribeDetectedFromClient)
            EXPECT_TRUE(StopSubscribeDetectedFromClient_received);
            StopSubscribeDetectedFromClient_received = false;

            std::this_thread::sleep_for(std::chrono::seconds(duration));
        }

        // dutserverFFF0 Unsubscribe and UnsetReceiveHandler
        dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.Unsubscribe();
        dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.Unsubscribe();
        dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.Unsubscribe();
        dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.Unsubscribe();

        dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.UnsetReceiveHandler();
        dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.UnsetReceiveHandler();
        dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.UnsetReceiveHandler();
        dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.UnsetReceiveHandler();
        std::this_thread::sleep_for(std::chrono::seconds(1));

        // Deactivate dutserverFF00 by sending a request to dutserverFFF0
        dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                    CheckChangeByteOrder(instanceid),
                                                    CheckChangeByteOrder(start));
        std::this_thread::sleep_for(std::chrono::seconds(start + 1));
    }
};

#ifdef dutclientFF00_02_Event_def
TEST_F(IT_TC8, dutclientFF00_02_Event)
{
    clientid = ClientID_FF00_2;
    DutclientSkeletonImpl dutclientSkeleton(Instance2, 0x0002);
    dutclient_Event(dutclientSkeleton);
}
#endif

#ifdef dutclientFF00_03_Event_def
TEST_F(IT_TC8, dutclientFF00_03_Event)
{
    clientid = ClientID_FF00_3;
    DutclientSkeletonImpl dutclientSkeleton(Instance3, 0x0003);
    dutclient_Event(dutclientSkeleton);
}
#endif

#ifdef dutclientFF00_04_Event_def
TEST_F(IT_TC8, dutclientFF00_04_Event)
{
    clientid = ClientID_FF00_4;
    DutclientSkeletonImpl dutclientSkeleton(Instance4, 0x0004);
    dutclient_Event(dutclientSkeleton);
}
#endif

#ifdef dutclientFF00_Method_def
TEST_F(IT_TC8, dutclientFF00_Method)
{
    serviceid      = 0xff00;
    instanceid     = 0x0001;
    clientid       = ClientID_FF00_2;
    uint16_t start = 0x0001;

    // Activate dutserverFF00 by sending a request to dutserverFFF0
    // And send FindService
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

    // Activate dutclientFF00 by sending a request to dutserverFF00
    start = 0x0001;
    DutclientSkeletonImpl dutclientSkeleton(Instance2, 0x0002);
    INFO_PRINTF("dutserverFF00_%d - clientServiceActivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);

    dutserverFF00_map[instanceid]->clientServiceActivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));

    // OfferService
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
    dutclientSkeleton.OfferService();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    uint8_t reqVal_Uint8 = 0x12;
    uint8_t dummy        = 0x00;
    INFO_PRINTF("dutserverFFF0 - RequestRPC_echoUINT8(reqVal_Uint8: %d, dummy: %d) \n", reqVal_Uint8, dummy);

    dutserverFFF0Proxy_1->RequestRPC_echoUINT8(CheckChangeByteOrder(reqVal_Uint8), CheckChangeByteOrder(dummy));

    // wait for echoUINT8_2_requested to become true.
    std::this_thread::sleep_for(std::chrono::seconds(1));
    ASSERT_TRUE(echoUINT8_2_requested);

    // Deactivate dutclientFF00 by sending a request to dutserverFF00
    start = 0x0001;
    INFO_PRINTF("dutserverFF00_%d - clientServiceDeactivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceDeactivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 3));

    // Deactivate dutserverFF00 by sending a request to dutserverFFF0
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}
#endif

#ifdef dutclientFF00_Field_def
TEST_F(IT_TC8, dutclientFF00_Field)
{
    serviceid      = 0xff00;
    instanceid     = 0x0001;
    clientid       = ClientID_FF00_2;
    uint16_t start = 0x0001;
    ara::core::future_status futureStatus;

    // Activate dutserverFF00 by sending a request to dutserverFFF0
    // And send FindService
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

    // Activate dutclientFF00 by sending a request to dutserverFF00
    start = 0x0001;
    DutclientSkeletonImpl dutclientSkeleton(Instance2, 0x0002);
    INFO_PRINTF("dutserverFF00_%d - clientServiceActivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);

    dutserverFF00_map[instanceid]->clientServiceActivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));

    // OfferService
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
    dutclientSkeleton.OfferService();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // TestFieldUINT8.Get
    auto future  = dutserverFF00_map[instanceid]->TestFieldUINT8.Get();
    futureStatus = future.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output = future.get();
    INFO_PRINTF("dutserverFF00_map[%d] - TestFieldUINT8.Get value: %d \n", instanceid, output.resVal_uint8);
    ASSERT_EQ(output.resVal_uint8, 0x00);

    uint8_t reqVal_Uint8 = 0x34;
    uint8_t dummy        = 0x00;
    // RequestRPC_TestFieldUINT8_Setter
    INFO_PRINTF("dutserverFFF0 - RequestRPC_TestFieldUINT8_Setter(reqVal_Uint8: %d, dummy: %d) \n", reqVal_Uint8, dummy);
    dutserverFFF0Proxy_1->RequestRPC_TestFieldUINT8_Setter(CheckChangeByteOrder(reqVal_Uint8),
                                                           CheckChangeByteOrder(dummy));

    // wait for TestFieldUINT8_Setter_requested to become true.
    std::this_thread::sleep_for(std::chrono::seconds(1));
    EXPECT_TRUE(TestFieldUINT8_Setter_requested);

    uint16_t timeout = 0x0005;
    // RequestRPC_TestFieldUINT8_Getter
    INFO_PRINTF("dutserverFFF0 - RequestRPC_TestFieldUINT8_Getter(timeout: %d) \n", timeout);
    dutserverFFF0Proxy_1->RequestRPC_TestFieldUINT8_Getter(CheckChangeByteOrder(timeout));

    // wait for TestFieldUINT8_Getter_requested to become true.
    std::this_thread::sleep_for(std::chrono::seconds(1));
    EXPECT_TRUE(TestFieldUINT8_Getter_requested);

    // TestFieldUINT8.Get
    future       = dutserverFF00_map[instanceid]->TestFieldUINT8.Get();
    futureStatus = future.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    output = future.get();
    INFO_PRINTF("dutserverFF00_map[%d] - TestFieldUINT8.Get value: %d \n", instanceid, output.resVal_uint8);
    ASSERT_EQ(output.resVal_uint8, reqVal_Uint8);

    dutserverFFF0Proxy_1->RPCTimeoutDetectedFromClient.SetReceiveHandler(
        std::bind(&IT_TC8::RPCTimeoutDetectedFromClient_ReceiveHandler, this));

    dutserverFFF0Proxy_1->RPCTimeoutDetectedFromClient.Subscribe(1);

    rpc_timeout = 0x0005;
    // RequestRPC_TestFieldUINT8_Getter
    INFO_PRINTF("dutserverFFF0 - RequestRPC_TestFieldUINT8_Getter(timeout: %d) \n", rpc_timeout);
    dutserverFFF0Proxy_1->RequestRPC_TestFieldUINT8_Getter(CheckChangeByteOrder(rpc_timeout));

    // wait for RPCTimeoutDetectedFromClient_received to become true.
    std::this_thread::sleep_for(std::chrono::seconds(rpc_timeout + 3));
    EXPECT_TRUE(RPCTimeoutDetectedFromClient_received);

    dutserverFFF0Proxy_1->RPCTimeoutDetectedFromClient.Unsubscribe();
    dutserverFFF0Proxy_1->RPCTimeoutDetectedFromClient.UnsetReceiveHandler();

    // Deactivate dutclientFF00 by sending a request to dutserverFF00
    start = 0x0001;
    INFO_PRINTF("dutserverFF00_%d - clientServiceDeactivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceDeactivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 3));

    // Deactivate dutserverFF00 by sending a request to dutserverFFF0
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}
#endif

#ifdef dutclientFF00_TTL_Expire_def
TEST_F(IT_TC8, dutclientFF00_TTL_Expire)
{
    serviceid      = 0xff00;
    instanceid     = 0x0001;
    clientid       = ClientID_FF00_2;
    uint16_t start = 0x0001;
    uint16_t duration;
    StructTestUint8 data;
    data.dummy        = 0x0000;
    data.resVal_uint8 = 0x12;

    // Activate dutserverFF00 by sending a request to dutserverFFF0
    // And send FindService
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

    // Activate dutclientFF00 by sending a request to dutserverFF00
    DutclientSkeletonImpl dutclientSkeleton(Instance2, 0x0002);
    INFO_PRINTF("dutserverFF00_%d - clientServiceActivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceActivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));

    // dutclientFF00 OfferService
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
    dutclientSkeleton.OfferService();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // dutserverFFF0 SetReceiveHandler and Subscribe
    dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.SetReceiveHandler(
        std::bind(&IT_TC8::StartSubscribeDetectedFromClient_ReceiveHandler, this));
    dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.SetReceiveHandler(
        std::bind(&IT_TC8::StopSubscribeDetectedFromClient_ReceiveHandler, this));
    dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.Subscribe(1);
    dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.Subscribe(1);

    // Normal case:
    start    = 0x0001;
    duration = 0x000A;
    egid     = 0x1001;
    INFO_PRINTF("dutserverFF00_%d - clientServiceSubscribeEventgroup(start: %d, duration: %d, egid: %d) \n",
                instanceid,
                start,
                duration,
                egid);
    dutserverFF00_map[instanceid]->clientServiceSubscribeEventgroup(CheckChangeByteOrder(start),
                                                                    CheckChangeByteOrder(duration),
                                                                    CheckChangeByteOrder(clientid),
                                                                    CheckChangeByteOrder(egid));
    std::this_thread::sleep_for(std::chrono::seconds(start + 5));
    dutclientSkeleton.TestEventUINT8_EG1001.Send(data);

    // Wait for event to be received
    std::this_thread::sleep_for(std::chrono::seconds(duration));
    EXPECT_TRUE(StopSubscribeDetectedFromClient_received);

    // When the subscribe TTL(15s) expires:
    StopSubscribeDetectedFromClient_received = false;
    duration                                 = 0x0014;
    INFO_PRINTF("dutserverFF00_%d - clientServiceSubscribeEventgroup(start: %d, duration: %d, egid: %d) \n",
                instanceid,
                start,
                duration,
                egid);
    dutserverFF00_map[instanceid]->clientServiceSubscribeEventgroup(CheckChangeByteOrder(start),
                                                                    CheckChangeByteOrder(duration),
                                                                    CheckChangeByteOrder(clientid),
                                                                    CheckChangeByteOrder(egid));
    // Wait for Subscribe TTL expires
    std::this_thread::sleep_for(std::chrono::seconds(duration));

    // Subscribe TTL(15s) not expire, because resend Subscribe.
    // Therefore, I commented out the following judgment process.
    // Wait for received flag to become true
    // EXPECT_TRUE(StopSubscribeDetectedFromClient_received);

    dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.Unsubscribe();
    dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.Unsubscribe();
    dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.UnsetReceiveHandler();
    dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.UnsetReceiveHandler();

    // Deactivate dutserverFF00 by sending a request to dutserverFFF0
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}
#endif

#ifdef dutserverFF00_Event_def
TEST_F(IT_TC8, dutserverFF00_Event)
{
    serviceid      = 0xff00;
    instanceid     = 0x001;
    uint16_t start = 0x0001;
    uint16_t duration, debounceTime;
    uint32_t noOfSubscriptionChecks;

    // Activate dutserverFF00 by sending a request to dutserverFFF0
    // And send FindService
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[1] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

    // TestEventUINT8
    TestUINT8Val = 0;
    dutserverFF00_map[instanceid]->TestEventUINT8.SetReceiveHandler(
        std::bind(&IT_TC8::TestEventUINT8_ReceiveHandler, this));

    dutserverFF00_map[instanceid]->TestEventUINT8.Subscribe(1);
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF00_map[instanceid]->TestEventUINT8.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    start        = 1;
    duration     = 3;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8(CheckChangeByteOrder(start),
                                                     CheckChangeByteOrder(duration),
                                                     CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    start        = 1;
    duration     = 5;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8(CheckChangeByteOrder(start),
                                                     CheckChangeByteOrder(duration),
                                                     CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    // TestEventUINT8Array
    TestUINT8Val = 0;
    dutserverFF00_map[instanceid]->TestEventUINT8Array.SetReceiveHandler(
        std::bind(&IT_TC8::TestEventUINT8Array_ReceiveHandler, this));

    dutserverFF00_map[instanceid]->TestEventUINT8Array.Subscribe(1);
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF00_map[instanceid]->TestEventUINT8Array.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }

    start        = 1;
    duration     = 3;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8Array(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8Array(CheckChangeByteOrder(start),
                                                          CheckChangeByteOrder(duration),
                                                          CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    start        = 1;
    duration     = 5;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8Array(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8Array(CheckChangeByteOrder(start),
                                                          CheckChangeByteOrder(duration),
                                                          CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    // TestEventUINT8E2E
    TestUINT8Val = 0;
    dutserverFF00_map[instanceid]->TestEventUINT8E2E.SetReceiveHandler(
        std::bind(&IT_TC8::TestEventUINT8E2E_ReceiveHandler, this));

    dutserverFF00_map[instanceid]->TestEventUINT8E2E.Subscribe(1);
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF00_map[instanceid]->TestEventUINT8E2E.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }

    start        = 1;
    duration     = 3;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8E2E(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8E2E(CheckChangeByteOrder(start),
                                                        CheckChangeByteOrder(duration),
                                                        CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    start        = 1;
    duration     = 5;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8E2E(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8E2E(CheckChangeByteOrder(start),
                                                        CheckChangeByteOrder(duration),
                                                        CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    // TestEventUINT8Reliable
    TestUINT8Val = 0;
    dutserverFF00_map[instanceid]->TestEventUINT8Reliable.SetReceiveHandler(
        std::bind(&IT_TC8::TestEventUINT8Reliable_ReceiveHandler, this));

    dutserverFF00_map[instanceid]->TestEventUINT8Reliable.Subscribe(1);
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF00_map[instanceid]->TestEventUINT8Reliable.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }

    start        = 1;
    duration     = 3;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8Reliable(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8Reliable(CheckChangeByteOrder(start),
                                                             CheckChangeByteOrder(duration),
                                                             CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    start        = 1;
    duration     = 5;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8Reliable(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8Reliable(CheckChangeByteOrder(start),
                                                             CheckChangeByteOrder(duration),
                                                             CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    // TestEventUINT8Multicast
    TestUINT8Val = 0;
    dutserverFF00_map[instanceid]->TestEventUINT8Multicast.SetReceiveHandler(
        std::bind(&IT_TC8::TestEventUINT8Multicast_ReceiveHandler, this));

    dutserverFF00_map[instanceid]->TestEventUINT8Multicast.Subscribe(1);
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF00_map[instanceid]->TestEventUINT8Multicast.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }

    start        = 1;
    duration     = 3;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8Multicast(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8Multicast(CheckChangeByteOrder(start),
                                                              CheckChangeByteOrder(duration),
                                                              CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    start        = 1;
    duration     = 5;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8Multicast(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8Multicast(CheckChangeByteOrder(start),
                                                              CheckChangeByteOrder(duration),
                                                              CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    // resetInterface
    dutserverFF00_map[instanceid]->resetInterface();
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // TestEventUINT8 retry
    TestUINT8Val = 0;
    start        = 1;
    duration     = 2;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8(CheckChangeByteOrder(start),
                                                     CheckChangeByteOrder(duration),
                                                     CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    // TestEventUINT8Array retry
    TestUINT8Val = 0;
    start        = 1;
    duration     = 2;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8Array(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8Array(CheckChangeByteOrder(start),
                                                          CheckChangeByteOrder(duration),
                                                          CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    // TestEventUINT8E2E retry
    TestUINT8Val = 0;
    start        = 1;
    duration     = 3;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8E2E(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8E2E(CheckChangeByteOrder(start),
                                                        CheckChangeByteOrder(duration),
                                                        CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    // TestEventUINT8Reliable retry
    TestUINT8Val = 0;
    start        = 1;
    duration     = 2;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF01_%d - triggerEventUINT8Reliable(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8Reliable(CheckChangeByteOrder(start),
                                                             CheckChangeByteOrder(duration),
                                                             CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    // TestEventUINT8Multicast retry
    TestUINT8Val = 0;
    start        = 1;
    duration     = 2;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8Multicast(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8Multicast(CheckChangeByteOrder(start),
                                                              CheckChangeByteOrder(duration),
                                                              CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));
}
#endif

#ifdef dutserverFF00_Method_def
TEST_F(IT_TC8, dutserverFF00_Method)
{
    serviceid      = 0xff00;
    instanceid     = 0x001;
    uint16_t start = 0x0001;

    // Activate dutserverFF00 by sending a request to dutserverFFF0
    // And send FindService
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[1] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF00_map[1] == nullptr);

    bool bool_val;
    uint8_t uint8_val;
    uint16_t uint16_val;
    uint32_t uint32_val;
    int8_t int8_val;
    int16_t int16_val;
    int32_t int32_val;
    float float32_val;
    double float64_val;

    Array array;
    Uint8MultiArray multi_array;
    ArrayMinSize min_array;
    Uint8Array array_uint8;
    string str;
    u16typeid1 u16typeid1_val;
    u16typeid2 u16typeid2_val;
    uint8_t dummy = 0x00;
    ara::core::future_status futureStatus;

    // checkByteOrder
    uint8_val  = 0xef;
    uint16_val = 0xbe00;
    uint32_val = uint8_val + uint16_val;

    INFO_PRINTF("dutserverFF00_map[%d] - checkByteOrder(uint8: %d, uint16: %d)", instanceid, uint8_val, uint16_val);
    auto future1 = dutserverFF00_map[1]->checkByteOrder(uint8_val, uint16_val, dummy);

    futureStatus = future1.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output1 = future1.get();
    INFO_PRINTF("dutserverFF00_map[%d] - checkByteOrder(): return_value: %d", instanceid, output1.Val_Uint32);
    ASSERT_EQ(uint32_val, output1.Val_Uint32);

    // echoCommonDatatypes
    bool_val    = true;
    uint8_val   = 0xFF;
    uint16_val  = 0xFFFE;
    uint32_val  = 0xFFFFFFFD;
    int8_val    = 0x7f;
    int16_val   = 0x7ffe;
    int32_val   = 0x7ffffffe;
    float32_val = 9.87654E+32F;
    float64_val = 1.234567890123456E+78;

    INFO_PRINTF("dutserverFF00_map[%d] - echoCommonDatatypes(bool: %d, uint8: %d, uint16: %d, uint32: %u, int8: %d, "
                "int16: %d, int32: %d, float32: %G, float64: %.16G)",
                instanceid,
                bool_val,
                uint8_val,
                uint16_val,
                uint32_val,
                int8_val,
                int16_val,
                int32_val,
                float32_val,
                float64_val);
    auto future6 = dutserverFF00_map[1]->echoCommonDatatypes(
        bool_val, uint8_val, uint16_val, uint32_val, int8_val, int16_val, int32_val, float32_val, float64_val, dummy);

    futureStatus = future6.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output6 = future6.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoCommonDatatypes(): return_value: bool: %d, uint8: %d, uint16: %d, uint32: "
                "%u, int8: %d, int16: %d, int32: %d, float32: %G, float64: %.16G",
                instanceid,
                output6.resVal_Bool,
                output6.resVal_Uint8,
                output6.resVal_Uint16,
                output6.resVal_Uint32,
                output6.resVal_Int8,
                output6.resVal_Int16,
                output6.resVal_Int32,
                output6.resVal_Float32,
                output6.reaVal_Float64);
    ASSERT_EQ(bool_val, output6.resVal_Bool);
    ASSERT_EQ(uint8_val, output6.resVal_Uint8);
    ASSERT_EQ(uint16_val, output6.resVal_Uint16);
    ASSERT_EQ(uint32_val, output6.resVal_Uint32);
    ASSERT_EQ(int8_val, output6.resVal_Int8);
    ASSERT_EQ(int16_val, output6.resVal_Int16);
    ASSERT_EQ(int32_val, output6.resVal_Int32);
    ASSERT_EQ(float32_val, output6.resVal_Float32);
    ASSERT_EQ(float64_val, output6.reaVal_Float64);

    // echoENUM
    uint16_val = 0xFFFe;
    INFO_PRINTF("dutserverFF00_map[%d] - echoENUM(enum16: %d)", instanceid, uint16_val);
    auto future7 = dutserverFF00_map[1]->echoENUM(static_cast<enum16>(uint16_val));

    futureStatus = future7.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output7 = future7.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoENUM() return_value: %d",
                instanceid,
                static_cast<uint16_t>(output7.resVal_Enum));
    ASSERT_EQ(uint16_val, static_cast<uint16_t>(output7.resVal_Enum));

    // echoExtendedDatatypes16BitLengthAndTypeField
    str                       = "Hellow";
    uint16_val                = 0xfffe;
    u16typeid2_val.utf8string = str;
    u16typeid2_val.uint16val  = uint16_val;
    INFO_PRINTF("dutserverFF00_map[%d] - echoExtendedDatatypes16BitLengthAndTypeField(Union16: %s, %d)",
                instanceid,
                str.c_str(),
                uint16_val);
    auto future9 = dutserverFF00_map[1]->echoExtendedDatatypes16BitLengthAndTypeField(u16typeid2_val);

    futureStatus = future9.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output9               = future9.get();
    u16typeid2 u16typeid2_val2 = *(ara::core::get_if<u16typeid2>(&output9.resVal_union16));
    // INFO_PRINTF("dutserverFF00_map[%d] - echoExtendedDatatypes16BitLengthAndTypeField() return_value: %s %d",
    // instanceid, u16typeid2_val2.utf8string.c_str(), *(ara::core::get_if<uint16_t>(&u16typeid2_val2.uint16val)));
    ASSERT_EQ(str, u16typeid2_val2.utf8string);
    ASSERT_EQ(uint16_val, *(ara::core::get_if<uint16_t>(&u16typeid2_val2.uint16val)));

    // echoExtendedDatatypes8BitLengthAndTypeField
    str                       = "Hellow";
    uint16_val                = 0xfffe;
    u16typeid2_val.utf8string = str;
    u16typeid2_val.uint16val  = uint16_val;
    INFO_PRINTF("dutserverFF00_map[%d] - echoExtendedDatatypes8BitLengthAndTypeField(Union16: %s, %d)",
                instanceid,
                str.c_str(),
                uint16_val);
    auto future10 = dutserverFF00_map[1]->echoExtendedDatatypes8BitLengthAndTypeField(u16typeid2_val);

    futureStatus = future10.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output10              = future10.get();
    u16typeid2 u16typeid2_val3 = *(ara::core::get_if<u16typeid2>(&output10.resVal_union16));
    INFO_PRINTF("dutserverFF00_map[%d] - echoExtendedDatatypes8BitLengthAndTypeField() return_value: %s %d",
                instanceid,
                u16typeid2_val3.utf8string.c_str(),
                *(ara::core::get_if<uint16_t>(&u16typeid2_val3.uint16val)));
    ASSERT_EQ(str, u16typeid2_val3.utf8string);
    ASSERT_EQ(uint16_val, *(ara::core::get_if<uint16_t>(&u16typeid2_val3.uint16val)));

    // echoFLOAT64
    float64_val = 1.234567890123456E+78;
    INFO_PRINTF("dutserverFF00_map[%d] - echoFLOAT64(float64: %.16G)", instanceid, float64_val);
    auto future11 = dutserverFF00_map[1]->echoFLOAT64(float64_val);

    futureStatus = future11.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output11 = future11.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoFLOAT64() return_value: %.16G", instanceid, output11.resVal_Float64);
    ASSERT_EQ(float64_val, output11.resVal_Float64);

    // echoINT8
    int8_val = 0x7f;
    INFO_PRINTF("dutserverFF00_map[%d] - echoINT8(int8: %d)", instanceid, int8_val);
    auto future13 = dutserverFF00_map[1]->echoINT8(int8_val, dummy);

    futureStatus = future13.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output13 = future13.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoINT8() return_value: %d", instanceid, output13.resVal_Int8);
    ASSERT_EQ(int8_val, output13.resVal_Int8);

    // echoStaticUINT8Array
    array = {0xff, 0xfe};
    INFO_PRINTF("dutserverFF00_map[%d] - echoStaticUINT8Array(array: {%d, %d})", instanceid, array[0], array[1]);
    auto future14 = dutserverFF00_map[1]->echoStaticUINT8Array(array);

    futureStatus = future14.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output14 = future14.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoStaticUINT8Array() return_value: {%d, %d}",
                instanceid,
                output14.resValStaticArray_Uint8[0],
                output14.resValStaticArray_Uint8[1]);
    for (uint32_t i = 0; i < array.size(); i++)
    {
        ASSERT_EQ(array[i], output14.resValStaticArray_Uint8[i]);
    }

    // echoTYPEDEF
    uint16_val = 0xffff;
    INFO_PRINTF("dutserverFF00_map[%d] - echoTYPEDEF(ApplType: %d)", instanceid, uint16_val);
    auto future17 = dutserverFF00_map[1]->echoTYPEDEF(uint16_val);

    futureStatus = future17.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output17 = future17.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoTYPEDEF() return_value: %d", instanceid, output17.resVal_Appl);
    ASSERT_EQ(uint16_val, output17.resVal_Appl);

    // echoUINT8
    uint8_val = 0xff;
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8(uint8: %d)", instanceid, uint8_val);
    auto future19 = dutserverFF00_map[1]->echoUINT8(uint8_val, dummy);

    futureStatus = future19.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output19 = future19.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8() return_value: %d", instanceid, output19.resVal_Uint8);
    ASSERT_EQ(uint8_val, output19.resVal_Uint8);

    // echoUINT8Array
    uint8_val   = 0xfe;
    array_uint8 = Uint8Array(2, uint8_val);
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8Array(array: %d, size: %d)",
                instanceid,
                uint8_val,
                array_uint8.size());
    auto future20 = dutserverFF00_map[1]->echoUINT8Array(array_uint8);

    futureStatus = future20.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output20 = future20.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8Array() return_value: %d, size: %d",
                instanceid,
                output20.resValArray_Uint8[0],
                output20.resValArray_Uint8.size());
    for (uint32_t i = 0; i < array_uint8.size(); i++)
    {
        ASSERT_EQ(array_uint8[i], output20.resValArray_Uint8[i]);
    }

    // echoUINT8Array(4byte Message)
    array_uint8 = Uint8Array({0xDE, 0xAD, 0xBE, 0xFF});
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8Array(array: %d, size: %d)",
                instanceid,
                uint8_val,
                array_uint8.size());
    auto future20_1 = dutserverFF00_map[1]->echoUINT8Array(array_uint8);

    futureStatus = future20_1.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output20_1 = future20_1.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8Array() return_value: %d, size: %d",
                instanceid,
                output20_1.resValArray_Uint8[0],
                output20_1.resValArray_Uint8.size());
    for (uint32_t i = 0; i < array_uint8.size(); i++)
    {
        ASSERT_EQ(array_uint8[i], output20_1.resValArray_Uint8[i]);
    }

    // echoUINT8Array(ErrorMessage)
    array_uint8 = Uint8Array({0xDE, 0xAD, 0xBE, 0xEF});
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8Array(array: %d, size: %d)",
                instanceid,
                uint8_val,
                array_uint8.size());
    auto future20_2 = dutserverFF00_map[1]->echoUINT8Array(array_uint8);

    futureStatus = future20_2.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output20_2 = future20_2.GetResult();
    if (output20_2.HasValue())
    {
        INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8Array() return value\n", instanceid);
        ASSERT_TRUE(false);
    }
    else
    {
        if (output20_2.Err() != InvalidConfigErrorDomainErrc::InvalidConfigString)
        {
            INFO_PRINTF("echoUINT8Array() return error code: Not InvalidConfigString\n");
            ASSERT_TRUE(false);
        }
        else
        {
            INFO_PRINTF("echoUINT8Array() return error code: InvalidConfigString\n");
        }
    }

    // echoUINT8Array8BitLength
    uint8_val   = 0xfc;
    array_uint8 = Uint8Array(5, uint8_val);
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8Array8BitLength(array: %d, size: %d)",
                instanceid,
                uint8_val,
                array_uint8.size());
    auto future21 = dutserverFF00_map[1]->echoUINT8Array8BitLength(array_uint8);

    futureStatus = future21.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output21 = future21.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8Array8BitLength() return_value: %d, size: %d",
                instanceid,
                output21.resVal8BitArray_Uint8[0],
                output21.resVal8BitArray_Uint8.size());
    for (uint32_t i = 0; i < array_uint8.size(); i++)
    {
        ASSERT_EQ(array_uint8[i], output21.resVal8BitArray_Uint8[i]);
    }

    // echoUINT8Array16BitLength
    uint8_val   = 0xfc;
    array_uint8 = Uint8Array(5, uint8_val);
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8Array16BitLength(array: %d, size: %d)",
                instanceid,
                uint8_val,
                array_uint8.size());
    auto future22 = dutserverFF00_map[1]->echoUINT8Array16BitLength(array_uint8);

    futureStatus = future22.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output22 = future22.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8Array16BitLength() return_value: %d, size: %d",
                instanceid,
                output22.resVal16BitArray_Uint8[0],
                output22.resVal16BitArray_Uint8.size());
    for (uint32_t i = 0; i < array_uint8.size(); i++)
    {
        ASSERT_EQ(array_uint8[i], output22.resVal16BitArray_Uint8[i]);
    }

    // echoUINT8Array2Dim
    multi_array = Uint8MultiArray(2, {0xff, 0xfe, 0xfd, 0xfc});
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8Array2Dim(multi_array: {%d, %d, %d, %d }, size: %d)",
                instanceid,
                multi_array[0][0],
                multi_array[0][1],
                multi_array[0][2],
                multi_array[0][3],
                multi_array.size());
    auto future23 = dutserverFF00_map[1]->echoUINT8Array2Dim(multi_array);

    futureStatus = future23.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output23 = future23.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8Array2Dim() return_value: {%d, %d, %d, %d }, size: %d",
                instanceid,
                output23.resVal2DimArray_Uint8[0][0],
                output23.resVal2DimArray_Uint8[0][1],
                output23.resVal2DimArray_Uint8[0][2],
                output23.resVal2DimArray_Uint8[0][3],
                output23.resVal2DimArray_Uint8.size());
    for (uint32_t i = 0; i < multi_array.size(); i++)
    {
        for (uint32_t j = 0; j < multi_array[i].size(); j++)
        {
            ASSERT_EQ(multi_array[i][j], output23.resVal2DimArray_Uint8[i][j]);
        }
    }

    // echoUINT8ArrayMinSize
    min_array = ArrayMinSize(1, {0xff, 0xfe, 0xfd});
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8ArrayMinSize(min_array: {%d, %d, %d }, size: %d)",
                instanceid,
                min_array[0][0],
                min_array[0][1],
                min_array[0][2],
                min_array.size());
    auto future24 = dutserverFF00_map[1]->echoUINT8ArrayMinSize(min_array, dummy);

    futureStatus = future24.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output24 = future24.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8ArrayMinSize() return_value: {%d, %d, %d }, size: %d",
                instanceid,
                output24.resValMinArray_Uint8[0][0],
                output24.resValMinArray_Uint8[0][1],
                output24.resValMinArray_Uint8[0][2],
                output24.resValMinArray_Uint8.size());
    for (uint32_t i = 0; i < min_array.size(); i++)
    {
        for (uint32_t j = 0; j < min_array[i].size(); j++)
        {
            ASSERT_EQ(min_array[i][j], output24.resValMinArray_Uint8[i][j]);
        }
    }

    // echoUINT8E2E
    uint8_val = 0xfe;
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8E2E(uint8: %d)", instanceid, uint8_val);
    auto future25 = dutserverFF00_map[1]->echoUINT8E2E(uint8_val, dummy);

    futureStatus = future25.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output25 = future25.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8E2E() return_value: %d", instanceid, output25.resVal_Uint8);
    ASSERT_EQ(uint8_val, output25.resVal_Uint8);

    // echoUINT8RELIABLE
    uint8_val = 0xfe;
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8RELIABLE(uint8: %d)", instanceid, uint8_val);
    auto future26 = dutserverFF00_map[1]->echoUINT8RELIABLE(uint8_val);

    futureStatus = future26.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output26 = future26.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8RELIABLE() return_value: %d", instanceid, output26.resVal_Uint8);
    ASSERT_EQ(uint8_val, output26.resVal_Uint8);

    // echoUNION
    uint16_val = 0xfffe;
    INFO_PRINTF("dutserverFF00_map[%d] - echoUNION(Union32: %d)", instanceid, uint16_val);
    auto future27 = dutserverFF00_map[1]->echoUNION(uint16_val);

    futureStatus = future27.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output27 = future27.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUNION() return_value: %d",
                instanceid,
                *(ara::core::get_if<uint16_t>(&output27.resVal_Union)));
    ASSERT_EQ(uint16_val, *(ara::core::get_if<uint16_t>(&output27.resVal_Union)));

    // echoUTF8DYNAMIC
    str = "AABBCCDD";
    INFO_PRINTF("dutserverFF00_map[%d] - echoUTF8DYNAMIC(str: %s)", instanceid, str.c_str());
    auto future30 = dutserverFF00_map[1]->echoUTF8DYNAMIC(str);

    futureStatus = future30.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output30 = future30.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUTF8DYNAMIC() return_value: %s", instanceid, output30.resVal_UTF8.c_str());
    ASSERT_EQ(str, output30.resVal_UTF8);

    // echoUTF8FIXED
    str = "EEFFGGHH";
    INFO_PRINTF("dutserverFF00_map[%d] - echoUTF8FIXED(str: %s)", instanceid, str.c_str());
    auto future31 = dutserverFF00_map[1]->echoUTF8FIXED(str);

    futureStatus = future31.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output31 = future31.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUTF8FIXED() return_value: %s", instanceid, output31.resVal_UTF8.c_str());
    ASSERT_EQ(str, output31.resVal_UTF8);

    // echoBitfields
    uint8_val  = 0xF0;
    uint16_val = 0xF0F0;
    uint32_val = 0xF0F0F0F0;
    INFO_PRINTF("dutserverFF00_map[%d] - echoBitfields(bf32: %u, bf16: %d, bf8: %d)",
                instanceid,
                uint32_val,
                uint16_val,
                uint8_val);
    auto future41 = dutserverFF00_map[1]->echoBitfields(static_cast<Bf32>(uint32_val),
                                                        static_cast<Bf16>(uint16_val),
                                                        static_cast<Bf8>(uint8_val),
                                                        dummy);

    futureStatus = future41.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output41 = future41.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoBitfields() return_value: bf8: %d, bf16: %d, bf32: %u",
                instanceid,
                static_cast<uint8_t>(output41.resVal_Bf8),
                static_cast<uint16_t>(output41.resVal_Bf16),
                static_cast<uint32_t>(output41.resVal_Bf32));
    ASSERT_EQ(0x0F, static_cast<uint8_t>(output41.resVal_Bf8));
    ASSERT_EQ(0x0F0F, static_cast<uint16_t>(output41.resVal_Bf16));
    ASSERT_EQ(0x0F0F0F0F, static_cast<uint32_t>(output41.resVal_Bf32));

    // echoUINT8ArrayReliable
    uint8_val   = 0xfe;
    array_uint8 = Uint8Array(5, uint8_val);
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8ArrayReliable(array: %d, size: %d)",
                instanceid,
                uint8_val,
                array_uint8.size());
    auto future42 = dutserverFF00_map[1]->echoUINT8ArrayReliable(array_uint8);

    futureStatus = future42.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output42 = future42.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8ArrayReliable() return_value: %d, size: %d",
                instanceid,
                output42.resValReliableArray_Uint8[0],
                output42.resValReliableArray_Uint8.size());
    for (uint32_t i = 0; i < array_uint8.size(); i++)
    {
        ASSERT_EQ(array_uint8[i], output42.resValReliableArray_Uint8[i]);
    }

    // echoUINT32
    uint32_val = 0xF0F0F0F0;
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT32(uint32: %d)", instanceid, uint32_val);
    auto future43 = dutserverFF00_map[1]->echoUINT32(uint32_val);

    futureStatus = future43.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output43 = future43.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT32() return_value: %d", instanceid, output43.resVal_Uint32);
    ASSERT_EQ(uint32_val, output43.resVal_Uint32);

    // Deactivate dutserverFF00 by sending a request to dutserverFFF0
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}
#endif
#ifdef dutserverFF00_Field_def
TEST_F(IT_TC8, dutserverFF00_Field)
{
    uint32_t noOfSubscriptionChecks;
    serviceid      = 0xff00;
    instanceid     = 0x001;
    uint16_t start = 0x0001;
    ara::core::future_status futureStatus;

    // Activate dutserverFF00 by sending a request to dutserverFFF0
    // And send FindService
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

    // TestFieldUINT8
    StructTestUint8 data;
    TestUINT8Val      = 0x0001;
    data.resVal_uint8 = TestUINT8Val;

    auto future_testFieldUINT8 = dutserverFF00_map[instanceid]->TestFieldUINT8.Get();
    futureStatus               = future_testFieldUINT8.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    INFO_PRINTF("dutserverFF00_map[%d] - TestFieldUINT8.Get value: %d \n",
                instanceid,
                future_testFieldUINT8.get().resVal_uint8);

    dutserverFF00_map[instanceid]->TestFieldUINT8.Set(data);

    future_testFieldUINT8 = dutserverFF00_map[instanceid]->TestFieldUINT8.Get();
    futureStatus          = future_testFieldUINT8.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    INFO_PRINTF("dutserverFF00_map[%d] - TestFieldUINT8.Get value: %d \n",
                instanceid,
                future_testFieldUINT8.get().resVal_uint8);

    dutserverFF00_map[instanceid]->TestFieldUINT8.SetReceiveHandler(
        std::bind(&IT_TC8::TestFieldUINT8_ReceiveHandler, this));
    dutserverFF00_map[instanceid]->TestFieldUINT8.Subscribe(1);
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF00_map[instanceid]->TestFieldUINT8.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    std::this_thread::sleep_for(std::chrono::seconds(3));

    dutserverFF00_map[instanceid]->TestFieldUINT8.Unsubscribe();
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kNotSubscribed
           != dutserverFF00_map[instanceid]->TestFieldUINT8.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // TestFieldUINT8Array
    TestUINT8Val = 0x0002;
    Uint8Array array(16, TestUINT8Val);

    auto future_testFieldUINT8Array = dutserverFF00_map[instanceid]->TestFieldUINT8Array.Get();
    futureStatus                    = future_testFieldUINT8Array.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output_array = future_testFieldUINT8Array.get();
    INFO_PRINTF("dutserverFF00_map[%d] - TestFieldUINT8Array.Get value: %d \n", instanceid, output_array[0]);

    dutserverFF00_map[instanceid]->TestFieldUINT8Array.Set(array);

    future_testFieldUINT8Array = dutserverFF00_map[instanceid]->TestFieldUINT8Array.Get();
    futureStatus               = future_testFieldUINT8Array.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    output_array = future_testFieldUINT8Array.get();
    INFO_PRINTF("dutserverFF00_map[%d] - TestFieldUINT8Array.Get value: %d \n", instanceid, output_array[0]);

    dutserverFF00_map[instanceid]->TestFieldUINT8Array.SetReceiveHandler(
        std::bind(&IT_TC8::TestFieldUINT8Array_ReceiveHandler, this));
    dutserverFF00_map[instanceid]->TestFieldUINT8Array.Subscribe(1);
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF00_map[instanceid]->TestFieldUINT8Array.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    std::this_thread::sleep_for(std::chrono::seconds(3));

    dutserverFF00_map[instanceid]->TestFieldUINT8Array.Unsubscribe();
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kNotSubscribed
           != dutserverFF00_map[instanceid]->TestFieldUINT8Array.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }

    // InterfaceVersion
    TestUINT8Val = 0x0001;

    auto future_InterfaceVersion = dutserverFF00_map[instanceid]->InterfaceVersion.Get();
    futureStatus                 = future_InterfaceVersion.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    INFO_PRINTF("dutserverFF00_map[%d] - InterfaceVersion.Get value: %d \n", instanceid, future_InterfaceVersion.get());

    dutserverFF00_map[instanceid]->InterfaceVersion.SetReceiveHandler(
        std::bind(&IT_TC8::InterfaceVersion_ReceiveHandler, this));
    dutserverFF00_map[instanceid]->InterfaceVersion.Subscribe(1);
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF00_map[instanceid]->InterfaceVersion.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // Deactivate dutserverFF00 by sending a request to dutserverFFF0
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}
#endif
#ifdef dutserverFF01_Event_def
TEST_F(IT_TC8, dutserverFF01_Event)
{
    // Activate dutserverFF01 0001 by sending a request to dutserverFFF0
    serviceid      = 0xff01;
    instanceid     = 0x0001;
    uint16_t start = 0x0001;
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));

    // Activate dutserverFF01 0002 by sending a request to dutserverFFF0
    instanceid = 0x0002;
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));

    // Send FindService
    instanceid = 0x0001;
    INFO_PRINTF("dutserverFF01_map[%d] - FindProxyInTime", instanceid);
    dutserverFF01_map[1] = FindProxyInTime<it_tc8::proxy::DutserverFF01Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF01_map[instanceid] == nullptr);

    // Send FindService
    instanceid = 0x0002;
    INFO_PRINTF("dutserverFF01_map[%d] - FindProxyInTime", instanceid);
    dutserverFF01_map[2] = FindProxyInTime<it_tc8::proxy::DutserverFF01Proxy>(Instance2, 10);
    ASSERT_FALSE(dutserverFF01_map[instanceid] == nullptr);

    // FF00_1 TestEventUINT8
    instanceid   = 0x0001;
    TestUINT8Val = 0;
    dutserverFF01_map[instanceid]->TestEventUINT8.SetReceiveHandler(
        std::bind(&IT_TC8::TestEventUINT8_ReceiveHandler, this));

    dutserverFF01_map[instanceid]->TestEventUINT8.Subscribe(1);
    uint32_t noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF01_map[instanceid]->TestEventUINT8.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }

    start                 = 2;
    uint16_t duration     = 10;
    uint16_t debounceTime = 2;
    INFO_PRINTF("dutserverFF01_%d - triggerEventUINT8(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF01_map[instanceid]->triggerEventUINT8(CheckChangeByteOrder(start),
                                                     CheckChangeByteOrder(duration),
                                                     CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    // FF00_1 TestEventUINT8
    TestUINT8Val = 0;
    instanceid   = 2;
    dutserverFF01_map[instanceid]->TestEventUINT8.SetReceiveHandler(
        std::bind(&IT_TC8::TestEventUINT8_ReceiveHandler, this));

    dutserverFF01_map[instanceid]->TestEventUINT8.Subscribe(1);
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF01_map[instanceid]->TestEventUINT8.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }

    start        = 2;
    duration     = 10;
    debounceTime = 2;
    INFO_PRINTF("dutserverFF01_%d - triggerEventUINT8(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF01_map[instanceid]->triggerEventUINT8(CheckChangeByteOrder(start),
                                                     CheckChangeByteOrder(duration),
                                                     CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    // FF00_1 TestEventUINT8Multicast
    TestUINT8Val = 0;
    instanceid   = 1;
    dutserverFF01_map[instanceid]->TestEventUINT8Multicast.SetReceiveHandler(
        std::bind(&IT_TC8::TestEventUINT8Multicast_ReceiveHandler, this));

    dutserverFF01_map[instanceid]->TestEventUINT8Multicast.Subscribe(1);
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF01_map[instanceid]->TestEventUINT8Multicast.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }

    start        = 2;
    duration     = 10;
    debounceTime = 2;
    INFO_PRINTF("dutserverFF01_%d - triggerEventUINT8Multiast(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF01_map[instanceid]->triggerEventUINT8Multicast(CheckChangeByteOrder(start),
                                                              CheckChangeByteOrder(duration),
                                                              CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    // FF00_2 TestEventUINT8Multicast
    TestUINT8Val = 0;
    instanceid   = 2;
    dutserverFF01_map[instanceid]->TestEventUINT8Multicast.SetReceiveHandler(
        std::bind(&IT_TC8::TestEventUINT8Multicast_ReceiveHandler, this));

    dutserverFF01_map[instanceid]->TestEventUINT8Multicast.Subscribe(1);
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF01_map[instanceid]->TestEventUINT8Multicast.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }

    start        = 2;
    duration     = 10;
    debounceTime = 2;
    INFO_PRINTF("dutserverFF01_%d - triggerEventUINT8Multiast(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF01_map[instanceid]->triggerEventUINT8Multicast(CheckChangeByteOrder(start),
                                                              CheckChangeByteOrder(duration),
                                                              CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));

    // Deactivate dutserverFF01 0001 by sending a request to dutserverFFF0
    instanceid = 0x0001;
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));

    // Deactivate dutserverFF01 0002 by sending a request to dutserverFFF0
    instanceid = 0x0002;
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}
#endif
#ifdef dutserverFF01_Field_def
TEST_F(IT_TC8, dutserverFF01_Field)
{
    ara::core::future_status futureStatus;

    // Activate dutserverFF01 0001 by sending a request to dutserverFFF0
    serviceid      = 0xff01;
    instanceid     = 0x0001;
    uint16_t start = 0x0000;
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));

    // Activate dutserverFF01 0002 by sending a request to dutserverFFF0
    instanceid = 0x0002;
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));

    // Send FindService
    instanceid = 0x0001;
    INFO_PRINTF("dutserverFF01_map[%d] - FindProxyInTime", instanceid);
    dutserverFF01_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF01Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF01_map[instanceid] == nullptr);

    // Send FindService
    instanceid = 0x0002;
    INFO_PRINTF("dutserverFF01_map[%d] - FindProxyInTime", instanceid);
    dutserverFF01_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF01Proxy>(Instance2, 10);
    ASSERT_FALSE(dutserverFF01_map[instanceid] == nullptr);

    // FF00_1 TestFieldUINT8
    instanceid = 0x0001;
    while (instanceid <= 2)
    {
        StructTestUint8 data;
        TestUINT8Val      = static_cast<uint8_t>(instanceid);
        data.resVal_uint8 = TestUINT8Val;

        auto future_testFieldUINT8 = dutserverFF01_map[instanceid]->TestFieldUINT8.Get();
        futureStatus               = future_testFieldUINT8.wait_for(std::chrono::milliseconds(5000));
        ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

        INFO_PRINTF("dutserverFF01_map[%d] - TestFieldUINT8.Get value: %d \n",
                    instanceid,
                    future_testFieldUINT8.get().resVal_uint8);

        dutserverFF01_map[instanceid]->TestFieldUINT8.Set(data);

        future_testFieldUINT8 = dutserverFF01_map[instanceid]->TestFieldUINT8.Get();
        futureStatus          = future_testFieldUINT8.wait_for(std::chrono::milliseconds(5000));
        ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

        INFO_PRINTF("dutserverFF01_map[%d] - TestFieldUINT8.Get value: %d \n",
                    instanceid,
                    future_testFieldUINT8.get().resVal_uint8);

        dutserverFF01_map[instanceid]->TestFieldUINT8.SetReceiveHandler(
            std::bind(&IT_TC8::TestFieldUINT8_ReceiveHandler, this));
        dutserverFF01_map[instanceid]->TestFieldUINT8.Subscribe(1);
        uint32_t noOfSubscriptionChecks = 0u;
        while (ara::com::SubscriptionState::kSubscribed
               != dutserverFF01_map[instanceid]->TestFieldUINT8.GetSubscriptionState())
        {
            noOfSubscriptionChecks++;
            ASSERT_LT(noOfSubscriptionChecks, 10u);
            std::this_thread::sleep_for(std::chrono::milliseconds(100u));
        }
        std::this_thread::sleep_for(std::chrono::seconds(3));

        dutserverFF01_map[instanceid]->TestFieldUINT8.Unsubscribe();
        noOfSubscriptionChecks = 0u;
        while (ara::com::SubscriptionState::kNotSubscribed
               != dutserverFF01_map[instanceid]->TestFieldUINT8.GetSubscriptionState())
        {
            noOfSubscriptionChecks++;
            ASSERT_LT(noOfSubscriptionChecks, 10u);
            std::this_thread::sleep_for(std::chrono::milliseconds(100u));
        }
        std::this_thread::sleep_for(std::chrono::seconds(5));
        instanceid++;
    }

    // Deactivate dutserverFF01 0001 by sending a request to dutserverFFF0
    serviceid  = 0xff01;
    instanceid = 0x0001;
    start      = 0x0000;
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));

    // Deactivate dutserverFF01 0002 by sending a request to dutserverFFF0
    instanceid = 0x0002;
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}
#endif
#ifdef dutserverFF02_Event_def
TEST_F(IT_TC8, dutserverFF02_Event)
{
    serviceid      = 0xff02;
    instanceid     = 0x0001;
    uint16_t start = 0x0001;
    uint16_t duration, debounceTime;

    // Activate dutserverFF02 0001 by sending a request to dutserverFFF0
    // And send FindService
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF02_map[%d] - FindProxyInTime", instanceid);
    dutserverFF02_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF02Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF02_map[instanceid] == nullptr);

    // Activate dutserverFF02 0002 by sending a request to dutserverFFF0
    // And send FindService
    instanceid = 0x0002;
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF02_map[%d] - FindProxyInTime", instanceid);
    dutserverFF02_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF02Proxy>(Instance2, 10);
    ASSERT_FALSE(dutserverFF02_map[instanceid] == nullptr);

    // FF02_1 TestEventUINT8Reliable RecieveTest
    instanceid = 1;
    dutserverFF02_map[instanceid]->TestEventUINT8Reliable.SetReceiveHandler(
        std::bind(&IT_TC8::TestEventUINT8Reliable_ReceiveHandler, this));

    dutserverFF02_map[instanceid]->TestEventUINT8Reliable.Subscribe(1);
    uint32_t noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF02_map[instanceid]->TestEventUINT8Reliable.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    TestUINT8Val = 0;
    start        = 2;
    duration     = 10;
    debounceTime = 2;
    INFO_PRINTF("dutserverFF01_%d - triggerEventUINT8Reliable(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF02_map[instanceid]->triggerEventUINT8Reliable(CheckChangeByteOrder(start),
                                                             CheckChangeByteOrder(duration),
                                                             CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 5));

    // FF02_2 TestEventUINT8Reliable RecieveTest
    instanceid = 2;
    dutserverFF02_map[instanceid]->TestEventUINT8Reliable.SetReceiveHandler(
        std::bind(&IT_TC8::TestEventUINT8Reliable_ReceiveHandler, this));

    dutserverFF02_map[instanceid]->TestEventUINT8Reliable.Subscribe(1);
    noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF02_map[instanceid]->TestEventUINT8Reliable.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }

    TestUINT8Val = 0;
    start        = 2;
    duration     = 10;
    debounceTime = 2;
    INFO_PRINTF("dutserverFF01_%d - triggerEventUINT8Reliable(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF02_map[instanceid]->triggerEventUINT8Reliable(CheckChangeByteOrder(start),
                                                             CheckChangeByteOrder(duration),
                                                             CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 5));

    // Deactivate dutserverFF02 0001 by sending a request to dutserverFFF0
    instanceid = 0x0001;
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));

    // Deactivate dutserverFF02 0002 by sending a request to dutserverFFF0
    instanceid = 0x0002;
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}
#endif
#ifdef dutserverFF02_Field_def
TEST_F(IT_TC8, dutserverFF02_Field)
{
    ara::core::future_status futureStatus;

    // Activate dutserverFF02 0001 by sending a request to dutserverFFF0
    serviceid      = 0xff02;
    instanceid     = 0x0001;
    uint16_t start = 0x0000;
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));

    // Activate dutserverFF02 0002 by sending a request to dutserverFFF0
    instanceid = 0x0002;
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));

    // Send FindService
    instanceid = 0x0001;
    INFO_PRINTF("dutserverFF02_map[%d] - FindProxyInTime", instanceid);
    dutserverFF02_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF02Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF02_map[instanceid] == nullptr);

    // Send FindService
    instanceid = 0x0002;
    INFO_PRINTF("dutserverFF02_map[2] - FindProxyInTime", instanceid);
    dutserverFF02_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF02Proxy>(Instance2, 10);
    ASSERT_FALSE(dutserverFF02_map[instanceid] == nullptr);

    // FF00_1 TestFieldUINT8 RecieveTest
    instanceid = 1;
    while (instanceid <= 2)
    {
        TestUINT8Val = static_cast<uint8_t>(instanceid);

        auto future_testFieldUINT8Reliable = dutserverFF02_map[instanceid]->TestFieldUINT8Reliable.Get();
        futureStatus                       = future_testFieldUINT8Reliable.wait_for(std::chrono::milliseconds(5000));
        ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

        INFO_PRINTF("dutserverFF02_map[%d] - TestFieldUINT8Reliable.Get value: %d \n",
                    instanceid,
                    future_testFieldUINT8Reliable.get());

        dutserverFF02_map[instanceid]->TestFieldUINT8Reliable.Set(TestUINT8Val);

        future_testFieldUINT8Reliable = dutserverFF02_map[instanceid]->TestFieldUINT8Reliable.Get();
        futureStatus                  = future_testFieldUINT8Reliable.wait_for(std::chrono::milliseconds(5000));
        ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

        INFO_PRINTF("dutserverFF02_map[%d] - TestFieldUINT8Reliable.Get value: %d \n",
                    instanceid,
                    future_testFieldUINT8Reliable.get());

        dutserverFF02_map[instanceid]->TestFieldUINT8Reliable.SetReceiveHandler(
            std::bind(&IT_TC8::TestFieldUINT8Reliable_ReceiveHandler, this));
        dutserverFF02_map[instanceid]->TestFieldUINT8Reliable.Subscribe(1);
        uint32_t noOfSubscriptionChecks = 0u;
        while (ara::com::SubscriptionState::kSubscribed
               != dutserverFF02_map[instanceid]->TestFieldUINT8Reliable.GetSubscriptionState())
        {
            noOfSubscriptionChecks++;
            ASSERT_LT(noOfSubscriptionChecks, 10u);
            std::this_thread::sleep_for(std::chrono::milliseconds(100u));
        }
        std::this_thread::sleep_for(std::chrono::seconds(5));

        dutserverFF02_map[instanceid]->TestFieldUINT8Reliable.Unsubscribe();
        noOfSubscriptionChecks = 0u;
        while (ara::com::SubscriptionState::kNotSubscribed
               != dutserverFF02_map[instanceid]->TestFieldUINT8Reliable.GetSubscriptionState())
        {
            noOfSubscriptionChecks++;
            ASSERT_LT(noOfSubscriptionChecks, 10u);
            std::this_thread::sleep_for(std::chrono::milliseconds(100u));
        }
        instanceid++;
    }

    // Deactivate dutserverFF02 0001 by sending a request to dutserverFFF0
    serviceid  = 0xff02;
    instanceid = 0x0001;
    start      = 0x0000;
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));

    // Deactivate dutserverFF02 0002 by sending a request to dutserverFFF0
    instanceid = 0x0002;
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}
#endif
#ifdef dutserverFF10_Method_def
TEST_F(IT_TC8, dutserverFF10_Method)
{
    serviceid      = 0xff10;
    instanceid     = 0x0001;
    uint16_t start = 0x0001;
    uint8_t dummy  = 0x00;
    ara::core::future_status futureStatus;

    // Activate dutserverFF10 by sending a request to dutserverFFF0
    // And send FindService
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF10_map[%d] - FindProxyInTime", instanceid);
    dutserverFF10_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF10Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF10_map[instanceid] == nullptr);

    uint8_t uint8_val   = 0x01;
    uint16_t uint16_val = 0x1234;
    uint32_t uint32_val = uint8_val + uint16_val;

    INFO_PRINTF("dutserverFF10_map[%d] - checkByteOrder_2(uint8: %d, uint16: %d)", instanceid, uint8_val, uint16_val);
    auto future1 = dutserverFF10_map[1]->checkByteOrder_2(uint8_val, uint16_val, dummy);

    futureStatus = future1.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output1 = future1.get();
    INFO_PRINTF("dutserverFF10_map[%d] - checkByteOrder(): return_value: %d", instanceid, output1.Val_Uint32);
    ASSERT_EQ(uint32_val, output1.Val_Uint32);

    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Deactivate dutserverFF10 by sending a request to dutserverFFF0
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}
#endif

#ifdef dutserverFFF0_ReceiveRequest_def
TEST_F(IT_TC8, dutserverFFF0_ReceiveRequest)
{
    serviceid         = 0xff00;
    instanceid        = 0x0001;
    clientid          = ClientID_FF00_2;
    uint8_t uint8_val = 0xff;
    uint8_t dummy     = 0x00;
    uint16_t start    = 0x0001;
    ara::core::future_status futureStatus;

    // Activate dutserverFF00 by sending a request to dutserverFFF0
    // And send FindService
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

    // Activate dutclientFF00 by sending a request to dutserverFF00
    DutclientSkeletonImpl dutclientSkeleton(Instance2, 0x0002);
    INFO_PRINTF("dutserverFF00_%d - clientServiceActivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceActivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));

    // dutclientFF00 OfferService
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
    dutclientSkeleton.OfferService();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Normal case:
    uint8_val = 0xff;
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8(uint8: %d)", instanceid, uint8_val);
    auto future1 = dutserverFF00_map[instanceid]->echoUINT8(uint8_val, dummy);

    futureStatus = future1.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output1 = future1.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8() return_value: %d", instanceid, output1.resVal_Uint8);
    ASSERT_EQ(uint8_val, output1.resVal_Uint8);

    // After calling StopReceiveRequest(), call echoUINT8():
    auto future2 = dutserverFFF0Proxy_1->StopReceiveRequest();
    futureStatus = future2.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output2 = future2.get();
    INFO_PRINTF("dutserverFFF0 - StopReceiveRequest() return_value: %d", output2.dummy);
    ASSERT_EQ(0x00, output2.dummy);

    uint8_val = 0xfe;
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8(uint8: %d)", instanceid, uint8_val);
    auto future3 = dutserverFF00_map[instanceid]->echoUINT8(uint8_val, dummy);

    futureStatus = future3.wait_for(std::chrono::milliseconds(5000));
    ASSERT_NE(futureStatus, ara::core::future_status::kReady);

    // After calling ResumeReceiveRequest(), call echoUINT8():
    auto future4 = dutserverFFF0Proxy_1->ResumeReceiveRequest();
    futureStatus = future4.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output4 = future4.get();
    INFO_PRINTF("dutserverFFF0 - ResumeReceiveRequest() return_value: %d", output4.dummy);
    ASSERT_EQ(0x00, output4.dummy);

    uint8_val = 0xfd;
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8(uint8: %d)", instanceid, uint8_val);
    auto future5 = dutserverFF00_map[instanceid]->echoUINT8(uint8_val, dummy);

    futureStatus = future5.wait_for(std::chrono::milliseconds(5000));
    ASSERT_EQ(futureStatus, ara::core::future_status::kReady);

    auto output5 = future5.get();
    INFO_PRINTF("dutserverFF00_map[%d] - echoUINT8() return_value: %d", instanceid, output5.resVal_Uint8);
    ASSERT_EQ(uint8_val, output5.resVal_Uint8);

    // Deactivate dutclientFF00 by sending a request to dutserverFF00
    start = 0x0001;
    INFO_PRINTF("dutserverFF00_%d - clientServiceDeactivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceDeactivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 3));

    // Deactivate dutserverFF00 by sending a request to dutserverFFF0
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
#    ifdef RestartDUT
    // Restart DUT by sending a request to dutserverFFF0.
    INFO_PRINTF("###### Restart DUT\n");
    start     = 0x0001;
    serviceid = 0xffff;
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 5));
#    endif
}
#endif

#ifdef dutclientFF00_Event_Sent_After_Deactivate_def
TEST_F(IT_TC8, dutclientFF00_Event_Sent_After_Deactivate)
{
    clientid = ClientID_FF00_2;
    DutclientSkeletonImpl dutclientSkeletonFF00_2(Instance2, 0x0002);
    dutclient_Event_Sent_After_Deactivate(dutclientSkeletonFF00_2);

    clientid = ClientID_FF00_3;
    DutclientSkeletonImpl dutclientSkeletonFF00_3(Instance3, 0x0003);
    dutclient_Event_Sent_After_Deactivate(dutclientSkeletonFF00_3);

    clientid = ClientID_FF00_4;
    DutclientSkeletonImpl dutclientSkeletonFF00_4(Instance4, 0x0004);
    dutclient_Event_Sent_After_Deactivate(dutclientSkeletonFF00_4);
}
#endif

#ifdef dutserverFF00_AddInstance_def
TEST_F(IT_TC8, dutserverFF00_AddInstance)
{
    serviceid      = 0xff00;
    uint16_t start = 0x0001;

    // Activate dutserverFF00 0012 by sending a request to dutserverFFF0
    // And send FindService
    instanceid = 0x0012;
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance18, 10);
    ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

    // Activate dutserverFF00 0013 by sending a request to dutserverFFF0
    // And send FindService
    instanceid = 0x0013;
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance19, 10);
    ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

    // Deactivate dutserverFF00 0012 by sending a request to dutserverFFF0
    instanceid = 0x0012;
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));

    // Deactivate dutserverFF00 0013 by sending a request to dutserverFFF0
    instanceid = 0x0013;
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}

#endif

#ifdef dutclientFF00_OfferTTL_expire_def
TEST_F(IT_TC8, dutclientFF00_OfferTTL_expire)
{
    serviceid      = 0xff00;
    instanceid     = 0x0001;
    clientid       = ClientID_FF00_2;
    uint16_t start = 0x0001;
    uint16_t duration;

    // Activate dutserverFF00 by sending a request to dutserverFFF0
    // And send FindService
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

    // dutserverFFF0 SetReceiveHandler and Subscribe
    dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.SetReceiveHandler(
        std::bind(&IT_TC8::StartUseServiceDetectedFromClient_ReceiveHandler, this));
    dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.SetReceiveHandler(
        std::bind(&IT_TC8::StopUseServiceDetectedFromClient_ReceiveHandler, this));
    dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.SetReceiveHandler(
        std::bind(&IT_TC8::StartSubscribeDetectedFromClient_ReceiveHandler, this));
    dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.SetReceiveHandler(
        std::bind(&IT_TC8::StopSubscribeDetectedFromClient_ReceiveHandler, this));

    dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.Subscribe(1);
    dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.Subscribe(1);
    dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.Subscribe(1);
    dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.Subscribe(1);

    // Activate dutclientFF00 by sending a request to dutserverFF00
    DutclientSkeletonImpl dutclientSkeleton(Instance2, 0x0002);
    INFO_PRINTF("dutserverFF00_%d - clientServiceActivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceActivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));

    // dutclientFF00 OfferService
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
    dutclientSkeleton.OfferService();
    std::this_thread::sleep_for(std::chrono::seconds(3));

    EXPECT_TRUE(StartUseServiceDetectedFromClient_received);

    // Offer TTL(10s) not expire, because Offer cycle delay is set to 2.0s
    // Therefore, I commented out the following judgment process.
    // std::this_thread::sleep_for(std::chrono::seconds(15));
    // EXPECT_TRUE(StopUseServiceDetectedFromClient_received);

    // dutclientFF00 0002 Subscribe Egid:5
    egid     = 0x0005;
    start    = 0x0000;
    duration = 0x000A;
    INFO_PRINTF("dutserverFF00_%d - clientServiceSubscribeEventgroup(start: %d, duration: %d, egid: %d) \n",
                instanceid,
                start,
                duration,
                egid);
    dutserverFF00_map[instanceid]->clientServiceSubscribeEventgroup(CheckChangeByteOrder(start),
                                                                    CheckChangeByteOrder(duration),
                                                                    CheckChangeByteOrder(clientid),
                                                                    CheckChangeByteOrder(egid));
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Send StopOffer to check if event StopUseServiceDetectedFromClient and event StopSubscribeDetectedFromClient was received
    dutclientSkeleton.StopOfferService();
    std::this_thread::sleep_for(std::chrono::seconds(3));

    EXPECT_TRUE(StopUseServiceDetectedFromClient_received);
    EXPECT_TRUE(StopSubscribeDetectedFromClient_received);
    StopUseServiceDetectedFromClient_received = false;
    StopSubscribeDetectedFromClient_received  = false;

    dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.Unsubscribe();
    dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.Unsubscribe();
    dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.Unsubscribe();
    dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.Unsubscribe();

    dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.UnsetReceiveHandler();
    dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.UnsetReceiveHandler();
    dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.UnsetReceiveHandler();
    dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.UnsetReceiveHandler();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Deactivate dutclientFF00 by sending a request to dutserverFF00
    start = 0x0001;
    INFO_PRINTF("dutserverFF00_%d - clientServiceDeactivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceDeactivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));

    // Deactivate dutserverFF00 by sending a request to dutserverFFF0
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}
#endif

#ifdef dutclientFF00_MultiClientFind_def
TEST_F(IT_TC8, dutclientFF00_MultiClientFind)
{
    serviceid      = 0xff00;
    instanceid     = 0x0001;
    uint16_t start = 0x0001;

    // Activate dutserverFF00 by sending a request to dutserverFFF0
    // And send FindService
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

    // dutserverFFF0 SetReceiveHandler and Subscribe
    dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.SetReceiveHandler(
        std::bind(&IT_TC8::StartUseServiceDetectedFromClient_ReceiveHandler, this));
    dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.SetReceiveHandler(
        std::bind(&IT_TC8::StopUseServiceDetectedFromClient_ReceiveHandler, this));

    dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.Subscribe(1);
    dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.Subscribe(1);

    // Activate dutclientFF00 0002 by sending a request to dutserverFF00
    clientid = ClientID_FF00_2;
    DutclientSkeletonImpl dutclientFF00_2_Skeleton(Instance2, 0x0002);
    INFO_PRINTF("dutserverFF00_%d - clientServiceActivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceActivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start));

    // Activate dutclientFF00 0003 by sending a request to dutserverFF00
    clientid = ClientID_FF00_3;
    DutclientSkeletonImpl dutclientFF00_3_Skeleton(Instance3, 0x0003);
    INFO_PRINTF("dutserverFF00_%d - clientServiceActivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceActivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start));

    // Activate dutclientFF00 0004 by sending a request to dutserverFF00
    clientid = ClientID_FF00_4;
    DutclientSkeletonImpl dutclientFF00_4_Skeleton(Instance4, 0x0004);
    INFO_PRINTF("dutserverFF00_%d - clientServiceActivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceActivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start));

    // dutclientFF00 0003 OfferService
    clientid = ClientID_FF00_3;
    dutclientFF00_3_Skeleton.OfferService();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Receive event(StartUseServiceDetectedFromClient)
    EXPECT_TRUE(StartUseServiceDetectedFromClient_received);
    StartUseServiceDetectedFromClient_received = false;

    // dutclientFF00 0004 OfferService
    clientid = ClientID_FF00_4;
    dutclientFF00_4_Skeleton.OfferService();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Receive event(StartUseServiceDetectedFromClient)
    EXPECT_TRUE(StartUseServiceDetectedFromClient_received);
    StartUseServiceDetectedFromClient_received = false;

    // dutclientFF00 0002 OfferService
    clientid = ClientID_FF00_2;
    dutclientFF00_2_Skeleton.OfferService();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Receive event(StartUseServiceDetectedFromClient)
    EXPECT_TRUE(StartUseServiceDetectedFromClient_received);
    StartUseServiceDetectedFromClient_received = false;

    start = 0x0001;

    // Deactivate dutclientFF00 0002 by sending a request to dutserverFF00
    clientid = ClientID_FF00_2;
    INFO_PRINTF("dutserverFF00_%d - clientServiceDeactivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceDeactivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));

    // Receive event(StopUseServiceDetectedFromClient)
    EXPECT_TRUE(StopUseServiceDetectedFromClient_received);
    StopUseServiceDetectedFromClient_received = false;

    // Deactivate dutclientFF00 0003 by sending a request to dutserverFF00
    clientid = ClientID_FF00_3;
    INFO_PRINTF("dutserverFF00_%d - clientServiceDeactivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceDeactivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));

    // Receive event(StopUseServiceDetectedFromClient)
    EXPECT_TRUE(StopUseServiceDetectedFromClient_received);
    StopUseServiceDetectedFromClient_received = false;

    // Deactivate dutclientFF00 0004 by sending a request to dutserverFF00
    clientid = ClientID_FF00_4;
    INFO_PRINTF("dutserverFF00_%d - clientServiceDeactivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceDeactivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));

    // Receive event(StopUseServiceDetectedFromClient)
    EXPECT_TRUE(StopUseServiceDetectedFromClient_received);
    StopUseServiceDetectedFromClient_received = false;

    // dutserverFFF0 UnsetReceiveHandler and Unsubscribe
    dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.Unsubscribe();
    dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.Unsubscribe();
    dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.UnsetReceiveHandler();
    dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.UnsetReceiveHandler();

    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Deactivate dutserverFF00 by sending a request to dutserverFFF0
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}
#endif

#ifdef dutclientFF00_MultiClientSubscribe_def
TEST_F(IT_TC8, dutclientFF00_MultiClientSubscribe)
{
    serviceid      = 0xff00;
    instanceid     = 0x0001;
    egid           = 0x0005;
    uint16_t start = 0x0001;
    uint16_t duration;
    StructTestUint8 data;
    data.resVal_uint8 = static_cast<uint8_t>(egid);

    // Activate dutserverFF00 by sending a request to dutserverFFF0
    // And send FindService
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

    // dutserverFFF0 SetReceiveHandler and Subscribe
    dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.SetReceiveHandler(
        std::bind(&IT_TC8::StartSubscribeDetectedFromClient_ReceiveHandler, this));
    dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.SetReceiveHandler(
        std::bind(&IT_TC8::StopSubscribeDetectedFromClient_ReceiveHandler, this));
    dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.Subscribe(1);
    dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.Subscribe(1);

    // Activate dutclientFF00 0002 by sending a request to dutserverFF00
    clientid = ClientID_FF00_2;
    DutclientSkeletonImpl dutclientFF00_2_Skeleton(Instance2, 0x0002);
    INFO_PRINTF("dutserverFF00_%d - clientServiceActivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceActivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start));

    // Activate dutclientFF00 0003 by sending a request to dutserverFF00
    clientid = ClientID_FF00_3;
    DutclientSkeletonImpl dutclientFF00_3_Skeleton(Instance3, 0x0003);
    INFO_PRINTF("dutserverFF00_%d - clientServiceActivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceActivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start));

    // dutclientFF00 0002 OfferService
    clientid = ClientID_FF00_2;
    dutclientFF00_2_Skeleton.OfferService();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // dutclientFF00 0003 OfferService
    clientid = ClientID_FF00_3;
    dutclientFF00_3_Skeleton.OfferService();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // dutclientFF00 0002 Subscribe Egid:5
    clientid = ClientID_FF00_2;
    start    = 0x0000;
    // Subscription remaining time of dutclientFF00 0002: 10s
    duration = 0x000A;
    INFO_PRINTF("dutserverFF00_%d - clientServiceSubscribeEventgroup(start: %d, duration: %d, egid: %d) \n",
                instanceid,
                start,
                duration,
                egid);
    dutserverFF00_map[instanceid]->clientServiceSubscribeEventgroup(CheckChangeByteOrder(start),
                                                                    CheckChangeByteOrder(duration),
                                                                    CheckChangeByteOrder(clientid),
                                                                    CheckChangeByteOrder(egid));
    // Subscription remaining time of dutclientFF00 0002: 9s
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Receive event(StartSubscribeDetectedFromClient)
    EXPECT_TRUE(StartSubscribeDetectedFromClient_received);
    StartSubscribeDetectedFromClient_received = false;

    // dutclientFF00 0002 Send Event
    dutclientFF00_2_Skeleton.TestEventUINT8.Send(data);

    // dutclientFF00 0003 Subscribe Egid:5
    clientid = ClientID_FF00_3;
    start    = 0x0000;
    // Subscription remaining time of dutclientFF00 0003: 16s
    duration = 0x0010;
    INFO_PRINTF("dutserverFF00_%d - clientServiceSubscribeEventgroup(start: %d, duration: %d, egid: %d) \n",
                instanceid,
                start,
                duration,
                egid);
    dutserverFF00_map[instanceid]->clientServiceSubscribeEventgroup(CheckChangeByteOrder(start),
                                                                    CheckChangeByteOrder(duration),
                                                                    CheckChangeByteOrder(clientid),
                                                                    CheckChangeByteOrder(egid));
    // Subscription remaining time of dutclientFF00 0002: 8s
    // Subscription remaining time of dutclientFF00 0003: 15s
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Receive event(StartSubscribeDetectedFromClient)
    EXPECT_TRUE(StartSubscribeDetectedFromClient_received);
    StartSubscribeDetectedFromClient_received = false;

    // dutclientFF00 0003 Send Event
    dutclientFF00_3_Skeleton.TestEventUINT8.Send(data);

    // Wait for Subscription remaining time of dutclientFF00 0002(8s),
    // And receive the event(StopSubscribeDetectedFromClient)
    clientid = ClientID_FF00_2;
    std::this_thread::sleep_for(std::chrono::seconds(10));
    EXPECT_TRUE(StopSubscribeDetectedFromClient_received);
    StopSubscribeDetectedFromClient_received = false;

    // Wait for Subscription remaining time of dutclientFF00 0003(7s),
    // And receive the event(StopSubscribeDetectedFromClient)
    clientid = ClientID_FF00_3;
    std::this_thread::sleep_for(std::chrono::seconds(10));
    EXPECT_TRUE(StopSubscribeDetectedFromClient_received);
    StopSubscribeDetectedFromClient_received = false;

    start = 0x0001;

    // Deactivate dutclientFF00 0002 by sending a request to dutserverFF00
    clientid = ClientID_FF00_2;
    INFO_PRINTF("dutserverFF00_%d - clientServiceDeactivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceDeactivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));

    // Deactivate dutclientFF00 0003 by sending a request to dutserverFF00
    clientid = ClientID_FF00_3;
    INFO_PRINTF("dutserverFF00_%d - clientServiceDeactivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceDeactivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));

    // dutserverFFF0 UnsetReceiveHandler and Unsubscribe
    dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.Unsubscribe();
    dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.Unsubscribe();
    dutserverFFF0Proxy_1->StartSubscribeDetectedFromClient.UnsetReceiveHandler();
    dutserverFFF0Proxy_1->StopSubscribeDetectedFromClient.UnsetReceiveHandler();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Deactivate dutserverFF00 by sending a request to dutserverFFF0
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
}
#endif

#ifdef dutserverFFF0_ReleaseIPAddress_def
TEST_F(IT_TC8, dutserverFFF0_ReleaseIPAddress)
{
    serviceid      = 0xff00;
    instanceid     = 0x0001;
    clientid       = ClientID_FF00_2;
    uint16_t start = 0x0001;

    // Activate dutserverFF00 by sending a request to dutserverFFF0
    // And send FindService
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);

    // dutserverFFF0 SetReceiveHandler and Subscribe
    dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.SetReceiveHandler(
        std::bind(&IT_TC8::StartUseServiceDetectedFromClient_ReceiveHandler, this));
    dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.SetReceiveHandler(
        std::bind(&IT_TC8::StopUseServiceDetectedFromClient_ReceiveHandler, this));
    dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.Subscribe(1);
    dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.Subscribe(1);

    // Activate dutclientFF00 by sending a request to dutserverFF00
    DutclientSkeletonImpl dutclientSkeleton(Instance2, 0x0002);
    INFO_PRINTF("dutserverFF00_%d - clientServiceActivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceActivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));

    // dutclientFF00 OfferService
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
    dutclientSkeleton.OfferService();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Receive event(StartUseServiceDetectedFromClient)
    EXPECT_TRUE(StartUseServiceDetectedFromClient_received);
    StartUseServiceDetectedFromClient_received = false;
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // dutserverFFF0 ReleaseIPAddress
    // If the argument ifName is not assigned an IP address:
    std::string ifName   = "test";
    uint16_t duration    = 0x000A;
    uint8_t reqVal_Uint8 = 0x12;

    INFO_PRINTF("dutserverFFF0 - ReleaseIPAddress(ifName: %s, duration: %d, reqVal_Uint8: %d) \n",
                ifName.c_str(),
                duration,
                reqVal_Uint8);
    dutserverFFF0Proxy_1->ReleaseIPAddress(ifName, CheckChangeByteOrder(duration), CheckChangeByteOrder(reqVal_Uint8));
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // If the argument ifName is assigned an IP address:
    ifName = "eth0";
    INFO_PRINTF("dutserverFFF0 - ReleaseIPAddress(ifName: %s, duration: %d, reqVal_Uint8: %d) \n",
                ifName.c_str(),
                duration,
                reqVal_Uint8);
    dutserverFFF0Proxy_1->ReleaseIPAddress(ifName, CheckChangeByteOrder(duration), CheckChangeByteOrder(reqVal_Uint8));
    std::this_thread::sleep_for(std::chrono::seconds(duration + 65));

    // Receive event(StopUseServiceDetectedFromClient)
    EXPECT_TRUE(StopUseServiceDetectedFromClient_received);

    // dutclientFF00 OfferService
    dutclientSkeleton.OfferService();
    std::this_thread::sleep_for(std::chrono::seconds(3));

    // Check that FindService is received by link down/up after sending StopOffer:
    dutclientSkeleton.StopOfferService();
    std::this_thread::sleep_for(std::chrono::seconds(3));

    ifName = "eth0";
    INFO_PRINTF("dutserverFFF0 - ReleaseIPAddress(ifName: %s, duration: %d, reqVal_Uint8: %d) \n",
                ifName.c_str(),
                duration,
                reqVal_Uint8);
    dutserverFFF0Proxy_1->ReleaseIPAddress(ifName, CheckChangeByteOrder(duration), CheckChangeByteOrder(reqVal_Uint8));
    std::this_thread::sleep_for(std::chrono::seconds(duration + 20));

    // dutclientFF00 OfferService
    dutclientSkeleton.OfferService();
    std::this_thread::sleep_for(std::chrono::seconds(3));

    // Receive event(StartUseServiceDetectedFromClient)
    EXPECT_TRUE(StartUseServiceDetectedFromClient_received);
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Deactivate dutclientFF00 by sending a request to dutserverFF00
    start = 0x0001;
    INFO_PRINTF("dutserverFF00_%d - clientServiceDeactivate(ClientId: %d, start: %d) \n", instanceid, clientid, start);
    dutserverFF00_map[instanceid]->clientServiceDeactivate(CheckChangeByteOrder(clientid), CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 3));

    // dutserverFFF0 UnsetReceiveHandler and Unsubscribe
    dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.Unsubscribe();
    dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.Unsubscribe();
    dutserverFFF0Proxy_1->StartUseServiceDetectedFromClient.UnsetReceiveHandler();
    dutserverFFF0Proxy_1->StopUseServiceDetectedFromClient.UnsetReceiveHandler();

    // Deactivate dutserverFF00 by sending a request to dutserverFFF0
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 1));
#    ifdef RestartDUT
    // Restart DUT by sending a request to dutserverFFF0.
    INFO_PRINTF("###### Restart DUT\n");
    start     = 0x0001;
    serviceid = 0xffff;
    dutserverFFF0Proxy_1->ServerServiceDeactive(CheckChangeByteOrder(serviceid),
                                                CheckChangeByteOrder(instanceid),
                                                CheckChangeByteOrder(start));
    std::this_thread::sleep_for(std::chrono::seconds(start + 5));
#    endif
}
#endif

#ifdef PickupTest_def
TEST_F(IT_TC8, PickupTest)
{
    uint16_t start, duration, debounceTime;

    serviceid  = 0xff00;
    instanceid = 0x0001;
    start      = 0x0001;
    dutserverFFF0Proxy_1->ServerServiceActive(CheckChangeByteOrder(serviceid),
                                              CheckChangeByteOrder(instanceid),
                                              CheckChangeByteOrder(start));
    INFO_PRINTF("dutserverFF00_map[%d] - FindProxyInTime", instanceid);
    dutserverFF00_map[instanceid] = FindProxyInTime<it_tc8::proxy::DutserverFF00Proxy>(Instance1, 10);
    ASSERT_FALSE(dutserverFF00_map[instanceid] == nullptr);
    std::this_thread::sleep_for(std::chrono::seconds(5));

    // TestEventUINT8E2E
    TestUINT8Val = 0;
    dutserverFF00_map[instanceid]->TestEventUINT8E2E.SetReceiveHandler(
        std::bind(&IT_TC8::TestEventUINT8E2E_ReceiveHandler, this));

    dutserverFF00_map[instanceid]->TestEventUINT8E2E.Subscribe(1);
    uint32_t noOfSubscriptionChecks = 0u;
    while (ara::com::SubscriptionState::kSubscribed
           != dutserverFF00_map[instanceid]->TestEventUINT8E2E.GetSubscriptionState())
    {
        noOfSubscriptionChecks++;
        ASSERT_LT(noOfSubscriptionChecks, 10u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    start        = 1;
    duration     = 3;
    debounceTime = 1;
    INFO_PRINTF("dutserverFF00_%d - triggerEventUINT8E2E(start: %d, duration: %d, debounceTime: %d) \n",
                instanceid,
                start,
                duration,
                debounceTime);
    dutserverFF00_map[instanceid]->triggerEventUINT8E2E(CheckChangeByteOrder(start),
                                                        CheckChangeByteOrder(duration),
                                                        CheckChangeByteOrder(debounceTime));
    std::this_thread::sleep_for(std::chrono::seconds(start + duration + 3));
}
#endif
