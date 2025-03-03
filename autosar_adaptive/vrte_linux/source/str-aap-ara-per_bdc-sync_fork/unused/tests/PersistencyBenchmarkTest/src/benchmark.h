/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

/*=============================================================================
=======                             USAGE                               =======
=============================================================================*/
/*

1. This module should provide basic functionalities for benchmarking
   based on
http://www.qnx.de/developers/docs/6.5.0/index.jsp?topic=%2Fcom.qnx.doc.neutrino_lib_ref%2Fs%2Fsyspage_entry.html
2. It is intended to provide as a single header file without any libraies for ease of use
3. C++ world (benchmark wrapper) Usage
    a. Include this file were required
    b. Create benchmark wrapper using
        BenchmarkWrap<ClassToBeBenchmarked, BenchmarkTypes> MyBenchMarkWrap;
        There are two types of class for BenchmarkTypes
          BenchmarkQnxClock - uses QNX Clock Cyles
          BenchmarkPosixTime - uses POSIX get time
    c. Pointer of object to be wrapped needs to be assigned to the created benchmark wrapper using
        MyBenchMarkWrap = &(ObjectOfClassToBeBenchmarked);
          Any ObjectOfClassToBeBenchmarked.MemberFunction(...) can be done using
          MyBenchMarkWrap->MemberFunction(...) and it is automatically benchmarked via Execute around pointer
    d. Log can be added to the last run using member function LogLastRun() similar to std::cout
        MyBenchMarkWrap.LogLastRun() << .... ;
    e. All the logs can be dumped using member function DumpTotalLog()
        MyBenchMarkWrap.DumpTotalLog();
    f. A start point of measurement can be made using member function Start()
        MyBenchMarkWrap.Start();
          Used when needed to measure anything which is not the object to be wrapped
    g. A stop point of measurement can be made using member function Stop()
        MyBenchMarkWrap.Stop();
          Used when needed to measure anything which is not the object to be wrapped
          note that member function LogLastRun() also is valid time measured using Start() followed by Stop()
    h. A start point of iterative steps can be marked using member function MarkIterationStart()
        MyBenchMarkWrap.MarkIterationStart();
          Used when needed to mark a iterative step all the subsequent wrapped access calls or non wrapped calls
          note this call does not measure anything
    i. A stop point of iterative steps can be marked using member function MarkIterationStart()
        MyBenchMarkWrap.MarkIterationStop();
          Used when needed to mark a iterative step all the subsequent wrapped access calls or non wrapped calls
          note this call does not measure anything
    j. Log can be added to the last marked iterative run using member function LogLastIterationRun() similar to
std::cout MyBenchMarkWrap.LogLastIterationRun() << .... ; k. For the use case where we a benchmark for sub part or
different part for finer analysis and accumulate these sub parts or different parts the benchmark time can be
accumulated using member function AccumulateRunTime() MyAccumulatorBenchMark.AccumulateRunTime(MyInstanceBenchMark); l.
Log can be added anytime by using the benchmark wrapper similar to std::cout MyBenchMarkWrap << .... ; This is printed
out when DumpTotalLog() is called
*/

/*=============================================================================
=======                           INCLUDES                              =======
=============================================================================*/
#ifndef BENCHMARK_H
#define BENCHMARK_H

// For ClockCycles()
#include <inttypes.h>
#include <sys/neutrino.h>
// For SYSPAGE_ENTRY()
#include <stdbool.h>
#include <stdio.h>
#include <sys/syspage.h>
// For posix timer
#include <time.h>
// For std chrono
#include <chrono>
// For random number and spin
#include <errno.h>
#include <stdlib.h>
#include <time.h>
// For strerror
#include <string.h>
#ifdef __cplusplus
    #include "ara/core/string_view.h"
    // For logging to buffer
    #include <iomanip>
    #include <sstream>
#endif
/*=============================================================================
=======                      DEFINES & CONSTANTS                        =======
=============================================================================*/

static const float KILO_BYTE_CONVERSION = 1024;
static const float MEGA_BYTE_CONVERSION = (1024 * 1024);
static const float MILLI_SEC_CONVERSION = (1000);
static const float MICRO_SEC_CONVERSION = (1000000);
static const float NANO_SEC_CONVERSION = (1000000000);

// Benchmark implemented as a class
class Benchmark
{
public:
    Benchmark() : m_name("Benchmark")
    { }

    Benchmark(ara::core::StringView benchmarkName) : m_name(benchmarkName)
    { }

    virtual ~Benchmark()
    { }

    virtual void
    Reset(void) noexcept = 0;

    virtual void
    Start(void) noexcept = 0;

    virtual void
    Stop(void) noexcept = 0;

    virtual void
    MarkIterationStart(void) noexcept = 0;

    virtual void
    MarkIterationStop(void) noexcept = 0;

    virtual double
    CalculateRunTime(void) noexcept = 0;

    virtual double
    LastRunTime(void) noexcept = 0;

    virtual double
    LastIterationRunTime(void) noexcept = 0;

    virtual void
    AccumulateRunTime(Benchmark& bnchmrk) noexcept = 0;

    template <typename T>
    friend Benchmark&
    operator<<(Benchmark& thisBenchmark, T arg)
    {
        (&thisBenchmark)->m_logger << arg;
        return thisBenchmark;
    }

    friend Benchmark&
    operator<<(Benchmark& thisBenchmark, std::ostream& (*__pf)(std::ostream&))
    {
        // concept from ostream implementation in QNX compiler - to support std::endl and other such inline functions
        __pf((&thisBenchmark)->m_logger);
        return thisBenchmark;
    }

    friend std::ostream&
    operator<<(std::ostream& os, Benchmark& thisBenchmark)
    {
        for (std::string line; std::getline((&thisBenchmark)->m_logger, line);)
        {
            os << (&thisBenchmark)->m_name << ":" << line << "\n";
        }
        return os;
    }

private:
    std::stringstream m_logger;
    ara::core::StringView m_name;
};

class BenchmarkQnxClock : public Benchmark
{
public:
    BenchmarkQnxClock() : m_runningCycle_u64(0)
    { }

    BenchmarkQnxClock(ara::core::StringView benchmarkName)
        : Benchmark(benchmarkName)
        , m_runningCycle_u64(0)
        , m_runningIterCycle_u64(0)
    { }

    virtual ~BenchmarkQnxClock()
    { }

    void
    Reset(void) noexcept
    {
        m_runningCycle_u64 = 0;
    }

    void
    Start(void) noexcept
    {
        m_startCycle_u64 = ClockCycles();
    }

    void
    Stop(void) noexcept
    {
        m_stopCycle_u64 = ClockCycles();
        m_runningCycle_u64 += m_stopCycle_u64 - m_startCycle_u64;
    }

    void
    MarkIterationStart(void) noexcept
    {
        m_runningIterCycle_u64 = m_runningCycle_u64;
    }

    void
    MarkIterationStop(void) noexcept
    {
        m_runningIterCycle_u64 = m_runningCycle_u64 - m_runningIterCycle_u64;
    }

    double
    CalculateRunTime(void) noexcept
    {
        return RunTimeCalculator(m_runningCycle_u64);
    }

    double
    LastRunTime(void) noexcept
    {
        return RunTimeCalculator(m_stopCycle_u64 - m_startCycle_u64);
    }

    double
    LastIterationRunTime(void) noexcept
    {
        return RunTimeCalculator(m_runningIterCycle_u64);
    }

    void
    AccumulateRunTime(Benchmark& bnchmrk) noexcept
    {
        m_runningCycle_u64 += (dynamic_cast<BenchmarkQnxClock&>(bnchmrk)).m_runningCycle_u64;
    }

private:
    uint64_t m_startCycle_u64;
    uint64_t m_stopCycle_u64;
    uint64_t m_runningCycle_u64;
    uint64_t m_runningIterCycle_u64;

private:
    inline double
    RunTimeCalculator(uint64_t ranCycle_u64)
    {
        /* find out how many cycles per second */
        uint64_t cyclePerSec_u64 = SYSPAGE_ENTRY(qtime)->cycles_per_sec;
        return (static_cast<double>((ranCycle_u64) / (cyclePerSec_u64)));
    }
};

class BenchmarkPosixTime : public Benchmark
{
public:
    BenchmarkPosixTime() : m_posixRunningTime_u64(0)
    { }

    BenchmarkPosixTime(ara::core::StringView benchmarkName)
        : Benchmark(benchmarkName)
        , m_posixRunningTime_u64(0)
        , m_posixRunningIterTime_u64(0)
    { }

    virtual ~BenchmarkPosixTime()
    { }

    void
    Reset(void) noexcept
    {
        m_posixRunningTime_u64 = 0;
    }

    void
    Start(void) noexcept
    {
        clock_gettime(CLOCK_MONOTONIC, &m_startTime);
    }

    void
    Stop(void) noexcept
    {
        clock_gettime(CLOCK_MONOTONIC, &m_stopTime);
        m_posixRunningTime_u64 += (timespec2nsec(&m_stopTime) - timespec2nsec(&m_startTime));  // convert all to nano sec
    }

    void
    MarkIterationStart(void) noexcept
    {
        m_posixRunningIterTime_u64 = m_posixRunningTime_u64;
    }

    void
    MarkIterationStop(void) noexcept
    {
        m_posixRunningIterTime_u64 = m_posixRunningTime_u64 - m_posixRunningIterTime_u64;
    }

    double
    CalculateRunTime(void) noexcept
    {
        return RunTimeCalculator(m_posixRunningTime_u64);
    }

    double
    LastRunTime(void) noexcept
    {
        double posixLastRunningTime_d =
            static_cast<double>(timespec2nsec(&m_stopTime) - timespec2nsec(&m_startTime));  // convert all to nano sec
        return RunTimeCalculator(posixLastRunningTime_d);
    }

    double
    LastIterationRunTime(void) noexcept
    {
        return RunTimeCalculator(m_posixRunningIterTime_u64);
    }

    void
    AccumulateRunTime(Benchmark& bnchmrk) noexcept
    {
        m_posixRunningTime_u64 += (dynamic_cast<BenchmarkPosixTime&>(bnchmrk)).m_posixRunningTime_u64;
    }

private:
    struct timespec m_startTime;
    struct timespec m_stopTime;
    uint64_t m_posixRunningTime_u64;
    uint64_t m_posixRunningIterTime_u64;

private:
    template <typename T>
    inline double
    RunTimeCalculator(T posixRanTime)
    {
        return (static_cast<double>(posixRanTime)) / NANO_SEC_CONVERSION;
    }
};

class BenchmarkChrono : public Benchmark
{
public:
    BenchmarkChrono() : m_runningTime(0), m_runningIterTime(0)
    { }

    BenchmarkChrono(ara::core::StringView benchmarkName)
        : Benchmark(benchmarkName)
        , m_runningTime(0)
        , m_runningIterTime(0)
    { }

    virtual ~BenchmarkChrono()
    { }

    void
    Reset(void) noexcept
    {
        m_runningTime = 0;
        m_runningIterTime = 0;
    }

    void
    Start(void) noexcept
    {
        m_startTime = std::chrono::high_resolution_clock::now();
    }

    void
    Stop(void) noexcept
    {
        m_stopTime = std::chrono::high_resolution_clock::now();
        m_runningTime += RunTimeCalculator(m_stopTime - m_startTime);
    }

    void
    MarkIterationStart(void) noexcept
    {
        m_runningIterTime = m_runningTime;
    }

    void
    MarkIterationStop(void) noexcept
    {
        m_runningIterTime = m_runningTime - m_runningIterTime;
    }

    double
    CalculateRunTime(void) noexcept
    {
        return m_runningTime;
    }

    double
    LastRunTime(void) noexcept
    {
        return RunTimeCalculator(m_stopTime - m_startTime);
    }

    double
    LastIterationRunTime(void) noexcept
    {
        return m_runningIterTime;
    }

    void
    AccumulateRunTime(Benchmark& bnchmrk) noexcept
    {
        m_runningTime += (dynamic_cast<BenchmarkChrono&>(bnchmrk)).m_runningIterTime;
    }

private:
    std::chrono::high_resolution_clock::time_point m_startTime;
    std::chrono::high_resolution_clock::time_point m_stopTime;
    double m_runningTime;
    double m_runningIterTime;

private:
    inline double
    RunTimeCalculator(std::chrono::nanoseconds runningTime)
    {
        return double(runningTime.count()) / NANO_SEC_CONVERSION;
    }
};

/*
 * References: http://stroustrup.com/wrapper.pdf
 *             http://stroustrup.com/wrap_code.cpp
 *             https://en.wikibooks.org/wiki/More_C%2B%2B_Idioms/Execute-Around_Pointer
 */

const int32_t PRECISION_LEN = 3;
const int32_t WIDTH_LEN = 8;

template <class TClassToMeasure, class TBenchmarkType>
class BenchmarkWrap : public TBenchmarkType
{
public:
    class CallProxy
    {
    public:
        CallProxy(TClassToMeasure* refObjToMeasure, Benchmark& refBenchmark)
            : m_objToMeasure_p(refObjToMeasure)
            , m_benchmark_p(refBenchmark)
        { }

        TClassToMeasure*
        operator->()
        {
            (&m_benchmark_p)->Start();
            return m_objToMeasure_p;
        }

        virtual ~CallProxy()
        {
            (&m_benchmark_p)->Stop();
        }

    private:
        TClassToMeasure* m_objToMeasure_p;
        Benchmark& m_benchmark_p;
    };

    BenchmarkWrap()
    { }

    BenchmarkWrap(ara::core::StringView benchmarkName) : TBenchmarkType(benchmarkName)
    { }

    BenchmarkWrap(TClassToMeasure* refObjToMeasure) : m_objToMeasure_p(refObjToMeasure)
    { }

    BenchmarkWrap(const BenchmarkWrap&) = delete;  // deleted copy constructor

    CallProxy
    operator->()
    {
        return CallProxy(m_objToMeasure_p, static_cast<TBenchmarkType&>(*this));
    }

    virtual ~BenchmarkWrap()
    { }

    // ouput format width set as 8, considering most of the cases will be covered with 1(Sec) + 3(MilliSec) + 1(decimal
    // point) + 3(MicroSec)
    BenchmarkWrap&
    LogLastRun()
    {
        *this << "[" << std::fixed << std::setprecision(PRECISION_LEN) << std::setw(WIDTH_LEN)
              << (*this).LastRunTime() * MILLI_SEC_CONVERSION << "ms]:";
        return *this;
    }

    BenchmarkWrap&
    LogLastIterationRun()
    {
        *this << "[" << std::fixed << std::setprecision(PRECISION_LEN) << std::setw(WIDTH_LEN)
              << (*this).LastIterationRunTime() * MILLI_SEC_CONVERSION << "ms]:";
        return *this;
    }

    void
    DumpTotalLog(void)
    {
        *this << "[" << std::fixed << std::setprecision(PRECISION_LEN) << std::setw(WIDTH_LEN)
              << (*this).CalculateRunTime() * MILLI_SEC_CONVERSION << "ms]:Total time taken" << std::endl;
        std::cout << *this;
    }

    BenchmarkWrap&
    operator=(const BenchmarkWrap&) = delete;  // deleted copy assignment operator

    BenchmarkWrap&
    operator=(TClassToMeasure* refObjToMeasure)
    {
        m_objToMeasure_p = refObjToMeasure;
        return *this;
    }

private:
    TClassToMeasure* m_objToMeasure_p;
};

/*=============================================================================
=======                            HELPER FUNCTION                      =======
=============================================================================*/
bool
BenchmarkWrap_SelfTest(int32_t genRandUs, const int32_t tolerancePercent)
{
    // define the test class for benchmarking
    class Test
    {
    public:
        bool
        Delay(int32_t genRandUs)
        {
            int32_t spinRet;
            bool ret = true;
            // we are going to busy wait in micro sec range
            spinRet = nanospin_ns(genRandUs * 1000);
            if (EOK != spinRet)
            {
                std::cout << "nanospin_ns for " << genRandUs << "us failed with error: " << strerror(spinRet)
                          << std::endl;
                // E2BIG alone is acceptable
                if (spinRet != E2BIG)
                {
                    ret = false;
                }
            }
            return ret;
        }
    } testObj;

    bool ret = true;
    double runningTime_d;
    int32_t diffRatio;
    BenchmarkWrap<Test, BenchmarkChrono> wrapObj("BenchmarkWrapSelfTest");

    wrapObj = &testObj;
    ret = wrapObj->Delay(genRandUs);

    // check whether the busy wait was succesful
    if (ret == true)
    {
        runningTime_d = wrapObj.LastRunTime();
        diffRatio = static_cast<int32_t>((((runningTime_d * MICRO_SEC_CONVERSION) - genRandUs) * 100) / genRandUs);
        wrapObj.LogLastRun() << "Deviation=" << diffRatio << "%" << std::endl;
        if (tolerancePercent < abs(diffRatio))
        {
            ret = false;
        }
        wrapObj.DumpTotalLog();
    }

    return ret;
}

bool
Benchmark_SelfTest()
{
    bool ret;
    int32_t genRandUs;
    const int32_t tolerancePercent = 5;
    int32_t wrpErrCntr = 0;
    const int32_t testLoop = 10;

    // Use the current time as a seed to
    // get a different sequence.
    srand((int)time(NULL));
    for (int32_t i = 0; i < testLoop; i++)
    {
        genRandUs = rand();
        std::cout << "Busy wait for " << genRandUs << "us\n" << std::endl;
        ret = BenchmarkWrap_SelfTest(genRandUs, tolerancePercent);
        if (ret == false)
        {
            wrpErrCntr++;
        }
    }
    ret = true;
    if (wrpErrCntr > 0)
    {
        std::cout << "BenchmarkWrap_SelfTest failed " << wrpErrCntr << "/" << testLoop << "% d times" << std::endl;
        ret = false;
    }
    return ret;
}

#endif  // BENCHMARK_H
