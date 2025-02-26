//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#include <getopt.h>
#include <unistd.h>

#include <csignal>
#include <cstdarg>
#include <cstdlib>
#include <thread>

#include "ara/core/initialization.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/phm/recovery_action.h"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/timers/OsClockInterface.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"

using namespace bosch::vrte::saf;

std::atomic<bool> exitRequested{false};

void signal_handler(int)
{
    exitRequested = true;
}

static const char shortOptions[] = "hm:r:p:i:as:t:";

static const struct option longOptions[] = {{"help", no_argument, NULL, 'h'},
                                            {"mode", required_argument, NULL, 'm'},
                                            {"responsetime", required_argument, NULL, 'r'},
                                            {"promise_result", required_argument, NULL, 'p'},
                                            {"instances", optional_argument, NULL, 'i'},
                                            {"async", no_argument, NULL, 'a'},
                                            {"size_of_memory_resource", optional_argument, NULL, 's'},
                                            {"threads", optional_argument, NULL, 't'},
                                            {NULL, no_argument, NULL, 0x0}};

/// @brief Configure different behavior when StmSimulator shall Offer() or StopOffer() the RecoveryAction service
enum OfferBehavior : std::uint8_t
{
    kStopOffer = 0U,        //< Invoke only StopOffer() call (service will not be available)
    kOffer = 1U,            //< Invoke only Offer() call (service will be available)
    kOffer_StopOffer = 2U,  //< Invoke Offer(), followed by StopOffer() with a small delay in between
    kOffer_StopOffer_Offer_With2SecDelay =
        3U,                   //< Invoke Offer(), StopOffer(), Offer() (service will be available with interruption)
    kOfferWith2SecDelay = 4U  //< Invoke Offer() but only after 2s delay (service will be available with delay)
};

class StmRecoveryActionDemoBase : public ara::phm::RecoveryAction
{
public:
    StmRecoveryActionDemoBase(const ara::core::InstanceSpecifier& instance, std::size_t memory_resource_size) :
        ara::phm::RecoveryAction(instance, memory_resource_size),
        logger_r{logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision)}
    {
    }

    /// @brief The copy constructor for StmRecoveryActionDemoBase is not supported.
    StmRecoveryActionDemoBase(const StmRecoveryActionDemoBase&) = delete;

    /// @brief Default move constructor for StmRecoveryActionDemoBase
    /// @param [in,out] StmRecoveryActionDemoBase&&  rvalue reference of the StmRecoveryActionDemoBase object which
    ///                                          shall be moved
    StmRecoveryActionDemoBase(StmRecoveryActionDemoBase&&) noexcept = default;

    /// @brief The copy assignment operator for StmRecoveryActionDemoBase is not supported.
    StmRecoveryActionDemoBase& operator=(const StmRecoveryActionDemoBase&) & = delete;

    /// @brief Default move assignment operator for StmRecoveryActionDemoBase
    /// @param [in,out] StmRecoveryActionDemoBase&&  rvalue reference of the StmRecoveryActionDemoBase object which
    ///                                          shall be moved
    /// @return Reference of the moved StmRecoveryActionDemoBase object
    StmRecoveryActionDemoBase& operator=(StmRecoveryActionDemoBase&&) & noexcept = default;

    /// Delay in response for recovery action (in milliseconds) for testing purpose
    int64_t delayResponseMs;
    /// @brief Logger
    logging::PhmLogger& logger_r;

protected:
    /// @brief Method contains the core of the functionality needed inside the RecoveryHandler for the binary tests, to
    /// be used by subclasses
    /// @param [in] fgName          The function group name
    /// @param [in] execError       The execution error id
    /// @param [in] supervision     The type of local supervision which failed
    void RecoveryHandlerBase(ara::core::StringView fgName, const ara::exec::ExecutionError& execError,
                             ara::phm::TypeOfSupervision supervision)
    {
        // This dummy function simulates the different response time (in microseconds) for recovery handler.
        timers::NanoSecondType timeStart{timers::OsClock::getMonotonicSystemClock()};
        timers::NanoSecondType timeEnd = static_cast<timers::NanoSecondType>(timeStart + (delayResponseMs * 1000000));

        logger_r.LogInfo() << "StmSimulator: Start timestamp (nanoseconds) :" << timeStart;
        logger_r.LogInfo() << "StmSimulator: Execution error is" << execError;
        logger_r.LogInfo() << "StmSimulator: Impacted FG: " << fgName;
        logger_r.LogInfo() << "StmSimulator: Type of failed supervision: " << static_cast<uint32_t>(supervision);

        timers::OsClockInterface clockIf;
        // struct sleeptime with tv_sec and tv_nsec
        struct timespec sleeptime
        {
            0, 1000000
        };
        while ((timers::OsClock::getMonotonicSystemClock() < timeEnd) && (!exitRequested))
        {
            // simulate delay until end time is reached
            // sleep 1ms every time to avoid busy waiting
            clockIf.clockNanosleep(0, &sleeptime, NULL);
        }
    }
};

class StmSyncRecoveryActionDemo : public StmRecoveryActionDemoBase
{
public:
    using StmRecoveryActionDemoBase::StmRecoveryActionDemoBase;

    void RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                         ara::phm::TypeOfSupervision supervision) override
    {
        RecoveryHandlerBase(executionError.functionGroup.GetFunctionGroupNamePath(), executionError.executionError,
                            supervision);
    }
};

class StmAsyncRecoveryActionDemo : public StmRecoveryActionDemoBase
{
public:
    /// @brief Creation of a RecoveryAction for STM
    /// @param [in] instance  Instance specifier to the PPortPrototype of a Phm RecoveryActionInterface for STM
    StmAsyncRecoveryActionDemo(const ara::core::InstanceSpecifier& instance, std::size_t memory_resource_size,
                               bool promiseResult, std::size_t maxThreads) :
        StmRecoveryActionDemoBase(instance, memory_resource_size),
        backgroundThreads_(maxThreads),
        promiseResult_(promiseResult),
        threadCounter_(0)
    {
        logger_r.LogInfo() << "StmSimulator: memory_resource_size: " << memory_resource_size;
        logger_r.LogInfo() << "StmSimulator: maxThreads: " << maxThreads;
        logger_r.LogInfo() << "StmSimulator: promiseResult: " << promiseResult;
    }

    ~StmAsyncRecoveryActionDemo()
    {
        logger_r.LogInfo() << "StmSimulator: ~StmAsyncRecoveryActionDemo() called";
        for (auto& thread : backgroundThreads_)
        {
            if (thread && thread->joinable())
            {
                thread->join();
            }
        }
    }

    void RecoveryHandler(const ara::exec::ExecutionErrorEvent&, ara::phm::TypeOfSupervision) override
    {
    }

    ara::phm::PmrFuture<bool> RecoveryHandlerAsync(const ara::exec::ExecutionErrorEvent& executionError,
                                                   ara::phm::TypeOfSupervision supervision) override
    {
        const std::lock_guard<std::mutex> lock(async_mutex_);
        if (backgroundThreads_[threadCounter_] && backgroundThreads_[threadCounter_]->joinable())
        {
            logger_r.LogInfo() << "StmSimulator: RecoveryHandlerAsync: About to join thread, threadCounter_: "
                               << threadCounter_;
            backgroundThreads_[threadCounter_]->join();
        }
        logger_r.LogInfo() << "StmSimulator: RecoveryHandlerAsync: Free memory before allocation of promise: "
                           << resourcePtr->unused_memory() << ", threadCounter_: " << threadCounter_;
        ara::phm::PmrPromise<bool> mypromise{std::allocator_arg, allocator};
        logger_r.LogInfo() << "StmSimulator: RecoveryHandlerAsync: Free memory after allocation of promise: "
                           << resourcePtr->unused_memory() << ", threadCounter_: " << threadCounter_;
        ara::phm::PmrFuture<bool> myfuture = mypromise.get_future();
        backgroundThreads_[threadCounter_] = std::make_unique<std::thread>(
            [promise = std::move(mypromise), execError = executionError.executionError,
             fgName = executionError.functionGroup.GetFunctionGroupNamePath(), supervision, this]() mutable
            {
                RecoveryHandlerBase(fgName, execError, supervision);
                promise.set_value(promiseResult_);
            });
        threadCounter_ = (threadCounter_ + 1) % backgroundThreads_.size();
        return myfuture;
    }

private:
    std::mutex async_mutex_;
    std::vector<std::unique_ptr<std::thread>> backgroundThreads_;
    bool promiseResult_;
    std::size_t threadCounter_;
};

/// @brief Apply the configured behavior for Offer() and StopOffer()
/// @param[in] recoveryAction The RecoveryAction instance to Offer() or StopOffer()
/// @param[in] offerBehavior The configured offer behavior
void setOfferBehavior(StmRecoveryActionDemoBase& recoveryAction, OfferBehavior offerBehavior)
{
    logging::PhmLogger& logger_r{logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision)};

    if (offerBehavior == OfferBehavior::kOffer_StopOffer_Offer_With2SecDelay)
    {
        const auto firstOfferResult = recoveryAction.Offer();
        if (!firstOfferResult)
        {
            logger_r.LogError() << "StmSimulator could not offer RecoveryAction: "
                                << firstOfferResult.Error().Message();
        }
        else
        {
            logger_r.LogInfo() << "StmSimulator successfully offered RecoveryAction 1st time";
        }

        std::this_thread::sleep_for(std::chrono::seconds(2));
        recoveryAction.StopOffer();
        std::this_thread::sleep_for(std::chrono::seconds(2));

        const auto secondOfferResult = recoveryAction.Offer();
        if (!secondOfferResult)
        {
            logger_r.LogError() << "StmSimulator could not offer RecoveryAction second time: "
                                << secondOfferResult.Error().Message();
        }
        else
        {
            logger_r.LogInfo() << "StmSimulator successfully offered RecoveryAction permanently";
        }
    }
    else if (offerBehavior == OfferBehavior::kOffer_StopOffer)
    {
        const auto offerResult = recoveryAction.Offer();
        if (!offerResult)
        {
            logger_r.LogError() << "StmSimulator could not offer RecoveryAction: " << offerResult.Error().Message();
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        recoveryAction.StopOffer();
        logger_r.LogInfo() << "StmSimulator stopped offering RecoveryAction";
    }
    else if (offerBehavior == OfferBehavior::kOfferWith2SecDelay)
    {
        std::this_thread::sleep_for(std::chrono::seconds(2));
        const auto offerResult = recoveryAction.Offer();
        if (!offerResult)
        {
            logger_r.LogError() << "StmSimulator could not offer RecoveryAction: " << offerResult.Error().Message();
        }
        else
        {
            logger_r.LogInfo() << "StmSimulator successfully offered RecoveryAction permanently";
        }
    }
    else if (offerBehavior == OfferBehavior::kOffer)
    {
        const auto offerResult = recoveryAction.Offer();
        if (!offerResult)
        {
            logger_r.LogError() << "StmSimulator could not offer RecoveryAction: " << offerResult.Error().Message();
        }
    }
    else if (offerBehavior == OfferBehavior::kStopOffer)
    {
        recoveryAction.StopOffer();
        logger_r.LogInfo() << "StmSimulator stopped offering RecoveryAction";
    }
    else
    {
        // invalid option
    }
}

int main(int32_t argc, char* argv[])
{
    OfferBehavior offerBehavior = OfferBehavior::kOffer;
    int64_t delayResponseMsArg = INT64_MAX;
    int32_t varOption;
    int64_t instances = 1;
    useconds_t cycleTimeUs{1000 * 1000};
    bool useAsyncMode = false;
    int64_t asyncPromiseResult = 1;
    std::size_t memoryResourceSize = ara::phm::RecoveryAction::kDefaultMemoryResourceSize;
    std::size_t maxThreads = 1;

    std::signal(SIGTERM, signal_handler);
    std::signal(SIGINT, signal_handler);

    // Fetch options from commandline arguments
    while ((varOption = getopt_long(argc, argv, shortOptions, longOptions, NULL)) != -1)
    {
        switch (varOption)
        {
            case 'm':
                offerBehavior = static_cast<OfferBehavior>(strtol(optarg, NULL, 0));
                break;
            case 'r':
                delayResponseMsArg = strtol(optarg, NULL, 0);
                break;
            case 'i':
                instances = strtol(optarg, NULL, 0);
                break;
            case 's':
                memoryResourceSize = strtol(optarg, NULL, 0);
                break;
            case 't':
                maxThreads = strtol(optarg, NULL, 0);
                if (maxThreads < 1)
                {
                    std::cerr << "Minimum number of threads is 1!" << std::endl;
                    return 1;
                }
                break;
            case 'h':
                std::cout << "Usage: StmSimulator [options]" << std::endl;
                std::cout << " -h, --help                     print the help message" << std::endl;
                std::cout
                    << " -m, --mode                     set mode of recovery handler (0 - stop offer, 1 - offer, 2 - "
                       "offer, stop offer, 3 - offer, stop offer, offer, 4 - offer with delay)"
                    << std::endl;
                std::cout << " -r, --responsetime             set response time in milliseconds" << std::endl;
                std::cout << " -i, --instances                will offer as many recovery action instances"
                          << std::endl;
                std::cout << " -s, --size_of_memory_resource  size of memory resource in bytes (default: use default "
                             "memory resource)"
                          << std::endl;  // see kDefaultMemoryResourceSize in recovery_action.h
                std::cout
                    << " -a, --async                    use asynchronous RecoverAction Handler (default: synchronous)"
                    << std::endl
                    << std::endl;
                std::cout << "Following options can be only used together with -a / --async" << std::endl;
                std::cout << " -t, --threads                  Number of threads (default and min: 1)" << std::endl;
                std::cout
                    << " -p, --promise_result           Set the result value of the promise (1 - true, 0 - false) "
                       "(default: true)"
                    << std::endl;

                return 0;
            case 'a':
                useAsyncMode = true;
                break;
            case 'p':
                asyncPromiseResult = strtol(optarg, NULL, 0);
                break;
            default:
                // incorrect option
                offerBehavior = OfferBehavior::kOffer;
                delayResponseMsArg = INT64_MAX;
        }
    }

    if (!useAsyncMode && asyncPromiseResult == 0)
    {
        std::cerr << "Use of --promise_result / -p without --async / -a is not allowed" << std::endl;
        return 1;
    }

    if (!useAsyncMode && maxThreads > 1)
    {
        std::cerr << "Use of --threads / -t without --async / -a is not allowed" << std::endl;
        return 1;
    }

    ara::core::Result<void> rt{ara::core::Initialize()};

    // Construct instance specifiers
    const ara::core::String defaultInstance{"stm_fake_executable/stm_fake_rootSwCompProto/pp_RecoveryHandler"};
    ara::core::Vector<ara::core::String> instanceSpecifier;
    instanceSpecifier.reserve(instances);
    if (instances == 1)
    {
        instanceSpecifier.emplace_back(defaultInstance);
    }
    else
    {
        for (int i = 0; i < instances; i++)
        {
            instanceSpecifier.push_back(defaultInstance + ara::core::to_string(i));
        }
    }

    // Scope is needed to log destructor call, before ara::core::Deinitialize() gets called
    {
        // Construct Recovery Actions
        ara::core::Vector<std::unique_ptr<StmRecoveryActionDemoBase>> recoveryActions;
        recoveryActions.reserve(instances);
        for (const auto& instanceSpec : instanceSpecifier)
        {
            ara::core::InstanceSpecifier stmInstance{ara::core::InstanceSpecifier::Create(instanceSpec).Value()};

            std::unique_ptr<StmRecoveryActionDemoBase> recoveryAction;

            if (useAsyncMode)
            {
                recoveryAction = std::make_unique<StmAsyncRecoveryActionDemo>(stmInstance, memoryResourceSize,
                                                                              asyncPromiseResult != 0, maxThreads);
            }
            else
            {
                recoveryAction = std::make_unique<StmSyncRecoveryActionDemo>(stmInstance, memoryResourceSize);
            }

            recoveryAction->delayResponseMs = delayResponseMsArg;
            setOfferBehavior(*recoveryAction, offerBehavior);
            recoveryActions.push_back(std::move(recoveryAction));
        }

        while (!exitRequested)
        {
            // Do some cyclic task
            usleep(cycleTimeUs);
        }
    }

    rt = ara::core::Deinitialize();

    return 0;
}