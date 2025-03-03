#include "ClockTimer.hpp"
#include "Defines.hpp"
#include "Metrics.hpp"
#include "com/testing/bm/testbmevent_proxy.h"
#include "com/testing/bm/testbmevent_skeleton.h"
#include "com/testing/bm/testbmmethod_proxy.h"
#include "utils_new.h"

#include <benchmark/benchmark.h>
#include <vector>

using namespace com::testing::bm::skeleton;
using namespace com::testing::bm::proxy;

std::unique_ptr<TestBMEventSkeleton> eventSkeleton;
std::unique_ptr<TestBMEventProxy> eventProxy;
std::unique_ptr<TestBMMethodProxy> methodSingleThreadProxy;
std::unique_ptr<TestBMMethodProxy> methodMultiThreadProxy;
pipc::utils::Semaphore sem{0, false};
size_t semPostCount{0};

vectorData data1Kb(1024U);
vectorData data10Kb(10240U);
vectorData data100Kb(102400U);
vectorData data1Mb(1048576U);
vectorData data10Mb(10485760U);
array1Kb dataArray1Kb;
array10Kb dataArray10Kb;
array100Kb dataArray100Kb;
array1Mb dataArray1Mb;
array10Mb dataArray10Mb;

uint8_t* shmDst;

template<typename ContainerT>
void fillContainer(ContainerT& container)
{
    for (auto& value : container)
    {
        value = 0;
    }
}

template<typename SampleT, typename EventT>
void setEventHandler(EventT& event)
{
    event.SetReceiveHandler([&]() {
        event.GetNewSamples([&](ara::com::SamplePtr<SampleT const>) {
            semPostCount--;
            if (semPostCount == 0)
            {
                sem.post();
            }
        });
    });
}

template<typename SampleT, typename EventT>
inline void runBM_event(EventT& event, SampleT& sample, benchmark::State& state)
{
    ClockTimer timer;
    metrics::Loops = state.range(0);
    for (auto _ : state)
    {
        semPostCount = metrics::Loops;
        timer.start();
        for (size_t i = 0; i < metrics::Loops; i++)
        {
            event.Send(sample);
        }
        if (!sem.waitFor(300s))
        {
            std::cout << "Timeout occured! at arg: " << metrics::Loops << std::endl;
            std::abort();
        }
        timer.stop();
        state.SetIterationTime(timer.timeInS());
    }
}

template<typename MethodT>
inline void runBM_method(MethodT& method, vectorData& sample, benchmark::State& state)
{
    ClockTimer timer;
    metrics::Loops = state.range(0);
    std::vector<decltype(method(sample))> futures(metrics::Loops);
    for (auto _ : state)
    {
        timer.start();
        for (auto& f : futures)
        {
            f = std::move(method(sample));
        }

        for (auto& f : futures)
        {
            if (f.wait_for(300s) != ara::core::future_status::kReady)
            {
                std::cout << "Timeout occured! at arg: " << metrics::Loops << std::endl;
                std::abort();
            }
        }
        timer.stop();
        state.SetIterationTime(timer.timeInS());
    }
}

template<typename ContainerT>
static void runBM_memcpy(benchmark::State& state, ContainerT& container)
{
    ContainerT* container1 = new ContainerT();
    ContainerT* container2 = new ContainerT();
    ContainerT* container3 = new ContainerT();
    ClockTimer timer;
    metrics::Loops = state.range(0);
    for (auto _ : state)
    {
        // Simulate 4 memcpy because this is how many there are in a roundabout event
        timer.start();
        memcpy(container1->data(), container.data(), container.size());
        memcpy(container2->data(), container1->data(), container.size());
        memcpy(container3->data(), container2->data(), container.size());
        memcpy(shmDst, container3->data(), container.size());
        timer.stop();
        state.SetIterationTime(timer.timeInS());
    }
    delete container1;
    delete container2;
    delete container3;
}

static void BM_event1Kb(benchmark::State& state)
{
    runBM_event(eventSkeleton->event1Kb, data1Kb, state);
}

static void BM_event10Kb(benchmark::State& state)
{
    runBM_event(eventSkeleton->event10Kb, data10Kb, state);
}

static void BM_event100Kb(benchmark::State& state)
{
    runBM_event(eventSkeleton->event100Kb, data100Kb, state);
}

static void BM_event1Mb(benchmark::State& state)
{
    runBM_event(eventSkeleton->event1Mb, data1Mb, state);
}

static void BM_event10Mb(benchmark::State& state)
{
    runBM_event(eventSkeleton->event10Mb, data10Mb, state);
}

static void BM_eventArray1Kb(benchmark::State& state)
{
    runBM_event(eventSkeleton->eventArray1Kb, dataArray1Kb, state);
}

static void BM_eventArray10Kb(benchmark::State& state)
{
    runBM_event(eventSkeleton->eventArray10Kb, dataArray10Kb, state);
}

static void BM_eventArray100Kb(benchmark::State& state)
{
    runBM_event(eventSkeleton->eventArray100Kb, dataArray100Kb, state);
}

static void BM_eventArray1Mb(benchmark::State& state)
{
    runBM_event(eventSkeleton->eventArray1Mb, dataArray1Mb, state);
}

static void BM_eventArray10Mb(benchmark::State& state)
{
    runBM_event(eventSkeleton->eventArray10Mb, dataArray10Mb, state);
}

static void BM_method1KbSingleThread(benchmark::State& state)
{
    runBM_method(methodSingleThreadProxy->method1Kb, data1Kb, state);
}

static void BM_method10KbSingleThread(benchmark::State& state)
{
    runBM_method(methodSingleThreadProxy->method10Kb, data10Kb, state);
}

static void BM_method100KbSingleThread(benchmark::State& state)
{
    runBM_method(methodSingleThreadProxy->method100Kb, data100Kb, state);
}

static void BM_method1MbSingleThread(benchmark::State& state)
{
    runBM_method(methodSingleThreadProxy->method1Mb, data1Mb, state);
}

static void BM_method1KbMultiThread(benchmark::State& state)
{
    runBM_method(methodMultiThreadProxy->method1Kb, data1Kb, state);
}

static void BM_method10KbMultiThread(benchmark::State& state)
{
    runBM_method(methodMultiThreadProxy->method10Kb, data10Kb, state);
}

static void BM_method100KbMultiThread(benchmark::State& state)
{
    runBM_method(methodMultiThreadProxy->method100Kb, data100Kb, state);
}

static void BM_method1MbMultiThread(benchmark::State& state)
{
    runBM_method(methodMultiThreadProxy->method1Mb, data1Mb, state);
}

static void BM_memcpy1Kb(benchmark::State& state)
{
    runBM_memcpy(state, dataArray1Kb);
}

static void BM_memcpy10Kb(benchmark::State& state)
{
    runBM_memcpy(state, dataArray10Kb);
}

static void BM_memcpy100Kb(benchmark::State& state)
{
    runBM_memcpy(state, dataArray100Kb);
}

static void BM_memcpy1Mb(benchmark::State& state)
{
    runBM_memcpy(state, dataArray1Mb);
}

static void BM_memcpy10Mb(benchmark::State& state)
{
    runBM_memcpy(state, dataArray10Mb);
}

BENCHMARK(BM_event1Kb)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_event10Kb)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_event100Kb)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_event1Mb)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_event10Mb)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_eventArray1Kb)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_eventArray10Kb)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_eventArray100Kb)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_eventArray1Mb)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_eventArray10Mb)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_method1KbSingleThread)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_method10KbSingleThread)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_method100KbSingleThread)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_method1MbSingleThread)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_method1KbMultiThread)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_method10KbMultiThread)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_method100KbMultiThread)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_method1MbMultiThread)
    ->Arg(1)
    ->Arg(2)
    ->Arg(6)
    ->Arg(8)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_memcpy1Kb)
    ->Arg(1)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_memcpy10Kb)
    ->Arg(1)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_memcpy100Kb)
    ->Arg(1)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_memcpy1Mb)
    ->Arg(1)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);

BENCHMARK(BM_memcpy10Mb)
    ->Arg(1)
    ->UseManualTime()
    ->ReportAggregatesOnly()
    ->ComputeStatistics("lat_per_msg", metrics::time_per_loop);
int main(int argc, char** argv)
{
    // Write some data to avoid lazy allocation
    fillContainer(data1Kb);
    fillContainer(data10Kb);
    fillContainer(data100Kb);
    fillContainer(data1Mb);
    fillContainer(data10Mb);
    fillContainer(dataArray1Kb);
    fillContainer(dataArray10Kb);
    fillContainer(dataArray100Kb);
    fillContainer(dataArray1Mb);
    fillContainer(dataArray10Mb);

    // Create a shm file, with max size, for memcpy benchmarks
    pipc::shmem::Mapping mappingDst_;
    mappingDst_.create("dstmap", O_RDWR, 0777, dataArray10Mb.size());
    shmDst = reinterpret_cast<uint8_t*>(mappingDst_.get());

    ara::Runtime::GetInstance("/app1");
    eventSkeleton = std::make_unique<TestBMEventSkeleton>(eventSkeletonApp1Instance);
    eventSkeleton->OfferService();

    eventProxy              = GetProxy<TestBMEventProxy>(eventSkeletonApp2Instance);
    methodSingleThreadProxy = GetProxy<TestBMMethodProxy>(methodSingleThreadInstance);
    methodMultiThreadProxy  = GetProxy<TestBMMethodProxy>(methodMultiThreadInstance);
    if (!(eventProxy && methodSingleThreadProxy && methodMultiThreadProxy))
    {
        std::abort();
    }

    setEventHandler<vectorData>(eventProxy->event1Kb);
    setEventHandler<vectorData>(eventProxy->event10Kb);
    setEventHandler<vectorData>(eventProxy->event100Kb);
    setEventHandler<vectorData>(eventProxy->event1Mb);
    setEventHandler<vectorData>(eventProxy->event10Mb);
    setEventHandler<array1Kb>(eventProxy->eventArray1Kb);
    setEventHandler<array10Kb>(eventProxy->eventArray10Kb);
    setEventHandler<array100Kb>(eventProxy->eventArray100Kb);
    setEventHandler<array1Mb>(eventProxy->eventArray1Mb);
    setEventHandler<array10Mb>(eventProxy->eventArray10Mb);

    if (!SubscribeEvents(eventProxy->event1Kb,
                         eventProxy->event10Kb,
                         eventProxy->event100Kb,
                         eventProxy->event1Mb,
                         eventProxy->event10Mb,
                         eventProxy->eventArray1Kb,
                         eventProxy->eventArray10Kb,
                         eventProxy->eventArray100Kb,
                         eventProxy->eventArray1Mb,
                         eventProxy->eventArray10Mb))
    {
        std::abort();
    }

    ::benchmark::Initialize(&argc, argv);
    if (::benchmark::ReportUnrecognizedArguments(argc, argv))
    {
        return 1;
    }
    ::benchmark::RunSpecifiedBenchmarks();
    ::benchmark::Shutdown();

    eventSkeleton.reset(nullptr);
    eventProxy.reset(nullptr);
    methodSingleThreadProxy.reset(nullptr);
    methodMultiThreadProxy.reset(nullptr);
    mappingDst_.close();

    return 0;
}
