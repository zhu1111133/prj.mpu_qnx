
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/core/initialization.h"
#include "ara/runtime.h" // TODO is this the correct include path ??
#include "com/bosch/vrte/com/it/tc8/dutclient_proxy.h"
#include "com/bosch/vrte/com/it/tc8/dutserverff00_skeleton.h"
#include "com/bosch/vrte/com/it/tc8/dutserverff01_skeleton.h"
#include "com/bosch/vrte/com/it/tc8/dutserverff02_skeleton.h"
#include "com/bosch/vrte/com/it/tc8/dutserverfff0_skeleton.h"
#include "utils.h"

#include <chrono>
#include <map>
#include <memory>
#include <signal.h>
#include <thread>

#define MQ_APP_NAME "it_tc8_app2" /* unique identifier */
//#define ByteOrder

namespace it_tc8   = com::bosch::vrte::com::it::tc8;
using skeleton_key = std::tuple<uint16_t, uint16_t>;

enum class ClientController
{
    Activate,
    Deactivate,
    Subscribe,
};
struct ClientControllerSetting
{
    uint16_t start;
    uint16_t duration;
    uint16_t egid;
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

namespace
{
ara::com::InstanceIdentifier Instance1("SOMEIP:1");
ara::com::InstanceIdentifier Instance2("SOMEIP:2");
std::map<skeleton_key, ServerActiveSetting> serverActiveSettingMap;
std::map<ClientController, ClientControllerSetting> clientControllerSettingMap;
uint32_t g_rx_killswitch = 0;
} // namespace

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
#if 0
    void serviceAvailabilityCallback(ara::com::ServiceHandleContainer<it_tc8::proxy::DutclientProxy::HandleType> handles){
        if ((handles.size() > 0) && (dutclientProxy == nullptr)) {

            INFO_PRINTF("Found Instance %s from %lu items \n", static_cast<std::string>(handles[0].GetInstanceId()), handles.size());
            //dutclientProxy = std::make_shared<it_tc8::proxy::DutclientProxy>(handles[0]);
            dutclientProxy = new it_tc8::proxy::DutclientProxy(handles[0]);
            m_handle = 0xFFFFFFFF;
        }
    }
#endif
    void dutclientActivateThread()
    {
        while (0 == g_rx_killswitch)
        {
            if (clientControllerSettingMap.find(ClientController::Activate) != clientControllerSettingMap.end())
            {
                std::this_thread::sleep_for(
                    std::chrono::seconds(clientControllerSettingMap[ClientController::Activate].start));
                if (dutclientProxy == nullptr)
                {
                    ara::com::InstanceIdentifier srvidFF00Instance2("SOMEIP:2:65280");
                    INFO_PRINTF("#### dutclient clientServiceActivate");
                    dutclientProxy = AsyncFindProxyInTime<it_tc8::proxy::DutclientProxy>(srvidFF00Instance2,
                                                                                         m_handle,
                                                                                         120);
                }
                clientControllerSettingMap.erase(ClientController::Activate);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void dutclientDeactivateThread()
    {
        while (0 == g_rx_killswitch)
        {
            if (clientControllerSettingMap.find(ClientController::Deactivate) != clientControllerSettingMap.end())
            {
                std::this_thread::sleep_for(
                    std::chrono::seconds(clientControllerSettingMap[ClientController::Deactivate].start));
                if (dutclientProxy != nullptr)
                {
                    INFO_PRINTF("#### dutclient clientServiceDeactivate");
                    it_tc8::proxy::DutclientProxy::StopFindService(m_handle);
                    dutclientProxy = nullptr;
                }
                clientControllerSettingMap.erase(ClientController::Deactivate);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void dutclientSubscribeEventGroupThread()
    {
        while (0 == g_rx_killswitch)
        {
            if (clientControllerSettingMap.find(ClientController::Subscribe) != clientControllerSettingMap.end())
            {
                std::this_thread::sleep_for(
                    std::chrono::seconds(clientControllerSettingMap[ClientController::Subscribe].start));

                while (clientControllerSettingMap.find(ClientController::Activate) != clientControllerSettingMap.end())
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                }

                if (dutclientProxy != nullptr)
                {
                    uint16_t egid     = clientControllerSettingMap[ClientController::Subscribe].egid;
                    uint16_t duration = clientControllerSettingMap[ClientController::Subscribe].duration;
                    INFO_PRINTF("#### dutclient clientSubscribeEventGroup(egid: %d, duration: %d)", egid, duration);
                    switch (egid)
                    {
                    case 0x0000:
                        dutclientProxy->TestEventUINT8Reliable.SetReceiveHandler([this]() {
                            dutclientProxy->TestEventUINT8Reliable.GetNewSamples(
                                [this](ara::com::SamplePtr<std::uint8_t const> f) {
                                    TestEventUINT8Reliable_client_val = *f;
                                    INFO_PRINTF("#### dutclient TestEventUINT8Reliable(receive_value: %d)", *f);
                                },
                                1);
                        });

                        dutclientProxy->TestEventUINT8.SetReceiveHandler([this]() {
                            dutclientProxy->TestEventUINT8.GetNewSamples(
                                [this](ara::com::SamplePtr<StructTestUint8 const> f) {
                                    TestEventUINT8_client_val = f->resVal_uint8;
                                    INFO_PRINTF("#### dutclient TestEventUINT8(receive_value: %d)", f->resVal_uint8);
                                },
                                1);
                        });

                        dutclientProxy->TestEventUINT8Multicast.SetReceiveHandler([this]() {
                            dutclientProxy->TestEventUINT8Multicast.GetNewSamples(
                                [this](ara::com::SamplePtr<StructTestUint8 const> f) {
                                    TestEventUINT8Multiacst_client_val = f->resVal_uint8;
                                    INFO_PRINTF("#### dutclient TestEventUINT8Multicast(recieve_value: %d)",
                                                f->resVal_uint8);
                                },
                                1);
                        });

                        dutclientProxy->TestEventUINT8Reliable.Subscribe(1);
                        dutclientProxy->TestEventUINT8.Subscribe(1);
                        dutclientProxy->TestEventUINT8Multicast.Subscribe(1);
                        std::this_thread::sleep_for(std::chrono::seconds(duration));

                        dutclientProxy->TestEventUINT8Reliable.Unsubscribe();
                        dutclientProxy->TestEventUINT8.Unsubscribe();
                        dutclientProxy->TestEventUINT8Multicast.Unsubscribe();
                        break;
                    case 0x0002:
                        dutclientProxy->TestEventUINT8Reliable.SetReceiveHandler([this]() {
                            INFO_PRINTF("#### dutclient Call TestEventUINT8Reliable SetReceiveHandler");
                            auto result = dutclientProxy->TestEventUINT8Reliable.GetNewSamples(
                                [this](ara::com::SamplePtr<std::uint8_t const> f) {
                                    TestEventUINT8Reliable_client_val = *f;
                                    INFO_PRINTF("#### dutclient TestEventUINT8Reliable(receive_value: %d)", *f);
                                },
                                1);
                            if (((int)result.HasValue() == 0) || ((int)result.Value() == 0))
                            {
                                INFO_PRINTF("#### dutclient TestEventUINT8Reliable GetNewSamples fail");
                            }
                        });

                        dutclientProxy->TestEventUINT8Reliable.Subscribe(1);
                        std::this_thread::sleep_for(std::chrono::seconds(duration));

                        dutclientProxy->TestEventUINT8Reliable.Unsubscribe();
                        break;
                    case 0x0005:
                        dutclientProxy->TestEventUINT8.SetReceiveHandler([this]() {
                            INFO_PRINTF("#### dutclient Call TestEventUINT8 SetReceiveHandler");
                            auto result = dutclientProxy->TestEventUINT8.GetNewSamples(
                                [this](ara::com::SamplePtr<StructTestUint8 const> f) {
                                    TestEventUINT8_client_val = f->resVal_uint8;
                                    INFO_PRINTF("#### dutclient TestEventUINT8(receive_value: %d)", f->resVal_uint8);
                                },
                                1);
                            if (((int)result.HasValue() == 0) || ((int)result.Value() == 0))
                            {
                                INFO_PRINTF("#### dutclient TestEventUINT8Reliable GetNewSamples fail");
                            }
                        });

                        dutclientProxy->TestEventUINT8.Subscribe(1);
                        std::this_thread::sleep_for(std::chrono::seconds(duration));

                        dutclientProxy->TestEventUINT8.Unsubscribe();
                        break;
                    case 0x0006:
                        dutclientProxy->TestEventUINT8Multicast.SetReceiveHandler([this]() {
                            INFO_PRINTF("#### dutclient Call TestEventUINT8Multicast SetReceiveHandler");
                            auto result = dutclientProxy->TestEventUINT8Multicast.GetNewSamples(
                                [this](ara::com::SamplePtr<StructTestUint8 const> f) {
                                    TestEventUINT8Multiacst_client_val = f->resVal_uint8;
                                    INFO_PRINTF("#### dutclient TestEventUINT8Multicast(recieve_value: %d)",
                                                f->resVal_uint8);
                                },
                                1);
                            if (((int)result.HasValue() == 0) || ((int)result.Value() == 0))
                            {
                                INFO_PRINTF("#### dutclient TestEventUINT8Reliable GetNewSamples fail");
                            }
                        });

                        dutclientProxy->TestEventUINT8Multicast.Subscribe(1);
                        std::this_thread::sleep_for(std::chrono::seconds(duration));

                        dutclientProxy->TestEventUINT8Multicast.Unsubscribe();
                        break;
                    }
                }
                clientControllerSettingMap.erase(ClientController::Subscribe);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void clientServiceActivate(uint16_t start) override
    {
        start = CheckChangeByteOrder(start, sizeof(start));
        INFO_PRINTF("#### dutserverFF00_%d clientServiceActivate(activate_start: %d) \n", instanceid, start - 1);
        ClientControllerSetting setting;
        setting.start = (uint16_t)(start - 1);
        if (clientControllerSettingMap.find(ClientController::Activate) == clientControllerSettingMap.end())
        {
            clientControllerSettingMap[ClientController::Activate] = setting;
        }
    }

    void clientServiceDeactivate(uint16_t start) override
    {
        start = CheckChangeByteOrder(start, sizeof(start));
        INFO_PRINTF("#### dutserverFF00_%d clientServiceDeactivate(deactive_start: %d) \n", instanceid, start);
        ClientControllerSetting setting;
        setting.start = start;
        if (clientControllerSettingMap.find(ClientController::Deactivate) == clientControllerSettingMap.end())
        {
            clientControllerSettingMap[ClientController::Deactivate] = setting;
        }
    }

    void clientServiceSubscribeEventgroup(uint16_t start, uint16_t duration, uint16_t egid) override
    {
        start    = CheckChangeByteOrder(start, sizeof(start));
        duration = CheckChangeByteOrder(duration, sizeof(duration));
        egid     = CheckChangeByteOrder(egid, sizeof(egid));
        INFO_PRINTF("#### dutserverFF00_%d clientServiceSubscribeEventgroup(start: %d, duration: %d, egid: %d) \n",
                    instanceid,
                    start,
                    duration,
                    egid);
        ClientControllerSetting setting;
        setting.start    = start;
        setting.duration = duration;
        setting.egid     = egid;
        if (clientControllerSettingMap.find(ClientController::Subscribe) == clientControllerSettingMap.end())
        {
            clientControllerSettingMap[ClientController::Subscribe] = setting;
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

    ara::core::Future<it_tc8::OutputechoUINT8> echoUINT8(uint8_t reqVal_Uint8, uint8_t) override
    {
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

        it_tc8::OutputechoUINT8Array output;
        output.resValArray_Uint8 = reqValArray_Uint8;

        ara::core::Promise<it_tc8::OutputechoUINT8Array> promise;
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
            uint16_t tmp = (uint16_t)(uint16_tmp << i);
            if ((request_uint16 & tmp) == tmp)
            {
                response_uint16 = (uint16_t)(response_uint16 + (uint16_tmp << (bit_size - i - 1)));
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
    uint8_t TestFieldUINT8Reliable_val                            = 0;
    Uint8Array TestFieldUINT8Array_val                            = {0};
    uint8_t TestEventUINT8_val                                    = 0;
    uint8_t TestEventUINT8Array_val                               = 0;
    uint8_t TestEventUINT8E2E_val                                 = 0;
    uint8_t TestEventUINT8Reliable_val                            = 0;
    uint8_t TestEventUINT8Multiacst_val                           = 0;
    uint8_t TestEventUINT8_client_val                             = 0;
    uint8_t TestEventUINT8Reliable_client_val                     = 0;
    uint8_t TestEventUINT8Multiacst_client_val                    = 0;
    std::shared_ptr<it_tc8::proxy::DutclientProxy> dutclientProxy = nullptr;
    // it_tc8::proxy::DutclientProxy *dutclientProxy = nullptr;
    ara::com::FindServiceHandle m_handle;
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
        ServerActiveSetting setting;
        if (serverActiveSettingMap[skeleton_key(serviceId, instanceID)].active == ServerActive::Activating)
        {
            setting.active                                              = ServerActive::Deactivate;
            setting.start                                               = start;
            serverActiveSettingMap[skeleton_key(serviceId, instanceID)] = setting;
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
void dutclientSubscribeEventGroupThread(DutserverFF00SkeletonImpl* dutserver)
{
    dutserver->dutclientSubscribeEventGroupThread();
}
void Loop()
{
    bool first_flag = true;
    DutserverFF00SkeletonImpl dutserverFF00_1(Instance1, 0x0001);
    DutserverFF01SkeletonImpl dutserverFF01_1(Instance1, 0x0001);
    DutserverFF01SkeletonImpl dutserverFF01_2(Instance2, 0x0002);
    DutserverFF02SkeletonImpl dutserverFF02_1(Instance1, 0x0001);
    DutserverFF02SkeletonImpl dutserverFF02_2(Instance2, 0x0002);
    DutserverFFF0SkeletonImpl dutserverFFF0_1(Instance1);
    INFO_PRINTF("#### dutserverFFF0_1-OfferService \n");
    dutserverFFF0_1.OfferService();

    std::thread dutclientActivate(dutclientActivateThread, &dutserverFF00_1);
    std::thread dutclientDeactivate(dutclientDeactivateThread, &dutserverFF00_1);
    std::thread dutclientSubscribeEventGroup(dutclientSubscribeEventGroupThread, &dutserverFF00_1);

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
    dutclientSubscribeEventGroup.join();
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
