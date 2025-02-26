#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "com/bosch/vrte/com/it/short_interval/opstatenotifier_proxy.h"
#include "com/bosch/vrte/com/it/short_interval/vectordataeventtcp_proxy.h"
#include "com/bosch/vrte/com/it/short_interval/vectordataeventtcp_skeleton.h"
#include "com/bosch/vrte/com/it/short_interval/vectordataeventudp_proxy.h"
#include "com/bosch/vrte/com/it/short_interval/vectordataeventudp_skeleton.h"
#include "utils.h"

#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

#define MQ_APP_NAME "/app2"

namespace it_short_interval  = com::bosch::vrte::com::it::short_interval;
const uint32_t ProxyFindTime = 20;
std::atomic_bool killApp{false};

template<typename Skeleton_t, typename Proxy_t, typename Data_t>
class EventHandler
{
public:
    EventHandler(const char* SenderInstanceId, const char* RecvInstanceId)
    {
        /* Offer skeleton for Event of VecotrData_t (aka vector<uint8_t>) */
        ara::com::InstanceIdentifier VectorDataEventSkeletonInstance(SenderInstanceId);
        VectorDataEventSkeleton = std::make_unique<Skeleton_t>(VectorDataEventSkeletonInstance);
        VectorDataEventSkeleton->OfferService();
        INFO_PRINTF("App2: Offered VectorDataEventSkeleton\n");

        /* Find&Subscribe Proxy for Event of VecotrData_t (aka vector<uint8_t>) */
        ara::com::InstanceIdentifier VectorDataEventProxyInstance(RecvInstanceId);
        VectorDataEventProxy.reset(FindProxyInTime<Proxy_t>(VectorDataEventProxyInstance, ProxyFindTime));
        INFO_PRINTF("App2: Found VectorDataEventProxy\n");
        VectorDataEventProxy->Data.Subscribe(SubscribeSize);
        INFO_PRINTF("App2: Subscribed VectorDataEventProxy->Data\n");

        /* Set Receive handler */
        VectorDataEventProxy->Data.SetReceiveHandler(std::bind(&EventHandler::ReceiveHandler, this));
    }

    ~EventHandler() = default;

    void ReceiveHandler(void)
    {
        auto result = VectorDataEventProxy->Data.GetNewSamples(
            [&](ara::com::SamplePtr<Data_t const> sampleptr) {
                uint8_t id = sampleptr->at(0);
                INFO_PRINTF("App2: Receiving Data ID: %x, Data Size: %u\n", id, sampleptr->size());
                buf.push_back(std::move(*sampleptr));
            },
            1);
    }
    void SendEvent(void)
    {
        for (auto it = buf.begin(); it != buf.end(); it++)
        {
            auto data  = VectorDataEventSkeleton->Data.Allocate();
            uint8_t id = (*it).at(0);
            INFO_PRINTF("App2: Sending data %x\n", id);
            for (size_t i = 0; i < (*it).size(); i++)
            {
                data.Value()->push_back((*it).at(i));
            }
            VectorDataEventSkeleton->Data.Send(std::move(data).Value());
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
    void ClearBuf(void)
    {
        buf.clear();
    }

private:
    std::unique_ptr<Skeleton_t> VectorDataEventSkeleton{nullptr};
    std::unique_ptr<Proxy_t> VectorDataEventProxy{nullptr};
    std::vector<Data_t> buf;

    const uint64_t SubscribeSize = 10;
};

template<typename OpStateProxy>
void waitForState(OpStateProxy& proxy, OpState state)
{
    auto currentState = OpState::Idle;
    do
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        auto future  = proxy->GetOpState();
        currentState = future.get().state;
    } while (currentState != state);
}

void UDPLoop(const char* SenderInstanceId, const char* RecvInstanceId, const char* OpStateInstanceId)
{
    std::unique_ptr<it_short_interval::proxy::OpStateNotifierProxy> OpStateNotifierProxy = nullptr;
    ara::com::InstanceIdentifier OpStateNotifierInstance(OpStateInstanceId);

    OpStateNotifierProxy.reset(
        FindProxyInTime<it_short_interval::proxy::OpStateNotifierProxy>(OpStateNotifierInstance, ProxyFindTime));

    EventHandler<it_short_interval::skeleton::VectorDataEventUDPSkeleton,
                 it_short_interval::proxy::VectorDataEventUDPProxy,
                 VectorData_t>
        ehandler(SenderInstanceId, RecvInstanceId);

    for (int n = 0; n < 2; n++)
    {
        waitForState(OpStateNotifierProxy, OpState::Idle);
        OpStateNotifierProxy->SetOpState(OpState::Subscribed);
        waitForState(OpStateNotifierProxy, OpState::SendDone);
        ehandler.SendEvent();
        ehandler.ClearBuf();
        OpStateNotifierProxy->SetOpState(OpState::SendDone);
    }

    while (!killApp.load(std::memory_order_relaxed))
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
}

void TCPLoop(const char* SenderInstanceId, const char* RecvInstanceId, const char* OpStateInstanceId)
{
    std::unique_ptr<it_short_interval::proxy::OpStateNotifierProxy> OpStateNotifierProxy = nullptr;
    ara::com::InstanceIdentifier OpStateNotifierInstance(OpStateInstanceId);

    OpStateNotifierProxy.reset(
        FindProxyInTime<it_short_interval::proxy::OpStateNotifierProxy>(OpStateNotifierInstance, ProxyFindTime));

    EventHandler<it_short_interval::skeleton::VectorDataEventTCPSkeleton,
                 it_short_interval::proxy::VectorDataEventTCPProxy,
                 VectorData_t>
        ehandler(SenderInstanceId, RecvInstanceId);

    for (int n = 0; n < 2; n++)
    {
        waitForState(OpStateNotifierProxy, OpState::Idle);
        OpStateNotifierProxy->SetOpState(OpState::Subscribed);
        waitForState(OpStateNotifierProxy, OpState::SendDone);
        ehandler.SendEvent();
        ehandler.ClearBuf();
        OpStateNotifierProxy->SetOpState(OpState::SendDone);
    }

    while (!killApp.load(std::memory_order_relaxed))
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
}

void sigHandler(int)
{
    killApp.store(true, std::memory_order_relaxed);
}

int main(int, char**)
{
    signal(SIGINT, &sigHandler);
    signal(SIGSTOP, &sigHandler);
    signal(SIGTERM, &sigHandler);

    log_init();
    ara::Runtime::GetInstance(MQ_APP_NAME);

    std::thread udp_ehandler(UDPLoop, "11", "10", "4");
    std::thread tcp_ehandler(TCPLoop, "2", "1", "3");
    udp_ehandler.join();
    tcp_ehandler.join();

    return 0;
}
