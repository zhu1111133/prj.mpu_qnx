#include "nop.hpp"

#include <benchmark/benchmark.h>
#include <cstring>
#include <iostream>

#define QUEUE_SIZE 256U

alignas(64) uint8_t FiftyMegaByte_0[1024 * 1024 * 50];
alignas(64) uint8_t FiftyMegaByte_1[1024 * 1024 * 50];

static void BM_Nops(benchmark::State& state)
{
    for (auto _ : state)
    {
        std::memcpy(FiftyMegaByte_1, FiftyMegaByte_0, state.range(0) * 1024);
    }
    state.SetBytesProcessed(state.iterations() * state.range(0) * 1024);
}
BENCHMARK(BM_Nops)->ArgName("kB")->Range(1, 1 << 14)->UseRealTime()->Repetitions(3)->ReportAggregatesOnly();
