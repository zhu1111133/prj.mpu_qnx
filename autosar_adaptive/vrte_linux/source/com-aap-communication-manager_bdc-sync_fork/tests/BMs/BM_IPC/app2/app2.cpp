#include "Defines.hpp"
#include "SkeletonMethodImpl.hpp"
#include "com/testing/bm/testbmevent_proxy.h"
#include "com/testing/bm/testbmevent_skeleton.h"
#include "utils_new.h"

#include <signal.h>

using namespace com::testing::bm::skeleton;
using namespace com::testing::bm::proxy;

pipc::utils::Semaphore sem{0, false};

static void sigHandler(int)
{
    // Caught SIGINT or SIGTERM, now exit gracefully.
    sem.post();
}

int main(int, const char**)
{
    if (signal(SIGINT, &sigHandler) == SIG_ERR)
    {
        exit(EXIT_FAILURE);
    }
    if (signal(SIGTERM, &sigHandler) == SIG_ERR)
    {
        exit(EXIT_FAILURE);
    }

    ara::Runtime::GetInstance("/app2");
    TestBMEventSkeleton eventSkeleton{eventSkeletonApp2Instance};
    SkeletonMethodImpl methodSingleThread{methodSingleThreadInstance,
                                          ara::com::MethodCallProcessingMode::kEventSingleThread};
    SkeletonMethodImpl methodMultiThread{methodMultiThreadInstance, ara::com::MethodCallProcessingMode::kEvent};

    auto eventProxy = GetProxy<TestBMEventProxy>(eventSkeletonApp1Instance);
    if (!eventProxy)
    {
        std::abort();
    }

    eventProxy->event1Kb.SetReceiveHandler([&]() {
        eventProxy->event1Kb.GetNewSamples(
            [&](ara::com::SamplePtr<vectorData> sample) { eventSkeleton.event1Kb.Send(*sample); });
    });
    eventProxy->event10Kb.SetReceiveHandler([&]() {
        eventProxy->event10Kb.GetNewSamples(
            [&](ara::com::SamplePtr<vectorData> sample) { eventSkeleton.event10Kb.Send(*sample); });
    });
    eventProxy->event100Kb.SetReceiveHandler([&]() {
        eventProxy->event100Kb.GetNewSamples(
            [&](ara::com::SamplePtr<vectorData> sample) { eventSkeleton.event100Kb.Send(*sample); });
    });
    eventProxy->event1Mb.SetReceiveHandler([&]() {
        eventProxy->event1Mb.GetNewSamples(
            [&](ara::com::SamplePtr<vectorData> sample) { eventSkeleton.event1Mb.Send(*sample); });
    });
    if (!SubscribeEvents(eventProxy->event1Kb, eventProxy->event10Kb, eventProxy->event100Kb, eventProxy->event1Mb))
    {
        std::abort();
    }

    eventSkeleton.OfferService();
    methodSingleThread.OfferService();
    methodMultiThread.OfferService();

    sem.wait();

    return 0;
}