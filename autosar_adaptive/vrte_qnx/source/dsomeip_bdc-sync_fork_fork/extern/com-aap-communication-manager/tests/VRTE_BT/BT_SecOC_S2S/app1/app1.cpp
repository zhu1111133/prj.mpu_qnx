
#include "ac3log/simplelogger.hpp"
#include "ara/com/testing/test_secocs2s_proxy.h"
#include "ara/com/testing/test_secocs2s_skeleton.h"
#include "ara/runtime.h"
#include "client_sock_utils.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include <signal.h>

#define MQ_APP_NAME "/app1" /* unique identifier */

using skeleton = ara::com::testing::skeleton::Test_SecOCS2SSkeleton;
using proxy    = ara::com::testing::proxy::Test_SecOCS2SProxy;

pipc::utils::Semaphore sem{0, false};

static void sigHandler(int)
{
    sem.post();
}

void WaitForEvents()
{
    // This is used just for app start synchronization.
    // When the ClientSock is created, it means that the scapy is ready to listen to someip messages.
    sock_utils::ClientSock("192.168.111.11", 5200);

    ara::com::InstanceIdentifier client19("SOMEIP:19");
    ara::com::InstanceIdentifier service20("SOMEIP:20");
    skeleton s2sSkeleton(service20);
    s2sSkeleton.OfferService();

    auto s2SProxy = GetProxy<proxy>(client19);
    if (s2SProxy == nullptr)
    {
        LOG_ERR("Failed to find S2S Proxy 19");
        exit(EXIT_FAILURE);
    }

    s2SProxy->primitiveEvent.SetReceiveHandler([&]() {
        s2SProxy->primitiveEvent.GetNewSamples([&](const ara::com::SamplePtr<const uint8_t>& sample) {
            std::cout << "Received primitive event with value: " << static_cast<uint32_t>(*sample) << std::endl;
            // Send data back
            s2sSkeleton.primitiveEvent.Send(*sample);
        });
    });
    s2SProxy->structEvent.SetReceiveHandler([&]() {
        s2SProxy->structEvent.GetNewSamples([&](const ara::com::SamplePtr<const StructData>& sample) {
            std::cout << "Received struct event with value: " << static_cast<uint32_t>((*sample).Data1) << " "
                      << static_cast<uint32_t>((*sample).Data2) << std::endl;
            // Send data back
            s2sSkeleton.structEvent.Send(*sample);
        });
    });

    s2SProxy->primitiveEvent.Subscribe(1);
    s2SProxy->structEvent.Subscribe(1);
    WaitForEventSubscription(s2SProxy->primitiveEvent);
    WaitForEventSubscription(s2SProxy->structEvent);

    sem.wait();
}

int main(int, char**)
{
    // Register sigHandler for SIGINT and SIGTERM.
    if (signal(SIGINT, &sigHandler) == SIG_ERR)
    {
        exit(EXIT_FAILURE);
    }
    if (signal(SIGTERM, &sigHandler) == SIG_ERR)
    {
        exit(EXIT_FAILURE);
    }

    ara::Runtime::GetInstance(MQ_APP_NAME);

    WaitForEvents();

    return (EXIT_SUCCESS);
}
