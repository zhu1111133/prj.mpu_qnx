#include "Definitions.hpp"
#include "client_sock_utils.h"
#include "com/testing/bt/s2s/bt_s2s_serviceinterface_proxy.h"
#include "com/testing/bt/s2s/bt_s2s_serviceinterface_skeleton.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#define MQ_APP_NAME "/app1" /* unique identifier */

using skeleton = com::testing::bt::s2s::skeleton::BT_S2S_ServiceInterfaceSkeleton;
using proxy    = com::testing::bt::s2s::proxy::BT_S2S_ServiceInterfaceProxy;

template<typename ProxyEvent, typename SkeletonEvent, typename EventType>
void SetEventHandler(ProxyEvent& proxyEvent, SkeletonEvent& skeletonEvent, EventType& latestValue)
{
    proxyEvent.SetReceiveHandler([&]() {
        proxyEvent.GetNewSamples([&](const ara::com::SamplePtr<const EventType>& sample) {
            latestValue = *sample;
            // Send data back
            skeletonEvent.Send(*sample);
        });
    });
}

void WaitForEvents()
{
    sock_utils::ClientSock controlSocket("192.168.111.11", 5200);

    skeleton s2sSkeleton(skeletonInstance);
    s2sSkeleton.OfferService();

    auto s2SProxy = GetProxy<proxy>(proxyInstance);
    if (s2SProxy == nullptr)
    {
        LOG_ERR("Failed to find S2S Proxy");
        exit(EXIT_FAILURE);
    }

    uint8_t u8LatestValue;
    uint32_t u32LatestValue;
    int16_t i16LatestValue;
    int32_t i32LatestValue;
    Struct1 structLatestValue;
    arrayOf10 arrayLatestValue;
    StructE2E structE2ELatestValue;
    ara::com::e2e::ProfileCheckStatus latestE2EStatus{ara::com::e2e::ProfileCheckStatus::kCheckDisabled};

    std::cout << "SIZE OF: " << sizeof(structE2ELatestValue) << std::endl;

    SetEventHandler(s2SProxy->eventU8, s2sSkeleton.eventU8, u8LatestValue);
    SetEventHandler(s2SProxy->eventU32, s2sSkeleton.eventU32, u32LatestValue);
    SetEventHandler(s2SProxy->eventI16, s2sSkeleton.eventI16, i16LatestValue);
    SetEventHandler(s2SProxy->eventI32, s2sSkeleton.eventI32, i32LatestValue);
    SetEventHandler(s2SProxy->eventStruct, s2sSkeleton.eventStruct, structLatestValue);
    SetEventHandler(s2SProxy->eventArray, s2sSkeleton.eventArray, arrayLatestValue);

    s2SProxy->eventE2E.SetReceiveHandler([&]() {
        s2SProxy->eventE2E.GetNewSamples([&](const ara::com::SamplePtr<const StructE2E>& sample) {
            latestE2EStatus = sample.GetProfileCheckStatus();
            if (latestE2EStatus == ara::com::e2e::ProfileCheckStatus::kOk)
            {
                structE2ELatestValue = *sample;
                // Send data back
                s2sSkeleton.eventE2E.Send(*sample);
            }
        });
    });

    SubscribeEvents(s2SProxy->eventU8,
                    s2SProxy->eventU32,
                    s2SProxy->eventI16,
                    s2SProxy->eventI32,
                    s2SProxy->eventStruct,
                    s2SProxy->eventArray,
                    s2SProxy->eventE2E);

    while (true)
    {
        RequestType request;
        if (controlSocket.get_message(request) != 1)
        {
            break;
        }

        switch (request)
        {
        case kGetLatestU8:
            controlSocket.send_message(u8LatestValue);
            break;
        case kGetLatestU32:
            controlSocket.send_message(u32LatestValue);
            break;
        case kGetLatestI16:
            controlSocket.send_message(i16LatestValue);
            break;
        case kGetLatestI32:
            controlSocket.send_message(i32LatestValue);
            break;
        case kGetLatestStruct:
            controlSocket.send_message(structLatestValue);
            break;
        case kGetLatestArray:
            controlSocket.send_message(arrayLatestValue);
            break;
        case kGetLatestStructE2E:
            controlSocket.send_message(structE2ELatestValue);
            break;
        case kGetSMState:
            controlSocket.send_message(s2SProxy->eventE2E.GetE2EStateMachineState());
            break;
        case kGetE2EStatus:
            controlSocket.send_message(latestE2EStatus);
            break;
        case kGetSMStateFromNonE2E:
            controlSocket.send_message(s2SProxy->eventU8.GetE2EStateMachineState());
            break;
        default:
            break;
        }
    }
}

int main(int, char**)
{
    ara::core::Initialize();

    ara::Runtime::GetInstance(MQ_APP_NAME);

    WaitForEvents();

    ara::core::Deinitialize();

    return 0;
}
