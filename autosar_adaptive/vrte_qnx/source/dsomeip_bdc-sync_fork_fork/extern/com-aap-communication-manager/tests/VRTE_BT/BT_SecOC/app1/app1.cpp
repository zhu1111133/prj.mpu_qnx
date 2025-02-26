#include "ac3log/simplelogger.hpp"
#include "ara/com/testing/test_secoc_proxy.h"
#include "ara/com/testing/test_secoc_skeleton.h"
#include "ara/runtime.h"
#include "client_sock_utils.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include <signal.h>

#define MQ_APP_NAME "/app1" /* unique identifier */

using skeleton = ara::com::testing::skeleton::Test_SecOCSkeleton;
using proxy    = ara::com::testing::proxy::Test_SecOCProxy;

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

    ara::com::InstanceIdentifier service19("SOMEIP:19");
    ara::com::InstanceIdentifier client20("SOMEIP:20");
    skeleton secocSkeleton(service19);
    secocSkeleton.OfferService();

    auto secocProxy = GetProxy<proxy>(client20);
    if (secocProxy == nullptr)
    {
        LOG_ERR("Failed to find SecOC Proxy 20");
        exit(EXIT_FAILURE);
    }

    secocProxy->tcpEvent.SetReceiveHandler([&]() {
        secocProxy->tcpEvent.GetNewSamples([&](const ara::com::SamplePtr<const uint8_t>& sample) {
            std::cout << "Received event with value: " << static_cast<uint32_t>(*sample) << std::endl;
            // Send data back
            secocSkeleton.tcpEvent.Send(*sample);
        });
    });
    secocProxy->udpUnicastEvent.SetReceiveHandler([&]() {
        secocProxy->udpUnicastEvent.GetNewSamples([&](const ara::com::SamplePtr<const uint8_t>& sample) {
            std::cout << "Received event with value: " << static_cast<uint32_t>(*sample) << std::endl;
            // Send data back
            secocSkeleton.udpUnicastEvent.Send(*sample);
        });
    });
    secocProxy->udpMulticastEvent.SetReceiveHandler([&]() {
        secocProxy->udpMulticastEvent.GetNewSamples([&](const ara::com::SamplePtr<const uint8_t>& sample) {
            std::cout << "Received event with value: " << static_cast<uint32_t>(*sample) << std::endl;
            // Send data back
            secocSkeleton.udpMulticastEvent.Send(*sample);
        });
    });

    secocProxy->tcpEvent.Subscribe(1);
    secocProxy->udpUnicastEvent.Subscribe(1);
    secocProxy->udpMulticastEvent.Subscribe(1);
    WaitForEventSubscription(secocProxy->tcpEvent);
    WaitForEventSubscription(secocProxy->udpUnicastEvent);
    WaitForEventSubscription(secocProxy->udpMulticastEvent);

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
