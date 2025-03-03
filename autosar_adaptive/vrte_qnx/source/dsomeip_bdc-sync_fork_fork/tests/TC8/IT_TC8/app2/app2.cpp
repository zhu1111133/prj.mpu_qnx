
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/core/initialization.h"
#include "ara/runtime.h" // TODO is this the correct include path ??
#include "com/bosch/vrte/com/it/tc8/dutclient_proxy.h"
#include "com/bosch/vrte/com/it/tc8/dutserverff00_skeleton.h"
#include "com/bosch/vrte/com/it/tc8/dutserverff01_skeleton.h"
#include "com/bosch/vrte/com/it/tc8/dutserverff02_skeleton.h"
#include "com/bosch/vrte/com/it/tc8/dutserverff10_skeleton.h"
#include "com/bosch/vrte/com/it/tc8/dutserverfff0_skeleton.h"
#include "invalidconfigerrordomain_error_domain.hpp"
#include "utils.h"

#include <chrono>
#include <map>
#include <memory>
#include <thread>

#include <queue>

#define MQ_APP_NAME "IT_TC8_app2" /* unique identifier */
//#define ByteOrder
#define ClientID_FF00_2 0x0b00
#define ClientID_FF00_3 0x0b01
#define ClientID_FF00_4 0x0b02
#define ServiceID_FF00 0xff00
#define InstanceID_0002 0x0002
#define InstanceID_0003 0x0003
#define InstanceID_0004 0x0004
#define EG1001_TTL 0x000f

namespace it_tc8 = com::bosch::vrte::com::it::tc8;

enum class ClientController
{
    Activate,
    Deactivate,
    Subscribe,
    Method,
    FieldGet,
    FieldSet,
};
struct ClientControllerSetting
{
    uint16_t start;
    uint16_t duration;
    uint16_t egid;
    uint16_t timeout;
    uint8_t val_uint8;
};

enum class ServerActive
{
    Deactivating,
    Deactivate,
    Activating,
    Activate,
};

struct ServerActiveSetting
{
    ServerActive active;
    uint16_t start;
};

struct ServerSendData
{
    uint16_t clientId     = 0;
    uint16_t serviceId    = 0;
    uint16_t instanceId   = 0;
    uint16_t eventgroupId = 0;
    uint16_t methodId     = 0;
};

#ifdef ByteOrder
template<typename ValueType>
ValueType CheckChangeByteOrder(ValueType value, size_t size)
{
    uint64_t res_value = 0;
    uint64_t check_tmp = 0xff;

    uint64_t bit_size = size * 8;
    for (uint64_t i = 0; i < bit_size; i += 8)
    {
        uint64_t tmp = check_tmp << i;
        tmp          = (tmp & value) >> i;
        res_value    = res_value + (tmp << (bit_size - i - 8));
    }
    value = (ValueType)res_value;
    return value;
}
#else
template<typename ValueType>
ValueType CheckChangeByteOrder(ValueType value, size_t)
{
    return value;
}
#endif

using skeleton_key = std::tuple<uint16_t, uint16_t>;
using proxy_key    = std::tuple<uint16_t, ClientController>;
namespace
{
ara::com::InstanceIdentifier Instance1("1");
ara::com::InstanceIdentifier Instance2("2");
ara::com::InstanceIdentifier Instance3("3");
ara::com::InstanceIdentifier Instance4("4");
ara::com::InstanceIdentifier Instance18("18");
ara::com::InstanceIdentifier Instance19("19");
std::map<skeleton_key, ServerActiveSetting> serverActiveSettingMap;
std::map<uint16_t, ServerSendData> serverSendDataMap;
std::map<proxy_key, ClientControllerSetting> clientControllerSettingMap;
std::queue<ServerSendData> event_que;

uint32_t g_rx_killswitch                   = 0;
bool release_ipaddress_flag                = false;
bool stop_receiving_requests_flag          = false;
bool is_client_ff00_2_subscribed_to_egid_2 = false;
bool is_client_ff00_2_subscribed_to_egid_5 = false;
bool is_client_ff00_2_subscribed_to_egid_6 = false;
} // namespace

class DutserverFF10SkeletonImpl : public it_tc8::skeleton::DutserverFF10Skeleton
{
public:
    DutserverFF10SkeletonImpl(const ara::com::InstanceIdentifier& f_instance, uint16_t _instanceid)
        : it_tc8::skeleton::DutserverFF10Skeleton(f_instance, ara::com::MethodCallProcessingMode::kEventSingleThread)
    {
        instanceid = _instanceid;
    }

    void init(uint16_t start)
    {
        std::this_thread::sleep_for(std::chrono::seconds(start));
        INFO_PRINTF("#### dutserverFF10_%d-OfferService \n", instanceid);
        this->OfferService();
    }

    void deinit(uint16_t start)
    {
        std::this_thread::sleep_for(std::chrono::seconds(start));
        INFO_PRINTF("#### dutserverFF10_%d-StopOfferService \n", instanceid);
        this->StopOfferService();
    }

    ara::core::Future<it_tc8::OutputcheckByteOrder_2> checkByteOrder_2(uint8_t Val_Uint8,
                                                                       uint16_t Val_Uint16,
                                                                       uint8_t) override
    {
        INFO_PRINTF("#### dutserverFF10_%d checkByteOrder_2(Uint8: %d, Uint16: %d) \n",
                    instanceid,
                    Val_Uint8,
                    Val_Uint16);
        it_tc8::OutputcheckByteOrder_2 output;
        output.Val_Uint32 = static_cast<uint32_t>(Val_Uint8) + static_cast<uint32_t>(Val_Uint16);

        ara::core::Promise<it_tc8::OutputcheckByteOrder_2> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }
    uint16_t instanceid;
};

class DutserverFF00SkeletonImpl : public it_tc8::skeleton::DutserverFF00Skeleton
{
public:
    ~DutserverFF00SkeletonImpl()
    {
    }

    DutserverFF00SkeletonImpl(const ara::com::InstanceIdentifier& f_instance, uint16_t _instanceid)
        : it_tc8::skeleton::DutserverFF00Skeleton(f_instance, ara::com::MethodCallProcessingMode::kEventSingleThread)
    {
        instanceid                      = _instanceid;
        TestFieldUINT8_val.resVal_uint8 = 0;
        TestFieldUINT8_val.dummy        = 0;
    }

    void init(uint16_t start)
    {
        std::this_thread::sleep_for(std::chrono::seconds(start));
        this->InterfaceVersion.RegisterGetHandler([&]() {
            INFO_PRINTF("#### dutserverFF00_%d InterfaceVersion.RegisterGetHandler() return_value: %d \n",
                        instanceid,
                        InterfaceVersion_val);
            ara::core::Promise<uint8_t> promise;
            promise.set_value(InterfaceVersion_val);
            return promise.get_future();
        });

        this->TestFieldUINT8.RegisterGetHandler([&]() {
            INFO_PRINTF("#### dutserverFF00_%d TestFieldUINT8.RegisterGetHandler() return_value: %d \n",
                        instanceid,
                        TestFieldUINT8_val.resVal_uint8);
            ara::core::Promise<StructTestUint8> promise;
            promise.set_value(TestFieldUINT8_val);
            return promise.get_future();
        });
        this->TestFieldUINT8.RegisterSetHandler([&](const StructTestUint8& val) {
            INFO_PRINTF("#### dutserverFF00_%d TestFieldUINT8.RegisterSetHandler(value: %d ) \n",
                        instanceid,
                        val.resVal_uint8);
            ara::core::Promise<StructTestUint8> promise;
            TestFieldUINT8_val = val;
            promise.set_value(std::move(val));
            return promise.get_future();
        });

        this->TestFieldUINT8Array.RegisterGetHandler([&]() {
            ara::core::String log_buffer
                = "#### dutserverFF00_1 TestFieldUINT8Array.RegisterGetHandler() return_value: ";
            char log_tmp_buffer[10];
            for (auto b : TestFieldUINT8Array_val)
            {
                sprintf(log_tmp_buffer, "0x%02X ", b);
                log_buffer += log_tmp_buffer;
            }
            INFO_PRINTF(log_buffer.c_str());
            ara::core::Promise<Uint8Array> promise;
            promise.set_value(TestFieldUINT8Array_val);
            return promise.get_future();
        });
        this->TestFieldUINT8Array.RegisterSetHandler([&](const Uint8Array& val) {
            ara::core::String log_buffer = "#### dutserverFF00_%d TestFieldUINT8Array.RegisterSetHandler(value: %d ";
            char log_tmp_buffer[10];
            for (auto b : val)
            {
                sprintf(log_tmp_buffer, "0x%02X ", b);
                log_buffer += log_tmp_buffer;
            }
            INFO_PRINTF(log_buffer.c_str());
            ara::core::Promise<Uint8Array> promise;
            TestFieldUINT8Array_val = val;
            promise.set_value(std::move(val));
            return promise.get_future();
        });

        this->TestFieldUINT8Reliable.RegisterGetHandler([&]() {
            INFO_PRINTF("#### dutserverFF00_%d TestFieldUINT8Reliable.RegisterGetHandler() return_value: %d \n",
                        instanceid,
                        TestFieldUINT8Reliable_val);
            ara::core::Promise<std::uint8_t> promise;
            promise.set_value(TestFieldUINT8Reliable_val);
            return promise.get_future();
        });
        this->TestFieldUINT8Reliable.RegisterSetHandler([&](const uint8_t& val) {
            INFO_PRINTF("#### dutserverFF00_%d TestFieldUINT8Reliable.RegisterSetHandler(value: %d) \n",
                        instanceid,
                        val);
            ara::core::Promise<std::uint8_t> promise;
            TestFieldUINT8Reliable_val = val;
            promise.set_value(std::move(val));
            return promise.get_future();
        });
        this->InterfaceVersion.Update(InterfaceVersion_val);
        this->TestFieldUINT8.Update(TestFieldUINT8_val);
        this->TestFieldUINT8Array.Update(TestFieldUINT8Array_val);
        this->TestFieldUINT8Reliable.Update(TestFieldUINT8Reliable_val);
        INFO_PRINTF("#### dutserverFF00_%d-OfferService \n", instanceid);
        this->OfferService();
    }

    void deinit(uint16_t start)
    {
        std::this_thread::sleep_for(std::chrono::seconds(start));
        INFO_PRINTF("#### dutserverFF00_%d-StopOfferService \n", instanceid);
        this->StopOfferService();
    }

    template<typename eventType>
    void waitForEventSubscription(eventType& event, ServerSendData data, size_t secondsToWait = 1u)
    {
        size_t checkCount = 0u;
        size_t maxCount   = secondsToWait * 10u;

        while (checkCount < maxCount)
        {
            if (ara::com::SubscriptionState::kSubscribed == event.GetSubscriptionState())
            {
                INFO_PRINTF("#### GetSubscriptionState: kSubscribed\n");
                // Set send data for StartSubscribeDetectedFromClient(0x9002)
                if (serverSendDataMap.find(0x9002) == serverSendDataMap.end())
                {
                    serverSendDataMap[0x9002] = data;
                }
                break;
            }
            checkCount++;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    template<typename eventType, typename subscriptionState>
    void waitForEventUnsubscription(eventType& event,
                                    subscriptionState state,
                                    ServerSendData data,
                                    size_t secondsToWait = 1u)
    {
        size_t checkCount = 0u;
        size_t maxCount   = secondsToWait * 10u;
        while (checkCount < maxCount)
        {
            if (state == event.GetSubscriptionState())
            {
                INFO_PRINTF("#### GetSubscriptionState: %d\n", static_cast<uint32_t>(state));
                // Set send data for StopSubscribeDetectedFromClient(0x9003)
                if (serverSendDataMap.find(0x9003) == serverSendDataMap.end())
                {
                    serverSendDataMap[0x9003] = data;
                }
                break;
            }
            checkCount++;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    // If Deactivate() is executed, DUT Client will execute Unsubscribe
    template<typename eventType>
    void eventUnsubscription(eventType& event, ServerSendData data, uint16_t egid)
    {
        if (ara::com::SubscriptionState::kNotSubscribed != event.GetSubscriptionState())
        {
            // Set eventgroupid for sending data
            data.eventgroupId = egid;
            event.Unsubscribe();
            INFO_PRINTF("#### dutclientFF00_%d eventgroupid %d: Unsubscribe", data.instanceId, data.eventgroupId);
            waitForEventUnsubscription(event, ara::com::SubscriptionState::kNotSubscribed, data);
        }
    }

    // Check the SubscriptionState when the Offer TTL expires
    template<typename eventType>
    void checkEventSubscriptionPending(bool& flag, eventType& event, ServerSendData data, uint16_t egid)
    {
        if (flag == true)
        {
            // Set eventgroupid for sending data
            data.eventgroupId = egid;
            INFO_PRINTF("#### dutclientFF00_%d eventgroupid %d: check the SubscriptionState",
                        data.instanceId,
                        data.eventgroupId);
            waitForEventUnsubscription(event, ara::com::SubscriptionState::kSubscriptionPending, data);
            flag = false;
        }
    }

    void serviceAvailabilityCallback_FF00_2(
        ara::com::ServiceHandleContainer<it_tc8::proxy::DutclientProxy::HandleType> handles,
        ara::com::FindServiceHandle,
        ara::com::InstanceIdentifier instanceId,
        std::shared_ptr<it_tc8::proxy::DutclientProxy>& m_proxy)
    {
        ServerSendData data;
        data.clientId   = ClientID_FF00_2;
        data.serviceId  = ServiceID_FF00;
        data.instanceId = InstanceID_0002;

        for (auto it : handles)
        {
            INFO_PRINTF("#### serviceAvailabilityCallback_FF00_2 Instance: %d is available\n", it.GetInstanceId());
        }
        std::lock_guard<std::mutex> lock(m_proxy_mutex);

        if (handles.empty())
        {
            // eth0 down
            if (release_ipaddress_flag == true)
            {
                INFO_PRINTF("#### serviceAvailabilityCallback_FF00_2 link down\n");
                // Set send data for StopUseServiceDetectedFromClient(0x9005)
                if (serverSendDataMap.find(0x9005) == serverSendDataMap.end())
                {
                    serverSendDataMap[0x9005] = data;
                }
            }
            // Receive StopOfferService or Offer TTL is expire
            else if (m_proxy != nullptr)
            {
                INFO_PRINTF("#### Receive StopOfferService or Offer TTL is expire, instanceId: %s\n",
                            instanceId.ToString().data());

                // If is_client_ff00_2_subscribed_to_egid_xx is true, check the subscription state.
                checkEventSubscriptionPending(is_client_ff00_2_subscribed_to_egid_2,
                                              m_proxy->TestEventUINT8Reliable,
                                              data,
                                              0x0002);
                checkEventSubscriptionPending(is_client_ff00_2_subscribed_to_egid_5,
                                              m_proxy->TestEventUINT8,
                                              data,
                                              0x0005);
                checkEventSubscriptionPending(is_client_ff00_2_subscribed_to_egid_6,
                                              m_proxy->TestEventUINT8Multicast,
                                              data,
                                              0x0006);
                m_proxy.reset();
                m_proxy = nullptr;

                // Set send data for StopUseServiceDetectedFromClient(0x9005)
                if (serverSendDataMap.find(0x9005) == serverSendDataMap.end())
                {
                    serverSendDataMap[0x9005] = data;
                }
            }
        }
        else
        {
            if (m_proxy == nullptr)
            {
                for (auto it : handles)
                {
                    // Search for Service instance Id. If found, create proxy Object accordingly.
                    if (instanceId == it.GetInstanceId())
                    {
                        m_proxy = std::make_shared<it_tc8::proxy::DutclientProxy>(it);
                        INFO_PRINTF("#### Created proxy from handle with instance: %s\n", instanceId.ToString().data());

                        // Set send data for StartUseServiceDetectedFromClient(0x9004)
                        if (serverSendDataMap.find(0x9004) == serverSendDataMap.end())
                        {
                            serverSendDataMap[0x9004] = data;
                        }
                    }
                }
            }
        }
    }

    void serviceAvailabilityCallback_FF00_3(
        ara::com::ServiceHandleContainer<it_tc8::proxy::DutclientProxy::HandleType> handles,
        ara::com::FindServiceHandle,
        ara::com::InstanceIdentifier instanceId,
        std::shared_ptr<it_tc8::proxy::DutclientProxy>& m_proxy)
    {
        ServerSendData data;
        data.clientId   = ClientID_FF00_3;
        data.serviceId  = ServiceID_FF00;
        data.instanceId = InstanceID_0003;

        for (auto it : handles)
        {
            INFO_PRINTF("#### serviceAvailabilityCallback_FF00_3 Instance: %d is available\n", it.GetInstanceId());
        }
        std::lock_guard<std::mutex> lock(m_proxy_mutex);

        if (handles.empty())
        {
            // eth0 down
            if (release_ipaddress_flag == true)
            {
                INFO_PRINTF("#### serviceAvailabilityCallback_FF00_3 link down\n");
                // Set send data for StopUseServiceDetectedFromClient(0x9005)
                if (serverSendDataMap.find(0x9005) == serverSendDataMap.end())
                {
                    serverSendDataMap[0x9005] = data;
                }
            }
            // Receive StopOfferService or Offer TTL is expire
            else if (m_proxy != nullptr)
            {
                m_proxy.reset();
                m_proxy = nullptr;
                INFO_PRINTF("#### Receive StopOfferService or Offer TTL is expire, instanceId: %s\n",
                            instanceId.ToString().data());

                // Set send data for StopUseServiceDetectedFromClient(0x9005)
                if (serverSendDataMap.find(0x9005) == serverSendDataMap.end())
                {
                    serverSendDataMap[0x9005] = data;
                }
            }
        }
        else
        {
            if (m_proxy == nullptr)
            {
                for (auto it : handles)
                {
                    // Search for Service instance Id. If found, create proxy Object accordingly.
                    if (instanceId == it.GetInstanceId())
                    {
                        m_proxy = std::make_shared<it_tc8::proxy::DutclientProxy>(it);
                        INFO_PRINTF("#### Created proxy from handle with instance: %s\n", instanceId.ToString().data());

                        // Set send data for StartUseServiceDetectedFromClient(0x9004)
                        if (serverSendDataMap.find(0x9004) == serverSendDataMap.end())
                        {
                            serverSendDataMap[0x9004] = data;
                        }
                    }
                }
            }
        }
    }

    void serviceAvailabilityCallback_FF00_4(
        ara::com::ServiceHandleContainer<it_tc8::proxy::DutclientProxy::HandleType> handles,
        ara::com::FindServiceHandle,
        ara::com::InstanceIdentifier instanceId,
        std::shared_ptr<it_tc8::proxy::DutclientProxy>& m_proxy)
    {
        ServerSendData data;
        data.clientId   = ClientID_FF00_4;
        data.serviceId  = ServiceID_FF00;
        data.instanceId = InstanceID_0004;

        for (auto it : handles)
        {
            INFO_PRINTF("#### serviceAvailabilityCallback_FF00_4 Instance: %d is available\n", it.GetInstanceId());
        }
        std::lock_guard<std::mutex> lock(m_proxy_mutex);

        if (handles.empty())
        {
            // eth0 down
            if (release_ipaddress_flag == true)
            {
                INFO_PRINTF("#### serviceAvailabilityCallback_FF00_4 link down\n");
                // Set send data for StopUseServiceDetectedFromClient(0x9005)
                if (serverSendDataMap.find(0x9005) == serverSendDataMap.end())
                {
                    serverSendDataMap[0x9005] = data;
                }
            }
            // Receive StopOfferService or Offer TTL is expire
            else if (m_proxy != nullptr)
            {
                m_proxy.reset();
                m_proxy = nullptr;
                INFO_PRINTF("#### Receive StopOfferService or Offer TTL is expire, instanceId: %s\n",
                            instanceId.ToString().data());

                // Set send data for StopUseServiceDetectedFromClient(0x9005)
                if (serverSendDataMap.find(0x9005) == serverSendDataMap.end())
                {
                    serverSendDataMap[0x9005] = data;
                }
            }
        }
        else
        {
            if (m_proxy == nullptr)
            {
                for (auto it : handles)
                {
                    // Search for Service instance Id. If found, create proxy Object accordingly.
                    if (instanceId == it.GetInstanceId())
                    {
                        m_proxy = std::make_shared<it_tc8::proxy::DutclientProxy>(it);
                        INFO_PRINTF("#### Created proxy from handle with instance: %s\n", instanceId.ToString().data());

                        // Set send data for StartUseServiceDetectedFromClient(0x9004)
                        if (serverSendDataMap.find(0x9004) == serverSendDataMap.end())
                        {
                            serverSendDataMap[0x9004] = data;
                        }
                    }
                }
            }
        }
    }

    void dutclientActivateThread()
    {
        while (0 == g_rx_killswitch)
        {
            auto key = proxy_key(ClientID_FF00_2, ClientController::Activate);
            if (clientControllerSettingMap.find(key) != clientControllerSettingMap.end())
            {
                std::this_thread::sleep_for(std::chrono::seconds(clientControllerSettingMap[key].start));
                if (dutclientProxyFF00_2 == nullptr)
                {
                    INFO_PRINTF("#### dutclientProxyFF00_2 clientServiceActivate");
                    // dutclientProxyFF00_2
                    auto serviceHandlesResult = it_tc8::proxy::DutclientProxy::StartFindService(
                        [=](ara::com::ServiceHandleContainer<it_tc8::proxy::DutclientProxy::HandleType> handles,
                            ara::com::FindServiceHandle handle) {
                            serviceAvailabilityCallback_FF00_2(std::move(handles),
                                                               handle,
                                                               Instance2,
                                                               dutclientProxyFF00_2);
                        },
                        Instance2);

                    if (!serviceHandlesResult.HasValue())
                    {
                        INFO_PRINTF("#### Find proxy error (dutclientProxyFF00_2)%s\n", serviceHandlesResult.Error());
                    }
                    else
                    {
                        m_handleFF00_2 = serviceHandlesResult.Value();
                    }
                }
                clientControllerSettingMap.erase(key);
            }
            key = proxy_key(ClientID_FF00_3, ClientController::Activate);
            if (clientControllerSettingMap.find(key) != clientControllerSettingMap.end())
            {
                std::this_thread::sleep_for(std::chrono::seconds(clientControllerSettingMap[key].start));
                if (dutclientProxyFF00_3 == nullptr)
                {
                    INFO_PRINTF("#### dutclientProxyFF00_3 clientServiceActivate");
                    // dutclientProxyFF00_3
                    auto serviceHandlesResult = it_tc8::proxy::DutclientProxy::StartFindService(
                        [=](ara::com::ServiceHandleContainer<it_tc8::proxy::DutclientProxy::HandleType> handles,
                            ara::com::FindServiceHandle handle) {
                            serviceAvailabilityCallback_FF00_3(std::move(handles),
                                                               handle,
                                                               Instance3,
                                                               dutclientProxyFF00_3);
                        },
                        Instance3);

                    if (!serviceHandlesResult.HasValue())
                    {
                        INFO_PRINTF("#### Find proxy error (dutclientProxyFF00_3) %s\n", serviceHandlesResult.Error());
                    }
                    else
                    {
                        m_handleFF00_3 = serviceHandlesResult.Value();
                    }
                }
                clientControllerSettingMap.erase(key);
            }
            key = proxy_key(ClientID_FF00_4, ClientController::Activate);
            if (clientControllerSettingMap.find(key) != clientControllerSettingMap.end())
            {
                std::this_thread::sleep_for(std::chrono::seconds(clientControllerSettingMap[key].start));
                if (dutclientProxyFF00_4 == nullptr)
                {
                    INFO_PRINTF("#### dutclientProxyFF00_4 clientServiceActivate");
                    // dutclientProxyFF00_4
                    auto serviceHandlesResult = it_tc8::proxy::DutclientProxy::StartFindService(
                        [=](ara::com::ServiceHandleContainer<it_tc8::proxy::DutclientProxy::HandleType> handles,
                            ara::com::FindServiceHandle handle) {
                            serviceAvailabilityCallback_FF00_4(std::move(handles),
                                                               handle,
                                                               Instance4,
                                                               dutclientProxyFF00_4);
                        },
                        Instance4);

                    if (!serviceHandlesResult.HasValue())
                    {
                        INFO_PRINTF("#### Find proxy error (dutclientProxyFF00_4) %s\n", serviceHandlesResult.Error());
                    }
                    else
                    {
                        m_handleFF00_4 = serviceHandlesResult.Value();
                    }
                }
                clientControllerSettingMap.erase(key);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void dutclientDeactivateThread()
    {
        ServerSendData data;
        data.serviceId = ServiceID_FF00;

        while (0 == g_rx_killswitch)
        {
            auto key = proxy_key(ClientID_FF00_2, ClientController::Deactivate);
            if (clientControllerSettingMap.find(key) != clientControllerSettingMap.end())
            {
                std::this_thread::sleep_for(std::chrono::seconds(clientControllerSettingMap[key].start));
                if (dutclientProxyFF00_2 != nullptr)
                {
                    INFO_PRINTF("#### dutclientProxyFF00_2 clientServiceDeactivate");
                    it_tc8::proxy::DutclientProxy::StopFindService(m_handleFF00_2);

                    // Set some data
                    data.clientId   = ClientID_FF00_2;
                    data.instanceId = InstanceID_0002;

                    // Unsubscribe Event
                    eventUnsubscription(dutclientProxyFF00_2->TestEventUINT8Reliable, data, 0x0002);
                    eventUnsubscription(dutclientProxyFF00_2->TestEventUINT8, data, 0x0005);
                    eventUnsubscription(dutclientProxyFF00_2->TestEventUINT8Multicast, data, 0x0006);

                    // init proxy
                    dutclientProxyFF00_2 = nullptr;

                    // Set send data for StopUseServiceDetectedFromClient(0x9005)
                    if (serverSendDataMap.find(0x9005) == serverSendDataMap.end())
                    {
                        serverSendDataMap[0x9005] = data;
                    }
                }
                clientControllerSettingMap.erase(key);
            }
            key = proxy_key(ClientID_FF00_3, ClientController::Deactivate);
            if (clientControllerSettingMap.find(key) != clientControllerSettingMap.end())
            {
                std::this_thread::sleep_for(std::chrono::seconds(clientControllerSettingMap[key].start));
                if (dutclientProxyFF00_3 != nullptr)
                {
                    INFO_PRINTF("#### dutclientProxyFF00_3 clientServiceDeactivate");
                    it_tc8::proxy::DutclientProxy::StopFindService(m_handleFF00_3);

                    // Set some data
                    data.clientId   = ClientID_FF00_3;
                    data.instanceId = InstanceID_0003;

                    // Unsubscribe Event
                    eventUnsubscription(dutclientProxyFF00_3->TestEventUINT8Reliable, data, 0x0002);
                    eventUnsubscription(dutclientProxyFF00_3->TestEventUINT8, data, 0x0005);
                    eventUnsubscription(dutclientProxyFF00_3->TestEventUINT8Multicast, data, 0x0006);

                    // init proxy
                    dutclientProxyFF00_3 = nullptr;

                    // Set send data for StopUseServiceDetectedFromClient(0x9005)
                    if (serverSendDataMap.find(0x9005) == serverSendDataMap.end())
                    {
                        serverSendDataMap[0x9005] = data;
                    }
                }
                clientControllerSettingMap.erase(key);
            }
            key = proxy_key(ClientID_FF00_4, ClientController::Deactivate);
            if (clientControllerSettingMap.find(key) != clientControllerSettingMap.end())
            {
                std::this_thread::sleep_for(std::chrono::seconds(clientControllerSettingMap[key].start));
                if (dutclientProxyFF00_4 != nullptr)
                {
                    INFO_PRINTF("#### dutclientProxyFF00_4 clientServiceDeactivate");
                    it_tc8::proxy::DutclientProxy::StopFindService(m_handleFF00_4);

                    // Set some data
                    data.clientId   = ClientID_FF00_4;
                    data.instanceId = InstanceID_0004;

                    // Unsubscribe Event
                    eventUnsubscription(dutclientProxyFF00_4->TestEventUINT8Reliable, data, 0x0002);
                    eventUnsubscription(dutclientProxyFF00_4->TestEventUINT8, data, 0x0005);
                    eventUnsubscription(dutclientProxyFF00_4->TestEventUINT8Multicast, data, 0x0006);

                    // init proxy
                    dutclientProxyFF00_4 = nullptr;

                    // Set send data for StopUseServiceDetectedFromClient(0x9005)
                    if (serverSendDataMap.find(0x9005) == serverSendDataMap.end())
                    {
                        serverSendDataMap[0x9005] = data;
                    }
                }
                clientControllerSettingMap.erase(key);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void dutclientSubscribeEventGroup(std::shared_ptr<it_tc8::proxy::DutclientProxy>& proxy_ref,
                                      uint16_t duration,
                                      ServerSendData data)
    {
        switch (data.eventgroupId)
        {
        case 0x0000:
            proxy_ref->TestEventUINT8Reliable.SetReceiveHandler([&]() {
                proxy_ref->TestEventUINT8Reliable.GetNewSamples(
                    [&](ara::com::SamplePtr<std::uint8_t const> f) {
                        TestEventUINT8Reliable_client_val = *f;
                        INFO_PRINTF("#### dutclient TestEventUINT8Reliable(receive_value: %d)", *f);
                    },
                    1);
            });

            proxy_ref->TestEventUINT8.SetReceiveHandler([&]() {
                proxy_ref->TestEventUINT8.GetNewSamples(
                    [&](ara::com::SamplePtr<StructTestUint8 const> f) {
                        TestEventUINT8_client_val = f->resVal_uint8;
                        INFO_PRINTF("#### dutclient TestEventUINT8(receive_value: %d)", f->resVal_uint8);
                    },
                    1);
            });

            proxy_ref->TestEventUINT8Multicast.SetReceiveHandler([&]() {
                proxy_ref->TestEventUINT8Multicast.GetNewSamples(
                    [&](ara::com::SamplePtr<StructTestUint8 const> f) {
                        TestEventUINT8Multiacst_client_val = f->resVal_uint8;
                        INFO_PRINTF("#### dutclient TestEventUINT8Multicast(recieve_value: %d)", f->resVal_uint8);
                    },
                    1);
            });

            proxy_ref->TestEventUINT8Reliable.Subscribe(1);
            proxy_ref->TestEventUINT8.Subscribe(1);
            proxy_ref->TestEventUINT8Multicast.Subscribe(1);
            std::this_thread::sleep_for(std::chrono::seconds(duration));

            proxy_ref->TestEventUINT8Reliable.Unsubscribe();
            proxy_ref->TestEventUINT8.Unsubscribe();
            proxy_ref->TestEventUINT8Multicast.Unsubscribe();
            break;
        case 0x0002:
            proxy_ref->TestEventUINT8Reliable.SetReceiveHandler([&]() {
                INFO_PRINTF("#### dutclient Call TestEventUINT8Reliable SetReceiveHandler");
                auto result = proxy_ref->TestEventUINT8Reliable.GetNewSamples(
                    [&](ara::com::SamplePtr<std::uint8_t const> f) {
                        TestEventUINT8Reliable_client_val = *f;
                        INFO_PRINTF("#### dutclient TestEventUINT8Reliable(receive_value: %d)", *f);
                    },
                    1);
                if ((static_cast<int>(result.HasValue()) == 0) || (static_cast<int>(result.Value()) == 0))
                {
                    INFO_PRINTF("#### dutclient TestEventUINT8Reliable GetNewSamples fail");
                }
            });

            proxy_ref->TestEventUINT8Reliable.Subscribe(1);
            waitForEventSubscription(proxy_ref->TestEventUINT8Reliable, data);
            is_client_ff00_2_subscribed_to_egid_2 = true;
            std::this_thread::sleep_for(std::chrono::seconds(duration));

            // If proxy is null, Deactivate() was executed while sleep().
            // So call Unsubscribe is not necessary(because Deactivate() calls Unsubscribe).
            if (proxy_ref != nullptr)
            {
                INFO_PRINTF("#### dutclient TestEventUINT8Reliable: The duration of Subscribe has passed");
                proxy_ref->TestEventUINT8Reliable.Unsubscribe();
                waitForEventUnsubscription(proxy_ref->TestEventUINT8Reliable,
                                           ara::com::SubscriptionState::kNotSubscribed,
                                           data);
                is_client_ff00_2_subscribed_to_egid_2 = false;
            }
            break;
        case 0x0005:
            proxy_ref->TestEventUINT8.SetReceiveHandler([&]() {
                INFO_PRINTF("#### dutclient Call TestEventUINT8 SetReceiveHandler");
                auto result = proxy_ref->TestEventUINT8.GetNewSamples(
                    [&](ara::com::SamplePtr<StructTestUint8 const> f) {
                        TestEventUINT8_client_val = f->resVal_uint8;
                        INFO_PRINTF("#### dutclient TestEventUINT8(receive_value: %d)", f->resVal_uint8);
                    },
                    1);
                if ((static_cast<int>(result.HasValue()) == 0) || (static_cast<int>(result.Value()) == 0))
                {
                    INFO_PRINTF("#### dutclient TestEventUINT8Reliable GetNewSamples fail");
                }
            });

            proxy_ref->TestEventUINT8.Subscribe(1);
            waitForEventSubscription(proxy_ref->TestEventUINT8, data);
            is_client_ff00_2_subscribed_to_egid_5 = true;
            std::this_thread::sleep_for(std::chrono::seconds(duration));

            // If proxy is null, Deactivate() was executed while sleep().
            // So call Unsubscribe is not necessary(because Deactivate() calls Unsubscribe).
            if (proxy_ref != nullptr)
            {
                INFO_PRINTF("#### dutclient TestEventUINT8: The duration of Subscribe has passed");
                proxy_ref->TestEventUINT8.Unsubscribe();
                waitForEventUnsubscription(proxy_ref->TestEventUINT8, ara::com::SubscriptionState::kNotSubscribed, data);
                is_client_ff00_2_subscribed_to_egid_5 = false;
            }
            break;
        case 0x0006:
            proxy_ref->TestEventUINT8Multicast.SetReceiveHandler([&]() {
                INFO_PRINTF("#### dutclient Call TestEventUINT8Multicast SetReceiveHandler");
                auto result = proxy_ref->TestEventUINT8Multicast.GetNewSamples(
                    [&](ara::com::SamplePtr<StructTestUint8 const> f) {
                        TestEventUINT8Multiacst_client_val = f->resVal_uint8;
                        INFO_PRINTF("#### dutclient TestEventUINT8Multicast(recieve_value: %d)", f->resVal_uint8);
                    },
                    1);
                if ((static_cast<int>(result.HasValue()) == 0) || (static_cast<int>(result.Value()) == 0))
                {
                    INFO_PRINTF("#### dutclient TestEventUINT8Reliable GetNewSamples fail");
                }
            });

            proxy_ref->TestEventUINT8Multicast.Subscribe(1);
            waitForEventSubscription(proxy_ref->TestEventUINT8Multicast, data);
            is_client_ff00_2_subscribed_to_egid_6 = true;
            std::this_thread::sleep_for(std::chrono::seconds(duration));

            // If proxy is null, Deactivate() was executed while sleep().
            // So call Unsubscribe is not necessary(because Deactivate() calls Unsubscribe).
            if (proxy_ref != nullptr)
            {
                INFO_PRINTF("#### dutclient TestEventUINT8Multicast: The duration of Subscribe has passed");
                proxy_ref->TestEventUINT8Multicast.Unsubscribe();
                waitForEventUnsubscription(proxy_ref->TestEventUINT8Multicast,
                                           ara::com::SubscriptionState::kNotSubscribed,
                                           data);
                is_client_ff00_2_subscribed_to_egid_6 = false;
            }
            break;
        case 0x1001:
            proxy_ref->TestEventUINT8_EG1001.SetReceiveHandler([&]() {
                INFO_PRINTF("#### dutclient Call TestEventUINT8_EG1001 SetReceiveHandler");
                auto result = proxy_ref->TestEventUINT8_EG1001.GetNewSamples(
                    [&](ara::com::SamplePtr<StructTestUint8 const> f) {
                        INFO_PRINTF("#### dutclient TestEventUINT8_EG1001(recieve_value: %d)", f->resVal_uint8);
                    },
                    1);
                if ((static_cast<int>(result.HasValue()) == 0) || (static_cast<int>(result.Value()) == 0))
                {
                    INFO_PRINTF("#### dutclient TestEventUINT8_EG1001 GetNewSamples fail");
                }
            });

            proxy_ref->TestEventUINT8_EG1001.Subscribe(1);
            waitForEventSubscription(proxy_ref->TestEventUINT8_EG1001, data);

            if (duration < EG1001_TTL)
            {
                // If the duration(s) expires, call Unsubscribe()
                std::this_thread::sleep_for(std::chrono::seconds(duration));
                INFO_PRINTF("#### dutclient TestEventUINT8_EG1001: The duration of Subscribe has passed");
                proxy_ref->TestEventUINT8_EG1001.Unsubscribe();
                waitForEventUnsubscription(proxy_ref->TestEventUINT8_EG1001,
                                           ara::com::SubscriptionState::kNotSubscribed,
                                           data);
            }
            else
            {
                // If the Subscribe TTL(15s) expires, the state changes to pending
                std::this_thread::sleep_for(std::chrono::seconds(EG1001_TTL));
                INFO_PRINTF("#### dutclient TestEventUINT8_EG1001: Subscribe TTL expired");
                waitForEventUnsubscription(proxy_ref->TestEventUINT8_EG1001,
                                           ara::com::SubscriptionState::kSubscriptionPending,
                                           data);
            }
            break;
        }
    }

    void dutclientSubscribeEventGroupFF00_2Thread()
    {
        while (0 == g_rx_killswitch)
        {
            auto key = proxy_key(ClientID_FF00_2, ClientController::Subscribe);
            if (clientControllerSettingMap.find(key) != clientControllerSettingMap.end())
            {
                std::this_thread::sleep_for(std::chrono::seconds(clientControllerSettingMap[key].start));

                // Wait for StartFindService to detect the service
                while (dutclientProxyFF00_2 == nullptr)
                {
                    // Exit DUT
                    if (0 != g_rx_killswitch)
                    {
                        return;
                    }
                    INFO_PRINTF("#### dutclientProxyFF00_2: Wait for StartFindService to detect the service");
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                }

                ServerSendData data;
                data.clientId     = ClientID_FF00_2;
                data.serviceId    = ServiceID_FF00;
                data.instanceId   = InstanceID_0002;
                data.eventgroupId = clientControllerSettingMap[key].egid;
                uint16_t duration = clientControllerSettingMap[key].duration;
                INFO_PRINTF("#### dutclientProxyFF00_2 clientServiceSubscribeEventgroup(egid: %d, duration: %d)",
                            data.eventgroupId,
                            duration);
                dutclientSubscribeEventGroup(dutclientProxyFF00_2, duration, data);
                clientControllerSettingMap.erase(key);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void dutclientSubscribeEventGroupFF00_3Thread()
    {
        while (0 == g_rx_killswitch)
        {
            auto key = proxy_key(ClientID_FF00_3, ClientController::Subscribe);
            if (clientControllerSettingMap.find(key) != clientControllerSettingMap.end())
            {
                std::this_thread::sleep_for(std::chrono::seconds(clientControllerSettingMap[key].start));

                // Wait for StartFindService to detect the service
                while (dutclientProxyFF00_3 == nullptr)
                {
                    // Exit DUT
                    if (0 != g_rx_killswitch)
                    {
                        return;
                    }
                    INFO_PRINTF("#### dutclientProxyFF00_3: Wait for StartFindService to detect the service");
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                }

                ServerSendData data;
                data.clientId     = ClientID_FF00_3;
                data.serviceId    = ServiceID_FF00;
                data.instanceId   = InstanceID_0003;
                data.eventgroupId = clientControllerSettingMap[key].egid;
                uint16_t duration = clientControllerSettingMap[key].duration;
                INFO_PRINTF("#### dutclientProxyFF00_3 clientServiceSubscribeEventgroup(egid: %d, duration: %d)",
                            data.eventgroupId,
                            duration);
                dutclientSubscribeEventGroup(dutclientProxyFF00_3, duration, data);
                clientControllerSettingMap.erase(key);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void dutclientSubscribeEventGroupFF00_4Thread()
    {
        while (0 == g_rx_killswitch)
        {
            auto key = proxy_key(ClientID_FF00_4, ClientController::Subscribe);
            if (clientControllerSettingMap.find(key) != clientControllerSettingMap.end())
            {
                std::this_thread::sleep_for(std::chrono::seconds(clientControllerSettingMap[key].start));

                // Wait for StartFindService to detect the service
                while (dutclientProxyFF00_4 == nullptr)
                {
                    // Exit DUT
                    if (0 != g_rx_killswitch)
                    {
                        return;
                    }
                    INFO_PRINTF("#### dutclientProxyFF00_4: Wait for StartFindService to detect the service");
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                }

                ServerSendData data;
                data.clientId     = ClientID_FF00_4;
                data.serviceId    = ServiceID_FF00;
                data.instanceId   = InstanceID_0004;
                data.eventgroupId = clientControllerSettingMap[key].egid;
                uint16_t duration = clientControllerSettingMap[key].duration;
                INFO_PRINTF("#### dutclientProxyFF00_4 clientServiceSubscribeEventgroup(egid: %d, duration: %d)",
                            data.eventgroupId,
                            duration);

                dutclientSubscribeEventGroup(dutclientProxyFF00_4, duration, data);
                clientControllerSettingMap.erase(key);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void dutclientMethodThread()
    {
        while (0 == g_rx_killswitch)
        {
            auto key = proxy_key(ClientID_FF00_2, ClientController::Method);
            if (clientControllerSettingMap.find(key) != clientControllerSettingMap.end())
            {
                INFO_PRINTF("#### dutclientMethod");
                // Wait for StartFindService to detect the service
                while (dutclientProxyFF00_2 == nullptr)
                {
                    // Exit DUT
                    if (0 != g_rx_killswitch)
                    {
                        return;
                    }
                    INFO_PRINTF("#### dutclientProxyFF00_2: Wait for StartFindService to detect the service");
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                }

                uint8_t reqVal_Uint8 = clientControllerSettingMap[key].val_uint8;
                uint8_t dummy        = 0x00;
                // echoUINT8_2
                try
                {
                    INFO_PRINTF("#### dutclient echoUINT8(reqVal_Uint8: %d, dummy: %d)", reqVal_Uint8, dummy);
                    auto future                           = dutclientProxyFF00_2->echoUINT8_2(reqVal_Uint8, dummy);
                    ara::core::future_status futureStatus = future.wait_for(std::chrono::milliseconds(5000));
                    if (futureStatus == ara::core::future_status::kReady)
                    {
                        auto output = future.get();
                        INFO_PRINTF("#### dutclient echoUINT8() return_value: %d", output.resVal_Uint8);
                    }
                }
                catch (const ara::com::ComException& e)
                {
                    INFO_PRINTF("#### dutclient echoUINT8(): %s", e.what());
                }
                catch (...)
                {
                    INFO_PRINTF("#### dutclient echoUINT8(): Caught an unexpected error");
                }
                clientControllerSettingMap.erase(key);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void dutclientFieldThread()
    {
        while (0 == g_rx_killswitch)
        {
            auto key = proxy_key(ClientID_FF00_2, ClientController::FieldGet);
            if (clientControllerSettingMap.find(key) != clientControllerSettingMap.end())
            {
                INFO_PRINTF("#### dutclientFieldGet");
                // Wait for StartFindService to detect the service
                while (dutclientProxyFF00_2 == nullptr)
                {
                    // Exit DUT
                    if (0 != g_rx_killswitch)
                    {
                        return;
                    }
                    INFO_PRINTF("#### dutclientProxyFF00_2: Wait for StartFindService to detect the service");
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                }

                uint16_t timeout = clientControllerSettingMap[key].timeout;
                INFO_PRINTF("#### dutclient TestFieldUINT8.Get() timeout:%d", timeout);

                // TestFieldUINT8.Get
                auto future                           = dutclientProxyFF00_2->TestFieldUINT8.Get();
                ara::core::future_status futureStatus = future.wait_for(std::chrono::seconds(timeout));
                if (futureStatus == ara::core::future_status::kReady)
                {
                    auto output                     = future.get();
                    TestFieldUINT8_val.resVal_uint8 = output.resVal_uint8;
                    INFO_PRINTF("#### dutclient TestFieldUINT8.Get() return_value: %d", output.resVal_uint8);
                }
                else if (futureStatus == ara::core::future_status::kTimeout)
                {
                    // Set send data for RPCTimeoutDetectedFromClient(0x9006)
                    ServerSendData data;
                    data.clientId  = ClientID_FF00_2;
                    data.serviceId = ServiceID_FF00;
                    data.methodId  = 0x0026;
                    if (serverSendDataMap.find(0x9006) == serverSendDataMap.end())
                    {
                        serverSendDataMap[0x9006] = data;
                    }
                }
                clientControllerSettingMap.erase(key);
            }
            key = proxy_key(ClientID_FF00_2, ClientController::FieldSet);
            if (clientControllerSettingMap.find(key) != clientControllerSettingMap.end())
            {
                INFO_PRINTF("#### dutclientFieldSet");
                // Wait for StartFindService to detect the service
                while (dutclientProxyFF00_2 == nullptr)
                {
                    // Exit DUT
                    if (0 != g_rx_killswitch)
                    {
                        return;
                    }
                    INFO_PRINTF("#### dutclientProxyFF00_2: Wait for StartFindService to detect the service");
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                }

                StructTestUint8 data;
                data.resVal_uint8 = clientControllerSettingMap[key].val_uint8;
                data.dummy        = 0x00;
                INFO_PRINTF("#### dutclient TestFieldUINT8.Set(reqVal_Uint8: %d, dummy: %d)",
                            data.resVal_uint8,
                            data.dummy);

                // TestFieldUINT8.Set
                auto future                           = dutclientProxyFF00_2->TestFieldUINT8.Set(data);
                ara::core::future_status futureStatus = future.wait_for(std::chrono::milliseconds(5000));
                if (futureStatus == ara::core::future_status::kReady)
                {
                    auto output = future.get();
                    INFO_PRINTF("#### dutclient TestFieldUINT8.Set() return_value: %d", output.resVal_uint8);
                }
                clientControllerSettingMap.erase(key);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void clientServiceActivate(uint16_t ClientId, uint16_t start) override
    {
        start = CheckChangeByteOrder(start, sizeof(start));
        INFO_PRINTF("#### dutserverFF00_%d clientServiceActivate(ClientId: %d, activate_start: %d) \n",
                    instanceid,
                    ClientId,
                    start);
        ClientControllerSetting setting;
        setting.start = static_cast<uint16_t>(start);
        auto key      = proxy_key(ClientId, ClientController::Activate);
        if (clientControllerSettingMap.find(key) == clientControllerSettingMap.end())
        {
            clientControllerSettingMap[key] = setting;
        }
    }

    void clientServiceDeactivate(uint16_t ClientId, uint16_t start) override
    {
        start = CheckChangeByteOrder(start, sizeof(start));
        INFO_PRINTF("#### dutserverFF00_%d clientServiceDeactivate(ClientId: %d, deactive_start: %d) \n",
                    instanceid,
                    ClientId,
                    start);
        ClientControllerSetting setting;
        setting.start = start;
        auto key      = proxy_key(ClientId, ClientController::Deactivate);
        if (clientControllerSettingMap.find(key) == clientControllerSettingMap.end())
        {
            clientControllerSettingMap[key] = setting;
        }
    }

    void clientServiceSubscribeEventgroup(uint16_t start, uint16_t duration, uint16_t ClientId, uint16_t egid) override
    {
        start    = CheckChangeByteOrder(start, sizeof(start));
        duration = CheckChangeByteOrder(duration, sizeof(duration));
        ClientId = CheckChangeByteOrder(ClientId, sizeof(ClientId));
        egid     = CheckChangeByteOrder(egid, sizeof(egid));
        INFO_PRINTF("#### dutserverFF00_%d clientServiceSubscribeEventgroup(start: %d, duration: %d, ClientId: %d, "
                    "egid: %d) \n",
                    instanceid,
                    start,
                    duration,
                    ClientId,
                    egid);
        ClientControllerSetting setting;
        setting.start    = start;
        setting.duration = duration;
        setting.egid     = egid;

        auto key = proxy_key(ClientId, ClientController::Subscribe);
        if (clientControllerSettingMap.find(key) == clientControllerSettingMap.end())
        {
            clientControllerSettingMap[key] = setting;
        }
    }

    ara::core::Future<it_tc8::OutputclientServiceGetLastValueOfEventTCP> clientServiceGetLastValueOfEventTCP() override
    {
        INFO_PRINTF("#### dutserverFF00_%d clientServiceGetLastValueOfEventTCP()return_value: %d \n",
                    instanceid,
                    TestEventUINT8Reliable_client_val);
        it_tc8::OutputclientServiceGetLastValueOfEventTCP output;
        output.resVal_uint8 = TestEventUINT8Reliable_client_val;

        ara::core::Promise<it_tc8::OutputclientServiceGetLastValueOfEventTCP> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputclientServiceGetLastValueOfEventUDPUnicast>
        clientServiceGetLastValueOfEventUDPUnicast() override
    {
        INFO_PRINTF("#### dutserverFF00_%d clientServiceGetLastValueOfEventUDPUnicast()return_value: %d \n",
                    instanceid,
                    TestEventUINT8_client_val);
        it_tc8::OutputclientServiceGetLastValueOfEventUDPUnicast output;
        output.resVal_uint8 = TestEventUINT8_client_val;

        ara::core::Promise<it_tc8::OutputclientServiceGetLastValueOfEventUDPUnicast> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputclientServiceGetLastValueOfEventUDPMulticast>
        clientServiceGetLastValueOfEventUDPMulticast() override
    {
        INFO_PRINTF("#### dutserverFF00_%d clientServiceGetLastValueOfEventUDPMulticast()return_value: %d \n",
                    instanceid,
                    TestEventUINT8Multiacst_client_val);
        it_tc8::OutputclientServiceGetLastValueOfEventUDPMulticast output;
        output.resVal_uint8 = TestEventUINT8Multiacst_client_val;

        ara::core::Promise<it_tc8::OutputclientServiceGetLastValueOfEventUDPMulticast> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputcheckByteOrder> checkByteOrder(uint8_t Val_Uint8,
                                                                   uint16_t Val_Uint16,
                                                                   uint8_t) override
    {
        INFO_PRINTF("#### dutserverFF00_%d checkByteOrder(Uint8: %d, Uint16: %d) \n", instanceid, Val_Uint8, Val_Uint16);
        it_tc8::OutputcheckByteOrder output;
        output.Val_Uint32 = static_cast<uint32_t>(Val_Uint8) + static_cast<uint32_t>(Val_Uint16);

        ara::core::Promise<it_tc8::OutputcheckByteOrder> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoCommonDatatypes> echoCommonDatatypes(bool dataBoolean,
                                                                             uint8_t dataUint8,
                                                                             uint16_t dataUint16,
                                                                             uint32_t dataUint32,
                                                                             int8_t dataInt8,
                                                                             int16_t dataInt16,
                                                                             int32_t dataInt32,
                                                                             float dataFloat,
                                                                             double dataFloat64,
                                                                             uint8_t) override
    {
        INFO_PRINTF("#### dutserverFF00_%d echoCommonDatatypes(bool: %d, uint8: %d, uint16: %d, uint32: %u, int8: %d, "
                    "int16: %d, int32: %d, float32: %G, float64: %.16G) \n",
                    instanceid,
                    dataBoolean,
                    dataUint8,
                    dataUint16,
                    dataUint32,
                    dataInt8,
                    dataInt16,
                    dataInt32,
                    dataFloat,
                    dataFloat64);

        it_tc8::OutputechoCommonDatatypes output;
        output.resVal_Bool    = dataBoolean;
        output.resVal_Uint8   = dataUint8;
        output.resVal_Uint16  = dataUint16;
        output.resVal_Uint32  = dataUint32;
        output.resVal_Int8    = dataInt8;
        output.resVal_Int16   = dataInt16;
        output.resVal_Int32   = dataInt32;
        output.resVal_Float32 = dataFloat;
        output.reaVal_Float64 = dataFloat64;

        ara::core::Promise<it_tc8::OutputechoCommonDatatypes> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoENUM> echoENUM(enum16 reqVal_Enum) override
    {
        INFO_PRINTF("#### dutserverFF00_%d echoENUM(reqVal_Enum: %d) \n",
                    instanceid,
                    static_cast<uint16_t>(reqVal_Enum));
        it_tc8::OutputechoENUM output;
        output.resVal_Enum = reqVal_Enum;

        ara::core::Promise<it_tc8::OutputechoENUM> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoExtendedDatatypes16BitLengthAndTypeField>
        echoExtendedDatatypes16BitLengthAndTypeField(Union16 reqVal_union16) override
    {
        u16typeid1 u16typeid1_val;
        u16typeid2 u16typeid2_val;

        if (reqVal_union16.index() == 0)
        {
            u16typeid1_val = *(ara::core::get_if<u16typeid1>(&reqVal_union16));
            INFO_PRINTF("#### dutserverFF00_1 echoExtendedDatatypes16BitLengthAndTypeField(Union16: %s, %s)",
                        u16typeid1_val.utf8String.c_str(),
                        u16typeid1_val.utf16String.c_str());
        }
        else if (reqVal_union16.index() == 1)
        {
            u16typeid2_val = *(ara::core::get_if<u16typeid2>(&reqVal_union16));
            INFO_PRINTF("#### dutserverFF00_1 echoExtendedDatatypes16BitLengthAndTypeField(Union16: %s, %d)",
                        u16typeid2_val.utf8string.c_str(),
                        *(ara::core::get_if<uint16_t>(&u16typeid2_val.uint16val)));
        }

        it_tc8::OutputechoExtendedDatatypes16BitLengthAndTypeField output;
        output.resVal_union16 = reqVal_union16;

        ara::core::Promise<it_tc8::OutputechoExtendedDatatypes16BitLengthAndTypeField> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoExtendedDatatypes8BitLengthAndTypeField>
        echoExtendedDatatypes8BitLengthAndTypeField(Union16 reqVal_union8) override
    {
        u16typeid1 u16typeid1_val;
        u16typeid2 u16typeid2_val;
        INFO_PRINTF("#### dutserverFF00_1 echoExtendedDatatypes8BitLengthAndTypeField(Union16:");

        if (reqVal_union8.index() == 0)
        {
            u16typeid1_val = *(ara::core::get_if<u16typeid1>(&reqVal_union8));
            INFO_PRINTF("#### dutserverFF00_1 echoExtendedDatatypes8BitLengthAndTypeField(Union16: %s, %s)",
                        u16typeid1_val.utf8String.c_str(),
                        u16typeid1_val.utf16String.c_str());
        }
        else if (reqVal_union8.index() == 1)
        {
            u16typeid2_val = *(ara::core::get_if<u16typeid2>(&reqVal_union8));
            INFO_PRINTF("#### dutserverFF00_1 echoExtendedDatatypes8BitLengthAndTypeField(Union16: %s, %d)",
                        u16typeid2_val.utf8string.c_str(),
                        *(ara::core::get_if<uint16_t>(&u16typeid2_val.uint16val)));
        }

        it_tc8::OutputechoExtendedDatatypes8BitLengthAndTypeField output;
        output.resVal_union16 = reqVal_union8;

        ara::core::Promise<it_tc8::OutputechoExtendedDatatypes8BitLengthAndTypeField> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoFLOAT64> echoFLOAT64(double reqVal_Float64) override
    {
        INFO_PRINTF("#### dutserverFF00_%d echoFLOAT64(reqVal_Float64: %.16G) \n", instanceid, reqVal_Float64);
        it_tc8::OutputechoFLOAT64 output;
        output.resVal_Float64 = reqVal_Float64;

        ara::core::Promise<it_tc8::OutputechoFLOAT64> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoINT8> echoINT8(int8_t reqVal_Int8, uint8_t) override
    {
        INFO_PRINTF("#### dutserverFF00_%d echoINT8(reqVal_Int8: %d) \n", instanceid, reqVal_Int8);
        it_tc8::OutputechoINT8 output;
        output.resVal_Int8 = reqVal_Int8;

        ara::core::Promise<it_tc8::OutputechoINT8> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoStaticUINT8Array> echoStaticUINT8Array(Array reqValArray_Uint8) override
    {
        INFO_PRINTF("#### dutserverFF00_%d echoINT8(reqValArray_Uint8: {%d, %d}) \n",
                    instanceid,
                    reqValArray_Uint8[0],
                    reqValArray_Uint8[1]);
        it_tc8::OutputechoStaticUINT8Array output;
        output.resValStaticArray_Uint8 = reqValArray_Uint8;

        ara::core::Promise<it_tc8::OutputechoStaticUINT8Array> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoTYPEDEF> echoTYPEDEF(ApplType reqVal_Appl) override
    {
        INFO_PRINTF("#### dutserverFF00_%d echoTYPEDEF(reqVal_Appl: %d) \n", instanceid, reqVal_Appl);
        it_tc8::OutputechoTYPEDEF output;
        output.resVal_Appl = reqVal_Appl;

        ara::core::Promise<it_tc8::OutputechoTYPEDEF> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoUINT32> echoUINT32(uint32_t reqVal_Uint32) override
    {
        INFO_PRINTF("#### dutserverFF00_%d echoUINT32(reqVal_Uint32: %d) \n", instanceid, reqVal_Uint32);
        it_tc8::OutputechoUINT32 output;
        output.resVal_Uint32 = reqVal_Uint32;

        ara::core::Promise<it_tc8::OutputechoUINT32> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoUINT8> echoUINT8(uint8_t reqVal_Uint8, uint8_t) override
    {
        // Do not return a response while the flag is true
        while (stop_receiving_requests_flag == true)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100u));
        }

        INFO_PRINTF("#### dutserverFF00_%d echoUINT8(reqVal_Uint8: %d) \n", instanceid, reqVal_Uint8);
        it_tc8::OutputechoUINT8 output;
        output.resVal_Uint8 = reqVal_Uint8;

        ara::core::Promise<it_tc8::OutputechoUINT8> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoUINT8Array> echoUINT8Array(Uint8Array reqValArray_Uint8) override
    {
        ara::core::String log_buffer;
        char log_tmp_buffer[10];
        log_buffer = "#### dutserverFF00_1 echoUINT8Array(Uint8Array: {";
        for (auto b : reqValArray_Uint8)
        {
            sprintf(log_tmp_buffer, "0x%02X ", b);
            log_buffer += log_tmp_buffer;
        }
        log_buffer += "}";
        INFO_PRINTF(log_buffer.c_str());

        ara::core::Promise<it_tc8::OutputechoUINT8Array> promise;

        // Check the value of reqValArray_Uint8
        Uint8Array array = Uint8Array({0xDE, 0xAD, 0xBE, 0xEF});
        if (array == reqValArray_Uint8)
        {
            INFO_PRINTF("#### Returns an error message because the value of reqValArray_Uint8 is { 0xDE, 0xAD, "
                        "0xBE, 0xEF }\n");
            promise.SetError(InvalidConfigErrorDomainErrc::InvalidConfigString);
            return promise.get_future();
        }

        it_tc8::OutputechoUINT8Array output;
        output.resValArray_Uint8 = reqValArray_Uint8;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoUINT8Array8BitLength> echoUINT8Array8BitLength(
        Uint8Array reqValArray_Uint8) override
    {
        ara::core::String log_buffer;
        char log_tmp_buffer[10];
        log_buffer = "#### dutserverFF00_1 echoUINT8Array8BitLength(Uint8Array: {";
        for (auto b : reqValArray_Uint8)
        {
            sprintf(log_tmp_buffer, "0x%02X ", b);
            log_buffer += log_tmp_buffer;
        }
        log_buffer += "}";
        INFO_PRINTF(log_buffer.c_str());

        it_tc8::OutputechoUINT8Array8BitLength output;
        output.resVal8BitArray_Uint8 = reqValArray_Uint8;

        ara::core::Promise<it_tc8::OutputechoUINT8Array8BitLength> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoUINT8Array16BitLength> echoUINT8Array16BitLength(
        Uint8Array reqValArray_Uint8) override
    {
        ara::core::String log_buffer;
        char log_tmp_buffer[10];
        log_buffer = "#### dutserverFF00_1 echoUINT8Array16BitLength(Uint8Array: {";
        for (auto b : reqValArray_Uint8)
        {
            sprintf(log_tmp_buffer, "0x%02X ", b);
            log_buffer += log_tmp_buffer;
        }
        log_buffer += "}";
        INFO_PRINTF(log_buffer.c_str());

        it_tc8::OutputechoUINT8Array16BitLength output;
        output.resVal16BitArray_Uint8 = reqValArray_Uint8;

        ara::core::Promise<it_tc8::OutputechoUINT8Array16BitLength> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoUINT8Array2Dim> echoUINT8Array2Dim(Uint8MultiArray reqValArray_Uint8) override
    {
        ara::core::String log_buffer;
        char log_tmp_buffer[30];
        log_buffer = "#### dutserverFF00_1 echoUINT8Array2Dim(Uint8MultiArray: { ";
        for (uint32_t i = 0; i < reqValArray_Uint8.size(); i++)
        {
            sprintf(log_tmp_buffer,
                    "{ %d, %d, %d, %d} ",
                    reqValArray_Uint8[i][0],
                    reqValArray_Uint8[i][1],
                    reqValArray_Uint8[i][2],
                    reqValArray_Uint8[i][3]);
            log_buffer += log_tmp_buffer;
        }
        log_buffer += "}";
        INFO_PRINTF(log_buffer.c_str());

        it_tc8::OutputechoUINT8Array2Dim output;
        output.resVal2DimArray_Uint8 = reqValArray_Uint8;

        ara::core::Promise<it_tc8::OutputechoUINT8Array2Dim> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoUINT8ArrayMinSize> echoUINT8ArrayMinSize(ArrayMinSize reqValArray_Uint8,
                                                                                 uint8_t) override
    {
        ara::core::String log_buffer;
        char log_tmp_buffer[30];
        log_buffer = "#### dutserverFF00_1 echoUINT8ArrayMinSize(ArrayMinSize: { ";
        for (uint32_t i = 0; i < reqValArray_Uint8.size(); i++)
        {
            sprintf(log_tmp_buffer,
                    "{ %d, %d, %d} ",
                    reqValArray_Uint8[i][0],
                    reqValArray_Uint8[i][1],
                    reqValArray_Uint8[i][2]);
            log_buffer += log_tmp_buffer;
        }
        log_buffer += "}";
        INFO_PRINTF(log_buffer.c_str());

        it_tc8::OutputechoUINT8ArrayMinSize output;
        output.resValMinArray_Uint8 = reqValArray_Uint8;

        ara::core::Promise<it_tc8::OutputechoUINT8ArrayMinSize> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoUINT8E2E> echoUINT8E2E(uint8_t reqVal_Uint8, uint8_t) override
    {
        INFO_PRINTF("#### dutserverFF00_%d echoUINT8E2E(reqVal_Uint8: %d) \n", instanceid, reqVal_Uint8);
        it_tc8::OutputechoUINT8E2E output;
        output.resVal_Uint8 = reqVal_Uint8;

        ara::core::Promise<it_tc8::OutputechoUINT8E2E> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoUINT8RELIABLE> echoUINT8RELIABLE(uint8_t reqVal_Uint8) override
    {
        INFO_PRINTF("#### dutserverFF00_%d echoUINT8RELIABLE(reqVal_Uint8: %d) \n", instanceid, reqVal_Uint8);
        it_tc8::OutputechoUINT8RELIABLE output;
        output.resVal_Uint8 = reqVal_Uint8;

        ara::core::Promise<it_tc8::OutputechoUINT8RELIABLE> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoUNION> echoUNION(Union32 reqVal_Union) override
    {
        INFO_PRINTF("#### dutserverFF00_%d echoUNION(reqVal_Union: %d) \n",
                    instanceid,
                    *(ara::core::get_if<uint16_t>(&reqVal_Union)));
        it_tc8::OutputechoUNION output;
        output.resVal_Union = *(ara::core::get_if<uint16_t>(&reqVal_Union));

        ara::core::Promise<it_tc8::OutputechoUNION> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoUTF8DYNAMIC> echoUTF8DYNAMIC(string reqVal_UTF8) override
    {
        INFO_PRINTF("#### dutserverFF00_%d echoUTF8DYNAMIC(reqVal_UTF8: %s) \n", instanceid, reqVal_UTF8.c_str());
        it_tc8::OutputechoUTF8DYNAMIC output;
        output.resVal_UTF8 = reqVal_UTF8;

        ara::core::Promise<it_tc8::OutputechoUTF8DYNAMIC> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoUTF8FIXED> echoUTF8FIXED(string reqVal_UTF8) override
    {
        it_tc8::OutputechoUTF8FIXED output;
        output.resVal_UTF8 = reqVal_UTF8;

        ara::core::Promise<it_tc8::OutputechoUTF8FIXED> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    void resetInterface() override
    {
        INFO_PRINTF("#### dutserverFF00_%d resetInterface() \n", instanceid);
        InterfaceVersion_val            = 1;
        TestFieldUINT8_val.resVal_uint8 = 0;
        TestFieldUINT8Reliable_val      = 0;
        TestFieldUINT8Array_val         = {0};
        TestEventUINT8_val              = 0;
        TestEventUINT8Array_val         = 0;
        TestEventUINT8E2E_val           = 0;
        TestEventUINT8Reliable_val      = 0;
        TestEventUINT8Multiacst_val     = 0;
    }

    void suspendInterface(uint16_t start, uint16_t duration) override
    {
        start    = CheckChangeByteOrder(start, sizeof(start));
        duration = CheckChangeByteOrder(duration, sizeof(duration));
        INFO_PRINTF("#### dutserverFF00_%d suspendInterface(start: %d, duration: %d) \n", instanceid, start, duration);
        std::this_thread::sleep_for(std::chrono::seconds(start));
        this->StopOfferService();
        std::this_thread::sleep_for(std::chrono::seconds(duration));
        this->OfferService();
    }

    ara::core::Future<it_tc8::OutputechoBitfields> echoBitfields(Bf32 reqVal_Bf32,
                                                                 Bf16 reqVal_Bf16,
                                                                 Bf8 reqVal_Bf8,
                                                                 uint8_t)
    {
        INFO_PRINTF("#### dutserverFF00_%d echoBitfields(bf32: %u, bf16: %d, bf8: %d) \n",
                    instanceid,
                    static_cast<uint32_t>(reqVal_Bf32),
                    static_cast<uint16_t>(reqVal_Bf16),
                    static_cast<uint8_t>(reqVal_Bf8));
        it_tc8::OutputechoBitfields output;

        uint8_t request_uint8    = static_cast<uint8_t>(reqVal_Bf8);
        uint16_t request_uint16  = static_cast<uint16_t>(reqVal_Bf16);
        uint32_t request_uint32  = static_cast<uint32_t>(reqVal_Bf32);
        uint8_t response_uint8   = 0;
        uint16_t response_uint16 = 0;
        uint32_t response_uint32 = 0;

        uint8_t uint8_tmp = 1;
        uint8_t bit_size  = 8;
        for (uint8_t i = 0; i < bit_size; i++)
        {
            uint8_t tmp = (uint8_t)(uint8_tmp << i);
            if ((request_uint8 & tmp) == tmp)
            {
                response_uint8 = (uint8_t)(response_uint8 + (uint8_tmp << (bit_size - i - 1)));
            }
        }

        uint16_t uint16_tmp = 1;
        bit_size            = 16;
        for (uint8_t i = 0; i < bit_size; i++)
        {
            uint16_t tmp = static_cast<uint16_t>(uint16_tmp << i);
            if ((request_uint16 & tmp) == tmp)
            {
                response_uint16 = static_cast<uint16_t>(response_uint16 + (uint16_tmp << (bit_size - i - 1)));
            }
        }

        uint32_t uint32_tmp = 1;
        bit_size            = 32;
        for (uint8_t i = 0; i < bit_size; i++)
        {
            uint32_t tmp = uint32_tmp << i;
            if ((request_uint32 & tmp) == tmp)
            {
                response_uint32 = response_uint32 + (uint32_tmp << (bit_size - i - 1U));
            }
        }

        output.resVal_Bf8  = static_cast<Bf8>(response_uint8);
        output.resVal_Bf16 = static_cast<Bf16>(response_uint16);
        output.resVal_Bf32 = static_cast<Bf32>(response_uint32);

        ara::core::Promise<it_tc8::OutputechoBitfields> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputechoUINT8ArrayReliable> echoUINT8ArrayReliable(Uint8Array reqValArray_Uint8)
    {
        ara::core::String log_buffer;
        char log_tmp_buffer[10];
        log_buffer = "#### dutserverFF00_1 echoUINT8ArrayReliable(Uint8Array: {";
        for (auto b : reqValArray_Uint8)
        {
            sprintf(log_tmp_buffer, "0x%02X ", b);
            log_buffer += log_tmp_buffer;
        }
        log_buffer += "}";
        INFO_PRINTF(log_buffer.c_str());

        it_tc8::OutputechoUINT8ArrayReliable output;
        output.resValReliableArray_Uint8 = reqValArray_Uint8;

        ara::core::Promise<it_tc8::OutputechoUINT8ArrayReliable> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    void triggerEventUINT8(uint16_t start, uint16_t duration, uint16_t debounceTime) override
    {
        start        = CheckChangeByteOrder(start, sizeof(start));
        duration     = CheckChangeByteOrder(duration, sizeof(duration));
        debounceTime = CheckChangeByteOrder(debounceTime, sizeof(debounceTime));

        INFO_PRINTF("#### dutserverFF00_%d triggerEventUINT8(start: %d, duration: %d, debounceTime: %d) \n",
                    instanceid,
                    start,
                    duration,
                    debounceTime);
        std::this_thread::sleep_for(std::chrono::seconds(start));
        std::chrono::system_clock::time_point t0 = std::chrono::system_clock::now();
        std::int64_t diff                        = 0;

        INFO_PRINTF("------------------dutserverFF00_%d TestEventUINT8.Send(value: %d)----------------- \n",
                    instanceid,
                    TestEventUINT8_val);
        this->TestEventUINT8.Send(TestEventUINT8_val++);

        while (diff < duration)
        {
            std::this_thread::sleep_for(std::chrono::seconds(debounceTime));
            INFO_PRINTF("------------------dutserverFF00_%d TestEventUINT8.Send(value: %d)----------------- \n",
                        instanceid,
                        TestEventUINT8_val);
            this->TestEventUINT8.Send(TestEventUINT8_val++);
            diff = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now() - t0).count();
        }
    }

    void triggerEventUINT8Array(uint16_t start, uint16_t duration, uint16_t debounceTime) override
    {
        start        = CheckChangeByteOrder(start, sizeof(start));
        duration     = CheckChangeByteOrder(duration, sizeof(duration));
        debounceTime = CheckChangeByteOrder(debounceTime, sizeof(debounceTime));

        INFO_PRINTF("#### dutserverFF00_%d triggerEventUINT8Array(start: %d, duration: %d, debounceTime: %d) \n",
                    instanceid,
                    start,
                    duration,
                    debounceTime);
        std::this_thread::sleep_for(std::chrono::seconds(start));
        std::chrono::system_clock::time_point t0 = std::chrono::system_clock::now();
        std::int64_t diff                        = 0;

        INFO_PRINTF("------------------dutserverFF00_%d EventUINT8Array.Send(value: %d)----------------- \n",
                    instanceid,
                    TestEventUINT8Array_val);
        this->TestEventUINT8Array.Send(Uint8Array(16, TestEventUINT8Array_val++));

        while (diff < duration)
        {
            std::this_thread::sleep_for(std::chrono::seconds(debounceTime));
            INFO_PRINTF("------------------dutserverFF00_%d EventUINT8Array.Send(value: %d)----------------- \n",
                        instanceid,
                        TestEventUINT8Array_val);
            this->TestEventUINT8Array.Send(Uint8Array(16, TestEventUINT8Array_val++));
            diff = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now() - t0).count();
        }
    }

    void triggerEventUINT8E2E(uint16_t start, uint16_t duration, uint16_t debounceTime) override
    {
        start        = CheckChangeByteOrder(start, sizeof(start));
        duration     = CheckChangeByteOrder(duration, sizeof(duration));
        debounceTime = CheckChangeByteOrder(debounceTime, sizeof(debounceTime));

        INFO_PRINTF("#### dutserverFF00_%d triggerEventUINT8E2E(start: %d, duration: %d, debounceTime: %d) \n",
                    instanceid,
                    start,
                    duration,
                    debounceTime);
        std::this_thread::sleep_for(std::chrono::seconds(start));
        std::chrono::system_clock::time_point t0 = std::chrono::system_clock::now();
        std::int64_t diff                        = 0;

        INFO_PRINTF("------------------dutserverFF00_%d EventUINT8E2E.Send(value: %d)----------------- \n",
                    instanceid,
                    TestEventUINT8E2E_val);
        this->TestEventUINT8E2E.Send(TestEventUINT8E2E_val++);

        while (diff < duration)
        {
            std::this_thread::sleep_for(std::chrono::seconds(debounceTime));
            INFO_PRINTF("------------------dutserverFF00_%d EventUINT8E2E.Send(value: %d)----------------- \n",
                        instanceid,
                        TestEventUINT8E2E_val);
            this->TestEventUINT8E2E.Send(TestEventUINT8E2E_val++);
            diff = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now() - t0).count();
        }
    }

    void triggerEventUINT8Reliable(uint16_t start, uint16_t duration, uint16_t debounceTime) override
    {
        start        = CheckChangeByteOrder(start, sizeof(start));
        duration     = CheckChangeByteOrder(duration, sizeof(duration));
        debounceTime = CheckChangeByteOrder(debounceTime, sizeof(debounceTime));

        INFO_PRINTF("#### dutserverFF00_%d triggerEventUINT8Reliable(start: %d, duration: %d, debounceTime: %d) \n",
                    instanceid,
                    start,
                    duration,
                    debounceTime);
        std::this_thread::sleep_for(std::chrono::seconds(start));
        std::chrono::system_clock::time_point t0 = std::chrono::system_clock::now();
        std::int64_t diff                        = 0;

        INFO_PRINTF("------------------dutserverFF00_%d EventUINT8Reliable.Send(value: %d)----------------- \n",
                    instanceid,
                    TestEventUINT8Reliable_val);
        this->TestEventUINT8Reliable.Send(TestEventUINT8Reliable_val++);

        while (diff < duration)
        {
            std::this_thread::sleep_for(std::chrono::seconds(debounceTime));
            INFO_PRINTF("------------------dutserverFF00_%d EventUINT8Reliable.Send(value: %d)----------------- \n",
                        instanceid,
                        TestEventUINT8Reliable_val);
            this->TestEventUINT8Reliable.Send(TestEventUINT8Reliable_val++);
            diff = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now() - t0).count();
        }
    }

    void triggerEventUINT8Multicast(uint16_t start, uint16_t duration, uint16_t debounceTime) override
    {
        start        = CheckChangeByteOrder(start, sizeof(start));
        duration     = CheckChangeByteOrder(duration, sizeof(duration));
        debounceTime = CheckChangeByteOrder(debounceTime, sizeof(debounceTime));

        INFO_PRINTF("#### dutserverFF00_%d triggerEventUINT8Multicast(start: %d, duration: %d, debounceTime: %d) \n",
                    instanceid,
                    start,
                    duration,
                    debounceTime);
        std::this_thread::sleep_for(std::chrono::seconds(start));
        std::chrono::system_clock::time_point t0 = std::chrono::system_clock::now();
        std::int64_t diff                        = 0;

        INFO_PRINTF("------------------dutserverFF00_%d EventUINT8Multicast.Send(value: %d)----------------- \n",
                    instanceid,
                    TestEventUINT8Multiacst_val);
        this->TestEventUINT8Multicast.Send(TestEventUINT8Multiacst_val++);

        while (diff < duration)
        {
            std::this_thread::sleep_for(std::chrono::seconds(debounceTime));
            INFO_PRINTF("------------------dutserverFF00_%d EventUINT8Multicast.Send(value: %d)----------------- \n",
                        instanceid,
                        TestEventUINT8Multiacst_val);
            this->TestEventUINT8Multicast.Send(TestEventUINT8Multiacst_val++);
            diff = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now() - t0).count();
        }
    }

    uint16_t instanceid;
    uint8_t InterfaceVersion_val = 1;
    StructTestUint8 TestFieldUINT8_val;
    uint8_t TestFieldUINT8Reliable_val                                  = 0;
    Uint8Array TestFieldUINT8Array_val                                  = {0};
    uint8_t TestEventUINT8_val                                          = 0;
    uint8_t TestEventUINT8Array_val                                     = 0;
    uint8_t TestEventUINT8E2E_val                                       = 0;
    uint8_t TestEventUINT8Reliable_val                                  = 0;
    uint8_t TestEventUINT8Multiacst_val                                 = 0;
    uint8_t TestEventUINT8_client_val                                   = 0;
    uint8_t TestEventUINT8Reliable_client_val                           = 0;
    uint8_t TestEventUINT8Multiacst_client_val                          = 0;
    std::shared_ptr<it_tc8::proxy::DutclientProxy> dutclientProxyFF00_2 = nullptr;
    std::shared_ptr<it_tc8::proxy::DutclientProxy> dutclientProxyFF00_3 = nullptr;
    std::shared_ptr<it_tc8::proxy::DutclientProxy> dutclientProxyFF00_4 = nullptr;
    ara::com::FindServiceHandle m_handleFF00_2;
    ara::com::FindServiceHandle m_handleFF00_3;
    ara::com::FindServiceHandle m_handleFF00_4;
    std::mutex m_proxy_mutex;
};

class DutserverFF01SkeletonImpl : public it_tc8::skeleton::DutserverFF01Skeleton
{
public:
    ~DutserverFF01SkeletonImpl()
    {
    }

    DutserverFF01SkeletonImpl(const ara::com::InstanceIdentifier& f_instance, uint16_t _instanceid)
        : it_tc8::skeleton::DutserverFF01Skeleton(f_instance)
    {
        instanceid                      = _instanceid;
        TestFieldUINT8_val.resVal_uint8 = 0;
    }

    void init(uint16_t start)
    {
        std::this_thread::sleep_for(std::chrono::seconds(start));
        this->TestFieldUINT8.RegisterGetHandler([&]() {
            INFO_PRINTF("#### dutserverFF01_%d TestFieldUINT8.RegisterGetHandler() return_value: %d \n",
                        instanceid,
                        TestFieldUINT8_val.resVal_uint8);
            ara::core::Promise<StructTestUint8> promise;
            promise.set_value(TestFieldUINT8_val);
            return promise.get_future();
        });
        this->TestFieldUINT8.RegisterSetHandler([&](const StructTestUint8& val) {
            INFO_PRINTF("#### dutserverFF01_%d TestFieldUINT8.RegisterSetHandler(value: %d ) \n",
                        instanceid,
                        val.resVal_uint8);
            ara::core::Promise<StructTestUint8> promise;
            TestFieldUINT8_val = val;
            promise.set_value(std::move(val));
            return promise.get_future();
        });
        this->TestFieldUINT8.Update(TestFieldUINT8_val);
        INFO_PRINTF("#### dutserverFF01_%d-OfferService \n", instanceid);
        this->OfferService();
    }

    void deinit(uint16_t start)
    {
        std::this_thread::sleep_for(std::chrono::seconds(start));
        INFO_PRINTF("#### dutserverFF01_%d-StopOfferService \n", instanceid);
        this->StopOfferService();
    }

    /* deployed someip metod */
    void triggerEventUINT8(uint16_t start, uint16_t duration, uint16_t debounceTime) override
    {
        start        = CheckChangeByteOrder(start, sizeof(start));
        duration     = CheckChangeByteOrder(duration, sizeof(duration));
        debounceTime = CheckChangeByteOrder(debounceTime, sizeof(debounceTime));

        INFO_PRINTF("#### dutserverFF01_%d-triggerEventUINT8(start: %d, duration: %d, debounceTime: %d) \n",
                    instanceid,
                    start,
                    duration,
                    debounceTime);
        std::this_thread::sleep_for(std::chrono::seconds(start));
        std::chrono::system_clock::time_point t0 = std::chrono::system_clock::now();
        std::int64_t diff                        = 0;

        INFO_PRINTF("------------------dutserverFF01_%d-TestEventUINT8.Send(value: %d)----------------- \n",
                    instanceid,
                    TestEventUINT8_val);
        this->TestEventUINT8.Send(TestEventUINT8_val++);

        while (diff < duration)
        {
            std::this_thread::sleep_for(std::chrono::seconds(debounceTime));
            INFO_PRINTF("------------------dutserverFF01_%d-TestEventUINT8.Send(value: %d)----------------- \n",
                        instanceid,
                        TestEventUINT8_val);
            this->TestEventUINT8.Send(TestEventUINT8_val++);
            diff = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now() - t0).count();
        }
    }

    void triggerEventUINT8Multicast(uint16_t start, uint16_t duration, uint16_t debounceTime) override
    {
        start        = CheckChangeByteOrder(start, sizeof(start));
        duration     = CheckChangeByteOrder(duration, sizeof(duration));
        debounceTime = CheckChangeByteOrder(debounceTime, sizeof(debounceTime));

        INFO_PRINTF("#### dutserverFF01_%d-triggerEventUINT8Multicast(start: %d, duration: %d, debounceTime: %d) \n",
                    instanceid,
                    start,
                    duration,
                    debounceTime);
        std::this_thread::sleep_for(std::chrono::seconds(start));
        std::chrono::system_clock::time_point t0 = std::chrono::system_clock::now();
        std::int64_t diff                        = 0;

        INFO_PRINTF("------------------dutserverFF01_%d--EventUINT8Multicast.Send(value: %d)----------------- \n",
                    instanceid,
                    TestEventUINT8Multicast_val);
        this->TestEventUINT8Multicast.Send(TestEventUINT8Multicast_val++);

        while (diff < duration)
        {
            std::this_thread::sleep_for(std::chrono::seconds(debounceTime));
            INFO_PRINTF("------------------dutserverFF01_%d--EventUINT8Multicast.Send(value: %d)----------------- \n",
                        instanceid,
                        TestEventUINT8Multicast_val);
            this->TestEventUINT8Multicast.Send(TestEventUINT8Multicast_val++);
            diff = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now() - t0).count();
        }
    }

    uint16_t instanceid;
    StructTestUint8 TestFieldUINT8_val;
    uint8_t TestEventUINT8_val          = 0;
    uint8_t TestEventUINT8Multicast_val = 0;
};

class DutserverFF02SkeletonImpl : public it_tc8::skeleton::DutserverFF02Skeleton
{
public:
    ~DutserverFF02SkeletonImpl()
    {
    }

    DutserverFF02SkeletonImpl(const ara::com::InstanceIdentifier& f_instance, uint16_t _instanceid)
        : it_tc8::skeleton::DutserverFF02Skeleton(f_instance)
    {
        instanceid                 = _instanceid;
        TestFieldUINT8Reliable_val = 0;
    }

    void init(uint16_t start)
    {
        std::this_thread::sleep_for(std::chrono::seconds(start));
        this->TestFieldUINT8Reliable.RegisterGetHandler([&]() {
            INFO_PRINTF("#### dutserverFF02_%d TestFieldUINT8Reliable.RegisterGetHandler() return_value: %d \n",
                        instanceid,
                        TestFieldUINT8Reliable_val);
            ara::core::Promise<std::uint8_t> promise;
            promise.set_value(TestFieldUINT8Reliable_val);
            return promise.get_future();
        });
        this->TestFieldUINT8Reliable.RegisterSetHandler([&](const uint8_t& val) {
            INFO_PRINTF("#### dutserverFF02_%d TestFieldUINT8Reliable.RegisterSetHandler(value: %d) \n",
                        instanceid,
                        val);
            ara::core::Promise<std::uint8_t> promise;
            TestFieldUINT8Reliable_val = val;
            promise.set_value(std::move(val));
            return promise.get_future();
        });
        this->TestFieldUINT8Reliable.Update(TestFieldUINT8Reliable_val);
        INFO_PRINTF("#### dutserverFF02_%d-OfferService \n", instanceid);
        this->OfferService();
    }

    void deinit(uint16_t start)
    {
        std::this_thread::sleep_for(std::chrono::seconds(start));
        INFO_PRINTF("#### dutserverFF02_%d-StopOfferService \n", instanceid);
        this->StopOfferService();
    }

    /* deployed someip metod */
    void triggerEventUINT8Reliable(uint16_t start, uint16_t duration, uint16_t debounceTime) override
    {
        start        = CheckChangeByteOrder(start, sizeof(start));
        duration     = CheckChangeByteOrder(duration, sizeof(duration));
        debounceTime = CheckChangeByteOrder(debounceTime, sizeof(debounceTime));

        INFO_PRINTF("#### dutserverFF02_%d-triggerEventUINT8Reliable(start: %d, duration: %d, debounceTime: %d) \n",
                    instanceid,
                    start,
                    duration,
                    debounceTime);
        std::this_thread::sleep_for(std::chrono::seconds(start));
        std::chrono::system_clock::time_point t0 = std::chrono::system_clock::now();
        std::int64_t diff                        = 0;

        INFO_PRINTF("------------------dutserverFF02_%d-EventUINT8Reliable.Send(value: %d)----------------- \n",
                    instanceid,
                    TestEventUINT8Reliable_val);
        this->TestEventUINT8Reliable.Send(TestEventUINT8Reliable_val++);

        while (diff < duration)
        {
            std::this_thread::sleep_for(std::chrono::seconds(debounceTime));
            INFO_PRINTF("------------------dutserverFF02_%d-EventUINT8Reliable.Send(value: %d)----------------- \n",
                        instanceid,
                        TestEventUINT8Reliable_val);
            this->TestEventUINT8Reliable.Send(TestEventUINT8Reliable_val++);
            diff = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now() - t0).count();
        }
    }
    uint8_t TestFieldUINT8Reliable_val;
    uint16_t instanceid;
    uint8_t TestEventUINT8Reliable_val = 0;
};

class DutserverFFF0SkeletonImpl : public it_tc8::skeleton::DutserverFFF0Skeleton
{
public:
    ~DutserverFFF0SkeletonImpl()
    {
    }

    DutserverFFF0SkeletonImpl(const ara::com::InstanceIdentifier& f_instance)
        : it_tc8::skeleton::DutserverFFF0Skeleton(f_instance)
    {
        ServerActiveSetting setting;
        setting.active = ServerActive::Deactivating;
        setting.start  = 0;
        serverActiveSettingMap.insert(std::make_pair(skeleton_key(0xff00, 0x0001), setting));
        serverActiveSettingMap.insert(std::make_pair(skeleton_key(0xff01, 0x0001), setting));
        serverActiveSettingMap.insert(std::make_pair(skeleton_key(0xff01, 0x0002), setting));
        serverActiveSettingMap.insert(std::make_pair(skeleton_key(0xff02, 0x0001), setting));
        serverActiveSettingMap.insert(std::make_pair(skeleton_key(0xff02, 0x0002), setting));
        serverActiveSettingMap.insert(std::make_pair(skeleton_key(0xff10, 0x0001), setting));
    }

    /* deployed someip metod */
    void ServerServiceActive(uint16_t serviceId, uint16_t instanceID, uint16_t start) override
    {
        serviceId  = CheckChangeByteOrder(serviceId, sizeof(serviceId));
        instanceID = CheckChangeByteOrder(instanceID, sizeof(instanceID));
        start      = CheckChangeByteOrder(start, sizeof(start));

        INFO_PRINTF("#### dutserverFFF0_%d-ServerServiceActive(serviceid: %d, instanceID: %d, start: %d) \n",
                    instanceID,
                    serviceId,
                    instanceID,
                    start);
        ServerActiveSetting setting;
        if (serverActiveSettingMap[skeleton_key(serviceId, instanceID)].active == ServerActive::Deactivating)
        {
            setting.active                                              = ServerActive::Activate;
            setting.start                                               = start;
            serverActiveSettingMap[skeleton_key(serviceId, instanceID)] = setting;
        }
    }

    void ServerServiceDeactive(uint16_t serviceId, uint16_t instanceID, uint16_t start) override
    {
        serviceId  = CheckChangeByteOrder(serviceId, sizeof(serviceId));
        instanceID = CheckChangeByteOrder(instanceID, sizeof(instanceID));
        start      = CheckChangeByteOrder(start, sizeof(start));

        INFO_PRINTF("#### dutserverFFF0_%d-ServerServicDeactive(serviceid: %d, instanceID: %d, start: %d) \n",
                    instanceID,
                    serviceId,
                    instanceID,
                    start);
        if (serviceId == 0xFFFF)
        {
            INFO_PRINTF("#### Exit DUT\n");
            g_rx_killswitch = 2;
            return;
        }
        ServerActiveSetting setting;
        if (serverActiveSettingMap[skeleton_key(serviceId, instanceID)].active == ServerActive::Activating)
        {
            setting.active                                              = ServerActive::Deactivate;
            setting.start                                               = start;
            serverActiveSettingMap[skeleton_key(serviceId, instanceID)] = setting;
        }
    }

    void ReleaseIPAddress(string ifName, uint16_t duration, uint8_t reqVal_Uint8) override
    {
        duration     = CheckChangeByteOrder(duration, sizeof(duration));
        reqVal_Uint8 = CheckChangeByteOrder(reqVal_Uint8, sizeof(reqVal_Uint8));
        INFO_PRINTF("#### dutserverFFF0_1-ReleaseIPAddress(ifName: %s, duration: %d, reqVal_Uint8: %d) \n",
                    ifName.c_str(),
                    duration,
                    reqVal_Uint8);

        // Show ipconfig
        std::string command = "sh /opt/shared_folder/ifconfig.sh show " + std::string(ifName.c_str());
        if (system(command.c_str()) != 0)
        {
            INFO_PRINTF("#### The interface specified by the argument ifName does not exist\n");
            return;
        }

        // ifconfig down
        release_ipaddress_flag = true;
        command                = "sh /opt/shared_folder/ifconfig.sh down " + std::string(ifName.c_str());
        if (system(command.c_str()) != 0)
        {
            INFO_PRINTF("#### Failed to release the IP address\n");
        }
        else
        {
            // After releasing the IP address, if reqVal_Uint8 is not 0, call echoUINT8
            if (reqVal_Uint8 != 0)
            {
                ClientControllerSetting setting;
                auto key = proxy_key(ClientID_FF00_2, ClientController::Method);
                if (clientControllerSettingMap.find(key) == clientControllerSettingMap.end())
                {
                    INFO_PRINTF("#### dutclient call echoUINT8\n");
                    setting.val_uint8               = reqVal_Uint8;
                    clientControllerSettingMap[key] = setting;
                }
            }
            // If reqVal_Uint8 is not 0, reassign the IP address after duration(s)
            if (duration != 0)
            {
                std::this_thread::sleep_for(std::chrono::seconds(duration));
                command = "sh /opt/shared_folder/ifconfig.sh up " + std::string(ifName.c_str());
                if (system(command.c_str()) != 0)
                {
                    INFO_PRINTF("#### Failed to reassignment the IP address\n");
                }
                release_ipaddress_flag = false;
            }
        }
    }

    void RequestRPC_echoUINT8(uint8_t reqVal_Uint8, uint8_t dummy) override
    {
        reqVal_Uint8 = CheckChangeByteOrder(reqVal_Uint8, sizeof(reqVal_Uint8));
        dummy        = CheckChangeByteOrder(dummy, sizeof(dummy));

        INFO_PRINTF("#### dutserverFFF0_1-RequestRPC_echoUINT8(reqVal_Uint8: %d, dummy: %d) \n", reqVal_Uint8, dummy);

        ClientControllerSetting setting;
        auto key = proxy_key(ClientID_FF00_2, ClientController::Method);
        if (clientControllerSettingMap.find(key) == clientControllerSettingMap.end())
        {
            setting.val_uint8               = reqVal_Uint8;
            clientControllerSettingMap[key] = setting;
        }
    }

    void RequestRPC_TestFieldUINT8_Getter(uint16_t timeout) override
    {
        timeout = CheckChangeByteOrder(timeout, sizeof(timeout));
        INFO_PRINTF("#### dutserverFFF0_1-RequestRPC_TestFieldUINT8_Getter(timeout: %d) \n", timeout);

        ClientControllerSetting setting;
        auto key = proxy_key(ClientID_FF00_2, ClientController::FieldGet);
        if (clientControllerSettingMap.find(key) == clientControllerSettingMap.end())
        {
            setting.timeout                 = timeout;
            clientControllerSettingMap[key] = setting;
        }
    }

    void RequestRPC_TestFieldUINT8_Setter(uint8_t reqVal_Uint8, uint8_t dummy) override
    {
        reqVal_Uint8 = CheckChangeByteOrder(reqVal_Uint8, sizeof(reqVal_Uint8));
        dummy        = CheckChangeByteOrder(dummy, sizeof(dummy));

        INFO_PRINTF("#### dutserverFFF0_1-RequestRPC_TestFieldUINT8_Setter(reqVal_Uint8: %d, dummy: %d) \n",
                    reqVal_Uint8,
                    dummy);

        ClientControllerSetting setting;
        auto key = proxy_key(ClientID_FF00_2, ClientController::FieldSet);
        if (clientControllerSettingMap.find(key) == clientControllerSettingMap.end())
        {
            setting.val_uint8               = reqVal_Uint8;
            clientControllerSettingMap[key] = setting;
        }
    }

    ara::core::Future<it_tc8::OutputStopReceiveRequest> StopReceiveRequest() override
    {
        // Stop receiving RPC requests(echoUINT8)
        INFO_PRINTF("#### dutserverFFF0_1-StopReceiveRequest()\n");
        stop_receiving_requests_flag = true;

        it_tc8::OutputStopReceiveRequest output;
        output.dummy = 0x00;

        ara::core::Promise<it_tc8::OutputStopReceiveRequest> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    ara::core::Future<it_tc8::OutputResumeReceiveRequest> ResumeReceiveRequest() override
    {
        // Resume receiving RPC requests(echoUINT8)
        INFO_PRINTF("#### dutserverFFF0_1-ResumeReceiveRequest()\n");
        stop_receiving_requests_flag = false;

        it_tc8::OutputResumeReceiveRequest output;
        output.dummy = 0x00;

        ara::core::Promise<it_tc8::OutputResumeReceiveRequest> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }

    void ClearEventQueue() override
    {
        INFO_PRINTF("#### dutserverFFF0_1-ClearEventQueue()\n");
        while (!event_que.empty())
        {
            event_que.pop();
        }
    }

    void dutserverFFF0QueueThread()
    {
        while (0 == g_rx_killswitch)
        {
            while ((!event_que.empty()) && (release_ipaddress_flag == false))
            {
                ServerSendData event_data = event_que.front();
                if (event_data.eventgroupId != 0)
                {
                    StructSubscribeDetectedFromClient data;
                    data.clientId     = event_data.clientId;
                    data.serviceId    = event_data.serviceId;
                    data.instanceId   = event_data.instanceId;
                    data.eventgroupId = event_data.eventgroupId;
                    auto send_result  = this->StopSubscribeDetectedFromClient.Send(data);

                    // If sending the event fails, the sending process continues.
                    if (!send_result.HasValue())
                    {
                        INFO_PRINTF("------------------dutserverfff0_1 StopSubscribeDetectedFromClient Resend failed "
                                    "with error: %s\n",
                                    send_result.Error());
                        continue;
                    }
                    else
                    {
                        INFO_PRINTF("------------------dutserverfff0_1 StopSubscribeDetectedFromClient Resend pass\n");
                    }
                }
                else
                {
                    StructServiceTestUint16 data;
                    data.clientId    = event_data.clientId;
                    data.serviceId   = event_data.serviceId;
                    data.instanceId  = event_data.instanceId;
                    auto send_result = this->StopUseServiceDetectedFromClient.Send(data);

                    // If sending the event fails, the sending process continues.
                    if (!send_result.HasValue())
                    {
                        INFO_PRINTF("------------------dutserverfff0_1 StopUseServiceDetectedFromClient Resend failed "
                                    "with error: %s\n",
                                    send_result.Error());
                        continue;
                    }
                    else
                    {
                        INFO_PRINTF("------------------dutserverfff0_1 StopUseServiceDetectedFromClient Resend pass\n");
                    }
                }
                event_que.pop();
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
};

static void sigHandler(int f_sig)
{
    std::ignore = f_sig;
    // caught SIGINT or SIGTERM, now exit gracefully
    g_rx_killswitch = 1;
}

void dutclientActivateThread(DutserverFF00SkeletonImpl* dutserver)
{
    dutserver->dutclientActivateThread();
}
void dutclientDeactivateThread(DutserverFF00SkeletonImpl* dutserver)
{
    dutserver->dutclientDeactivateThread();
}
void dutclientSubscribeEventGroupFF00_2Thread(DutserverFF00SkeletonImpl* dutserver)
{
    dutserver->dutclientSubscribeEventGroupFF00_2Thread();
}
void dutclientSubscribeEventGroupFF00_3Thread(DutserverFF00SkeletonImpl* dutserver)
{
    dutserver->dutclientSubscribeEventGroupFF00_3Thread();
}
void dutclientSubscribeEventGroupFF00_4Thread(DutserverFF00SkeletonImpl* dutserver)
{
    dutserver->dutclientSubscribeEventGroupFF00_4Thread();
}
void dutclientMethodThread(DutserverFF00SkeletonImpl* dutserver)
{
    dutserver->dutclientMethodThread();
}
void dutclientFieldThread(DutserverFF00SkeletonImpl* dutserver)
{
    dutserver->dutclientFieldThread();
}
void dutserverFFF0QueueThread(DutserverFFF0SkeletonImpl* dutserver)
{
    dutserver->dutserverFFF0QueueThread();
}
void Loop()
{
    bool first_flag = true;
    DutserverFF00SkeletonImpl dutserverFF00_1(Instance1, 0x0001);
    DutserverFF00SkeletonImpl dutserverFF00_18(Instance18, 0x0012);
    DutserverFF00SkeletonImpl dutserverFF00_19(Instance19, 0x0013);
    DutserverFF01SkeletonImpl dutserverFF01_1(Instance1, 0x0001);
    DutserverFF01SkeletonImpl dutserverFF01_2(Instance2, 0x0002);
    DutserverFF02SkeletonImpl dutserverFF02_1(Instance1, 0x0001);
    DutserverFF02SkeletonImpl dutserverFF02_2(Instance2, 0x0002);
    DutserverFF10SkeletonImpl dutserverFF10_1(Instance1, 0x0001);
    DutserverFFF0SkeletonImpl dutserverFFF0_1(Instance1);
    INFO_PRINTF("#### dutserverFFF0_1-OfferService \n");
    dutserverFFF0_1.OfferService();

    std::thread dutclientActivate(dutclientActivateThread, &dutserverFF00_1);
    std::thread dutclientDeactivate(dutclientDeactivateThread, &dutserverFF00_1);
    std::thread dutclientSubscribeEventGroupFF00_2(dutclientSubscribeEventGroupFF00_2Thread, &dutserverFF00_1);
    std::thread dutclientSubscribeEventGroupFF00_3(dutclientSubscribeEventGroupFF00_3Thread, &dutserverFF00_1);
    std::thread dutclientSubscribeEventGroupFF00_4(dutclientSubscribeEventGroupFF00_4Thread, &dutserverFF00_1);
    std::thread dutclientMethod(dutclientMethodThread, &dutserverFF00_1);
    std::thread dutclientField(dutclientFieldThread, &dutserverFF00_1);
    std::thread dutserverFFF0Queue(dutserverFFF0QueueThread, &dutserverFFF0_1);

    while (0 == g_rx_killswitch)
    {
        bool skeleton_active = false;

        decltype(serverActiveSettingMap)::iterator it_ff00_1 = serverActiveSettingMap.find(skeleton_key(0xff00, 0x0001));
        if (it_ff00_1 != serverActiveSettingMap.end())
        {
            if (it_ff00_1->second.active == ServerActive::Activate)
            {
                dutserverFF00_1.init(it_ff00_1->second.start);
                it_ff00_1->second.active = ServerActive::Activating;
            }
            else if (it_ff00_1->second.active == ServerActive::Deactivate)
            {
                dutserverFF00_1.deinit(it_ff00_1->second.start);
                it_ff00_1->second.active = ServerActive::Deactivating;
            }
            else if (it_ff00_1->second.active == ServerActive::Activating)
            {
                if (first_flag)
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
                    INFO_PRINTF("#### dutserverFFF0_%d-InterfaceVersion(data: %d) \n",
                                dutserverFF00_1.InterfaceVersion_val);
                    dutserverFF00_1.InterfaceVersion.Update(dutserverFF00_1.InterfaceVersion_val);
                    first_flag = false;
                }
                dutserverFF00_1.TestFieldUINT8.Update(dutserverFF00_1.TestFieldUINT8_val);
                dutserverFF00_1.TestFieldUINT8Array.Update(dutserverFF00_1.TestFieldUINT8Array_val);
                dutserverFF00_1.TestFieldUINT8Reliable.Update(dutserverFF00_1.TestFieldUINT8Reliable_val);
                skeleton_active = true;
            }
        }

        decltype(serverActiveSettingMap)::iterator it_ff00_18 = serverActiveSettingMap.find(
            skeleton_key(0xff00, 0x0012));
        if (it_ff00_18 != serverActiveSettingMap.end())
        {
            if (it_ff00_18->second.active == ServerActive::Activate)
            {
                dutserverFF00_18.init(it_ff00_18->second.start);
                it_ff00_18->second.active = ServerActive::Activating;
            }
            else if (it_ff00_18->second.active == ServerActive::Deactivate)
            {
                dutserverFF00_18.deinit(it_ff00_18->second.start);
                it_ff00_18->second.active = ServerActive::Deactivating;
            }
        }

        decltype(serverActiveSettingMap)::iterator it_ff00_19 = serverActiveSettingMap.find(
            skeleton_key(0xff00, 0x0013));
        if (it_ff00_19 != serverActiveSettingMap.end())
        {
            if (it_ff00_19->second.active == ServerActive::Activate)
            {
                dutserverFF00_19.init(it_ff00_19->second.start);
                it_ff00_19->second.active = ServerActive::Activating;
            }
            else if (it_ff00_19->second.active == ServerActive::Deactivate)
            {
                dutserverFF00_19.deinit(it_ff00_19->second.start);
                it_ff00_19->second.active = ServerActive::Deactivating;
            }
        }

        decltype(serverActiveSettingMap)::iterator it_ff01_1 = serverActiveSettingMap.find(skeleton_key(0xff01, 0x0001));
        if (it_ff01_1 != serverActiveSettingMap.end())
        {
            if (it_ff01_1->second.active == ServerActive::Activate)
            {
                dutserverFF01_1.init(it_ff01_1->second.start);
                it_ff01_1->second.active = ServerActive::Activating;
            }
            else if (it_ff01_1->second.active == ServerActive::Deactivate)
            {
                dutserverFF01_1.deinit(it_ff01_1->second.start);
                it_ff01_1->second.active = ServerActive::Deactivating;
            }
            else if (it_ff01_1->second.active == ServerActive::Activating)
            {
                dutserverFF01_1.TestFieldUINT8.Update(dutserverFF01_1.TestFieldUINT8_val);
                skeleton_active = true;
            }
        }

        decltype(serverActiveSettingMap)::iterator it_ff01_2 = serverActiveSettingMap.find(skeleton_key(0xff01, 0x0002));
        if (it_ff01_2 != serverActiveSettingMap.end())
        {
            if (it_ff01_2->second.active == ServerActive::Activate)
            {
                dutserverFF01_2.init(it_ff01_2->second.start);
                it_ff01_2->second.active = ServerActive::Activating;
            }
            else if (it_ff01_2->second.active == ServerActive::Deactivate)
            {
                dutserverFF01_2.deinit(it_ff01_2->second.start);
                it_ff01_2->second.active = ServerActive::Deactivating;
            }
            else if (it_ff01_2->second.active == ServerActive::Activating)
            {
                dutserverFF01_2.TestFieldUINT8.Update(dutserverFF01_2.TestFieldUINT8_val);
                skeleton_active = true;
            }
        }

        decltype(serverActiveSettingMap)::iterator it_ff02_1 = serverActiveSettingMap.find(skeleton_key(0xff02, 0x0001));
        if (it_ff02_1 != serverActiveSettingMap.end())
        {
            if (it_ff02_1->second.active == ServerActive::Activate)
            {
                dutserverFF02_1.init(it_ff02_1->second.start);
                it_ff02_1->second.active = ServerActive::Activating;
            }
            else if (it_ff02_1->second.active == ServerActive::Deactivate)
            {
                dutserverFF02_1.deinit(it_ff02_1->second.start);
                it_ff02_1->second.active = ServerActive::Deactivating;
            }
            else if (it_ff02_1->second.active == ServerActive::Activating)
            {
                dutserverFF02_1.TestFieldUINT8Reliable.Update(dutserverFF02_1.TestFieldUINT8Reliable_val);
                skeleton_active = true;
            }
        }
        decltype(serverActiveSettingMap)::iterator it_ff02_2 = serverActiveSettingMap.find(skeleton_key(0xff02, 0x0002));
        if (it_ff02_2 != serverActiveSettingMap.end())
        {
            if (it_ff02_2->second.active == ServerActive::Activate)
            {
                dutserverFF02_2.init(it_ff02_2->second.start);
                it_ff02_2->second.active = ServerActive::Activating;
            }
            else if (it_ff02_2->second.active == ServerActive::Deactivate)
            {
                dutserverFF02_2.deinit(it_ff02_2->second.start);
                it_ff02_2->second.active = ServerActive::Deactivating;
            }
            else if (it_ff02_2->second.active == ServerActive::Activating)
            {
                dutserverFF02_2.TestFieldUINT8Reliable.Update(dutserverFF02_2.TestFieldUINT8Reliable_val);
                skeleton_active = true;
            }
        }

        decltype(serverActiveSettingMap)::iterator it_ff10_1 = serverActiveSettingMap.find(skeleton_key(0xff10, 0x0001));
        if (it_ff10_1 != serverActiveSettingMap.end())
        {
            if (it_ff10_1->second.active == ServerActive::Activate)
            {
                dutserverFF10_1.init(it_ff10_1->second.start);
                it_ff10_1->second.active = ServerActive::Activating;
            }
            else if (it_ff10_1->second.active == ServerActive::Deactivate)
            {
                dutserverFF10_1.deinit(it_ff10_1->second.start);
                it_ff10_1->second.active = ServerActive::Deactivating;
            }
            else if (it_ff10_1->second.active == ServerActive::Activating)
            {
                skeleton_active = true;
            }
        }

        // Send Event: StartSubscribeDetectedFromClient
        decltype(serverSendDataMap)::iterator it_fff0_1_9002 = serverSendDataMap.find(0x9002);
        if (it_fff0_1_9002 != serverSendDataMap.end())
        {
            StructSubscribeDetectedFromClient data;
            data.clientId     = it_fff0_1_9002->second.clientId;
            data.serviceId    = it_fff0_1_9002->second.serviceId;
            data.instanceId   = it_fff0_1_9002->second.instanceId;
            data.eventgroupId = it_fff0_1_9002->second.eventgroupId;

            INFO_PRINTF("------------------dutserverfff0_1 StartSubscribeDetectedFromClient.Send(clientId: %d, "
                        "serviceId: %d, instanceId: %d, eventgroupId: %d)----------------- \n",
                        data.clientId,
                        data.serviceId,
                        data.instanceId,
                        data.eventgroupId);
            dutserverFFF0_1.StartSubscribeDetectedFromClient.Send(data);
            serverSendDataMap.erase(0x9002);
        }

        // Send Event: StopSubscribeDetectedFromClient
        decltype(serverSendDataMap)::iterator it_fff0_1_9003 = serverSendDataMap.find(0x9003);
        if (it_fff0_1_9003 != serverSendDataMap.end())
        {
            StructSubscribeDetectedFromClient data;
            data.clientId     = it_fff0_1_9003->second.clientId;
            data.serviceId    = it_fff0_1_9003->second.serviceId;
            data.instanceId   = it_fff0_1_9003->second.instanceId;
            data.eventgroupId = it_fff0_1_9003->second.eventgroupId;

            INFO_PRINTF("------------------dutserverfff0_1 StopSubscribeDetectedFromClient.Send(clientId: %d, "
                        "serviceId: %d, instanceId: %d, eventgroupId: %d)----------------- \n",
                        data.clientId,
                        data.serviceId,
                        data.instanceId,
                        data.eventgroupId);
            dutserverFFF0_1.StopSubscribeDetectedFromClient.Send(data);

            // If release_ipaddress_flag equal true(eth0 down), copy the event to the queue
            if (release_ipaddress_flag == true)
            {
                INFO_PRINTF(
                    "------------------dutserverfff0_1 StopSubscribeDetectedFromClient: copy the event to the queue\n");
                event_que.push(it_fff0_1_9003->second);
            }
            serverSendDataMap.erase(0x9003);
        }

        // Send Event: StartUseServiceDetectedFromClient
        decltype(serverSendDataMap)::iterator it_fff0_1_9004 = serverSendDataMap.find(0x9004);
        if (it_fff0_1_9004 != serverSendDataMap.end())
        {
            StructServiceTestUint16 data;
            data.clientId   = it_fff0_1_9004->second.clientId;
            data.serviceId  = it_fff0_1_9004->second.serviceId;
            data.instanceId = it_fff0_1_9004->second.instanceId;

            INFO_PRINTF("------------------dutserverfff0_1 StartUseServiceDetectedFromClient.Send(clientId: %d, "
                        "serviceId: %d, instanceId: %d)----------------- \n",
                        data.clientId,
                        data.serviceId,
                        data.instanceId);
            dutserverFFF0_1.StartUseServiceDetectedFromClient.Send(data);
            serverSendDataMap.erase(0x9004);
        }

        // Send Event: StopUseServiceDetectedFromClient
        decltype(serverSendDataMap)::iterator it_fff0_1_9005 = serverSendDataMap.find(0x9005);
        if (it_fff0_1_9005 != serverSendDataMap.end())
        {
            StructServiceTestUint16 data;
            data.clientId   = it_fff0_1_9005->second.clientId;
            data.serviceId  = it_fff0_1_9005->second.serviceId;
            data.instanceId = it_fff0_1_9005->second.instanceId;

            INFO_PRINTF("------------------dutserverfff0_1 StopUseServiceDetectedFromClient.Send(clientId: %d, "
                        "serviceId: %d, instanceId: %d)----------------- \n",
                        data.clientId,
                        data.serviceId,
                        data.instanceId);
            dutserverFFF0_1.StopUseServiceDetectedFromClient.Send(data);

            // If release_ipaddress_flag equal true(eth0 down), copy the event to the queue
            if (release_ipaddress_flag == true)
            {
                INFO_PRINTF("------------------dutserverfff0_1 StopUseServiceDetectedFromClient: copy the event to the "
                            "queue\n");
                event_que.push(it_fff0_1_9005->second);
            }
            serverSendDataMap.erase(0x9005);
        }

        // Send Event: RPCTimeoutDetectedFromClient
        decltype(serverSendDataMap)::iterator it_fff0_1_9006 = serverSendDataMap.find(0x9006);
        if (it_fff0_1_9006 != serverSendDataMap.end())
        {
            StructRPCTimeoutTestUint16 data;
            data.clientId  = it_fff0_1_9006->second.clientId;
            data.serviceId = it_fff0_1_9006->second.serviceId;
            data.methodId  = it_fff0_1_9006->second.methodId;

            INFO_PRINTF("------------------dutserverfff0_1 RPCTimeoutDetectedFromClient.Send(clientId: %d, serviceId: "
                        "%d, methodId: %d)----------------- \n",
                        data.clientId,
                        data.serviceId,
                        data.methodId);
            dutserverFFF0_1.RPCTimeoutDetectedFromClient.Send(data);
            serverSendDataMap.erase(0x9006);
        }

        if (skeleton_active)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
        else
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    dutclientActivate.join();
    dutclientDeactivate.join();
    dutclientSubscribeEventGroupFF00_2.join();
    dutclientSubscribeEventGroupFF00_3.join();
    dutclientSubscribeEventGroupFF00_4.join();
    dutclientMethod.join();
    dutclientField.join();
    dutserverFFF0Queue.join();
}

int main(int, char*[])
{
    ara::core::Result<void> rt;
    rt = ara::core::Initialize();
    if (!rt.HasValue())
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << std::endl;
        return 1;
    }

    // register sigHandler for SIGINT and SIGTERM
    struct sigaction act;
    sigemptyset(&act.sa_mask);
    act.sa_handler = sigHandler;
    act.sa_flags   = 0;
    if (-1 == sigaction(SIGINT, &act, NULL))
    {
        LOG_ERR("Calling sigaction() failed");
        exit(EXIT_FAILURE);
    }

    if (-1 == sigaction(SIGTERM, &act, NULL))
    {
        LOG_ERR("Calling sigaction() failed");
        exit(EXIT_FAILURE);
    }
    log_init();

    // initialize runtime and connect to RouDi
    ara::Runtime::GetInstance(MQ_APP_NAME);

    std::thread runner(Loop);
    runner.join();
    ara::core::Deinitialize();
    return (EXIT_SUCCESS);
}
