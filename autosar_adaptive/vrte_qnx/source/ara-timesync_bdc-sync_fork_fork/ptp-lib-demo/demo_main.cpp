// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
// (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================
#include <signal.h>

#include <chrono>
#include <mutex>
#include <thread>
#include <vector>

#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/string_view.h>
#include "ara/tsync/synchronized_time_base_consumer.h"
#include "ara/tsync/synchronized_time_base_provider.h"
#include "ara/tsync/tsync.h"
#include "bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib.h"

using namespace ara::core;
using namespace ara::tsync;
using namespace std::chrono;

static const char* outPrefix = "\033[3;40;33mtsync ptp-lib demo: - ";
static const char* outAraPrefix = "\033[3;40;36mtsync ptp-lib demo: - ";
static const char* errPrefix = "\033[3;40;31mtsync ptp-lib demo: - ";
static const char* outPostfix = "\033[0m\n";
static const char* errPostfix = outPostfix;

static sig_atomic_t exitFlag = 0;
static sig_atomic_t signalInProgress = 0;

static constexpr uint32_t TB_ID = 12;
static constexpr const char* INSTANCE_SPECIFIER_STR = "/ptpdemo";

static TsyncIdentifierMap time_base_mappings = {{TB_ID, INSTANCE_SPECIFIER_STR}};

static std::vector<std::unique_ptr<SynchronizedTimeBaseProvider>> time_base_providers;

static void initAraCore(void);
static void initSignals(void);
static void signalHandler(int signal);
static void prepareTimebases(void);
static std::chrono::nanoseconds nsFromVlt(const TSync_VirtualLocalTimeType& v);
static void printTimeStamp(const TSync_TimeStampType& ts);
static void printTimeStamp(const Timestamp& tb);
static void printVlt(const TSync_VirtualLocalTimeType& localTime);
static void runPtpDemo();

int main(void) {
    std::cout << outPrefix << "Hello World! This is the tsync-ptp-demo" << outPostfix;
    initAraCore();
    initSignals();
    runPtpDemo();

    return EXIT_SUCCESS;
}

void prepareTimebases(void) {
    InitializeTimeBaseResources(time_base_mappings);

    for (auto const& v : time_base_mappings) {
        Result<InstanceSpecifier> rs = InstanceSpecifier::Create(v.second.data() + 1);
        if (!rs.HasValue()) {
            std::cerr << errPrefix << "prepareTimebases() - InstanceSpecifier::Create() failed, exiting ..."
                      << errPostfix;
            std::exit(-1);
        }

        SynchronizedTimeBaseProvider prov(rs.Value());
        // force ITimeBaseWriter::Open to be called
        prov.GetCurrentTime();
    }
}

void ptpThreadFunc(TSync_TimeBaseHandleType h) {
    std::cout << outPrefix << "ptpThreadFunc() - start" << outPostfix;

    TSync_TimeStampType ts{};
    TSync_VirtualLocalTimeType lt{};
    ts.nanoseconds = 50000;
    while (!exitFlag) {
        TSync_ReturnType rs = TSync_GetCurrentVirtualLocalTime(h, &lt);
        if (rs != E_OK) {
            std::cerr << errPrefix << "ptpThreadFunc() - TSync_GetCurrentVirtualLocalTime() failed. Exiting ... "
                      << errPostfix;
            std::exit(EXIT_FAILURE);
        }
        ts.seconds++;
        if (!ts.seconds) {
            // overflow
            ts.secondsHi++;
        }

        rs = TSync_BusSetGlobalTime(h, &ts, nullptr, nullptr, &lt);
        if (rs != E_OK) {
            std::cerr << errPrefix << "ptpThreadFunc() - TSync_BusSetGlobalTime() failed. Exiting ... " << errPostfix;
            std::exit(EXIT_FAILURE);
        }

        std::cout << outPrefix << "ptpThreadFunc() - set Timestamp to " << outPostfix;
        printTimeStamp(ts);
        printVlt(lt);

        std::cout << outPrefix << "ptpThreadFunc() - going to sleep" << outPostfix;
        std::this_thread::sleep_for(seconds(1));
    }

    std::cout << outPrefix << "ptpThreadFunc() - exit signal received, terminating ..." << outPostfix;
}

void araTsyncConsumerThreadFunc(void) {
    std::cout << outPrefix << "araTsyncConsumerThreadFunc() - start" << outPostfix;
    Result<InstanceSpecifier> rs = InstanceSpecifier::Create(time_base_mappings[TB_ID].data() + 1);
    if (!rs.HasValue()) {
        std::cerr << errPrefix << "araTsyncConsumerThreadFunc() - InstanceSpecifier::Create() failed, exiting ..."
                  << errPostfix;
        return;
    }

    SynchronizedTimeBaseConsumer consumer(rs.Value());

    while (!exitFlag) {
        Timestamp ts = consumer.GetCurrentTime();
        printTimeStamp(ts);

        std::cout << outPrefix << "araTsyncConsumerThreadFunc() - going to sleep" << outPostfix;
        std::this_thread::sleep_for(milliseconds(1500));
    }

    std::cout << outPrefix << "araTsyncConsumerThreadFunc() - exit signal received, terminating ..." << outPostfix;
}

void runPtpDemo(void) {
    prepareTimebases();

    TSync_ReturnType ret = TSync_Open();
    if (ret != E_OK) {
        std::cerr << errPrefix << "RunPtpDemo() - TSync_Open() failed, exiting ..." << errPostfix;
        return;
    }

    TSync_TimeBaseHandleType h = TSync_OpenTimebase(TB_ID);
    if (h == TSYNC_INVALID_HANDLE) {
        std::cerr << errPrefix << "RunPtpDemo() - TSync_OpenTimebase() failed, exiting ..." << errPostfix;
        return;
    }

    std::thread tPtP(ptpThreadFunc, h);
    std::thread tAraConsumer(araTsyncConsumerThreadFunc);

    tPtP.join();
    tAraConsumer.join();

    TSync_CloseTimebase(h);
    TSync_Close();
}

std::chrono::nanoseconds nsFromVlt(const TSync_VirtualLocalTimeType& v) {
    return std::chrono::nanoseconds((static_cast<std::chrono::nanoseconds::rep>(v.nanosecondsHi) << 32) |
                                    v.nanosecondsLo);
}

void printTimeStamp(const TSync_TimeStampType& ts) {
    std::cout << "\n" << outPrefix << "tsync-ptp-lib timestamp data:\n";
    std::cout << "-------------------------------------------------------------\n\n";
    std::cout << "TSync_TimeStampType::timeBaseStatus       -> " << static_cast<int>(ts.timeBaseStatus) << "\n";
    std::cout << "TSync_TimeStampType::nanoseconds          -> " << ts.nanoseconds << "\n";
    std::cout << "TSync_TimeStampType::seconds              -> " << ts.seconds << "\n";
    std::cout << "TSync_TimeStampType::secondsHi            -> " << ts.secondsHi << "\n";
    std::cout << "\n-------------------------------------------------------------\n\n";
    std::cout << outPostfix;
}

void printTimeStamp(const Timestamp& tb) {
    auto t = tb.time_since_epoch();
    auto s = duration_cast<std::chrono::seconds>(t);
    auto ns = t - duration_cast<std::chrono::nanoseconds>(s);

    std::cout << "\n" << outAraPrefix << "ara::tsync interpolated timestamp data:\n";
    std::cout << "-------------------------------------------------------------\n\n";
    std::cout << "Timestamp::seconds              -> " << s.count() << "\n";
    std::cout << "Timestamp::nanoseconds          -> " << ns.count() << "\n";
    std::cout << "\n-------------------------------------------------------------\n\n";
    std::cout << outPostfix;
}

void printVlt(const TSync_VirtualLocalTimeType& localTime) {
    std::cout << "\n" << outPrefix << "tsync-ptp-lib virtual local time data:\n";
    std::cout << "-------------------------------------------------------------\n\n";
    std::cout << nsFromVlt(localTime).count() << "ns\n";
    std::cout << "\n-------------------------------------------------------------\n\n";
    std::cout << outPostfix;
}

void initSignals(void) /* noexcept */
{
    struct sigaction act;
    sigemptyset(&act.sa_mask);
    act.sa_handler = signalHandler;
    act.sa_flags = 0;

    if (sigaction(SIGINT, &act, nullptr)) {
        std::cerr << "tsyncd: AraHouseKeeping::InitSignals - Cannot register SIGINT\n";
    }
    if (sigaction(SIGTERM, &act, nullptr)) {
        std::cerr << "tsyncd: AraHouseKeeping::InitSignals - Cannot register SIGTERM\n";
    }
}

void signalHandler(int signal) {
    if ((signal == SIGINT) || (signal == SIGTERM)) {
        if (signalInProgress) {
            raise(signal);
        }
        signalInProgress = 1;
        // This will end the run-loop in the worker instance
        exitFlag = 1;
    } else {
        // should never end up here
    }
}

void initAraCore(void) {
    ara::core::Result<void> rt = ara::core::Initialize();

    if (!rt.HasValue()) {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "initAraCore error:  " << ec.Message() << "[" << ec.SupportData() << "]\n";
        std::exit(EXIT_FAILURE);
    }
    std::cout << "initAraCore - ara core successfully initialized.\n";
}
