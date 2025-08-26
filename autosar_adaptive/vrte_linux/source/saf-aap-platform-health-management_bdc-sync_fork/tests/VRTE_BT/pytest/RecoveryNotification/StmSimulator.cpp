//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <getopt.h>
#include <unistd.h>

#include <csignal>
#include <cstdarg>
#include <cstdlib>

#include "ara/core/initialization.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/phm/recovery_action.h"
#include "bosch/vrte/saf/logging/Logging_ISafetyLogger.hpp"
#include "bosch/vrte/saf/timers/OsClockInterface.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"

using namespace bosch::vrte::saf;

std::atomic<bool> exitRequested{false};

void signal_handler(int)
{
    exitRequested = true;
}

static const char shortOptions[] = "hm:r:i:";

static const struct option longOptions[] = {{"help", no_argument, NULL, 'h'},
                                            {"mode", required_argument, NULL, 'm'},
                                            {"responsetime", required_argument, NULL, 'r'},
                                            {"instances", optional_argument, NULL, 'i'},
                                            {NULL, no_argument, NULL, 0x0}};

class StmRecoveryActionDemo : public ara::phm::RecoveryAction
{
public:
    /// @brief Creation of a RecoveryAction for STM
    /// @param [in] instance  Instance specifier to the PPortPrototype of a Phm RecoveryActionInterface for STM
    StmRecoveryActionDemo(const ara::core::InstanceSpecifier& instance) : ara::phm::RecoveryAction(instance)
    {
    }

    /// @brief The copy constructor for StmRecoveryActionDemo is not supported.
    StmRecoveryActionDemo(const StmRecoveryActionDemo&) = delete;

    /// @brief Default move constructor for StmRecoveryActionDemo
    /// @param [in,out] StmRecoveryActionDemo&&  rvalue reference of the StmRecoveryActionDemo object which
    ///                                          shall be moved
    StmRecoveryActionDemo(StmRecoveryActionDemo&&) noexcept = default;

    /// @brief The copy assignment operator for StmRecoveryActionDemo is not supported.
    StmRecoveryActionDemo& operator=(const StmRecoveryActionDemo&) & = delete;

    /// @brief Default move assignment operator for StmRecoveryActionDemo
    /// @param [in,out] StmRecoveryActionDemo&&  rvalue reference of the StmRecoveryActionDemo object which
    ///                                          shall be moved
    /// @return Reference of the moved StmRecoveryActionDemo object
    StmRecoveryActionDemo& operator=(StmRecoveryActionDemo&&) & noexcept = default;

    /// @brief RecoveryHandler for STM
    /// @param [in] executionError  Information on detected error, shall give further
    ///                             information for error recovery.
    /// @param [in] supervision     The type of local supervision which failed
    void RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                         ara::phm::TypeOfSupervision supervision) override;

    /// Delay in response for recovery action (in milliseconds) for testing purpose
    int64_t delayResponseMs;
};

void StmRecoveryActionDemo::RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                                            ara::phm::TypeOfSupervision supervision)
{
    logging::ISafetyLogger& logger_r{logging::ISafetyLogger::getInstance(logging::ELoggerName::errorManagement)};
    ara::core::String strMessage;

    // This dummy function simulates the different response time (in microseconds) for recovery handler.
    timers::NanoSecondType timeStart{timers::OsClock::getMonotonicSystemClock()};
    timers::NanoSecondType timeEnd = static_cast<timers::NanoSecondType>(timeStart + (delayResponseMs * 1000000));

    logger_r.logMessage(logging::ELogType::inform,
                        "StmSimulator: Start timestamp (nanoseconds) : ", static_cast<uint64_t>(timeStart));
    logger_r.logMessage(logging::ELogType::inform, "StmSimulator: Execution error is ",
                        static_cast<uint32_t>(executionError.executionError));
    logger_r.logMessage(logging::ELogType::inform,
                        "StmSimulator: Impacted FG: ", executionError.functionGroup.short_name);
    logger_r.logMessage(logging::ELogType::inform,
                        "StmSimulator: Type of failed supervision: ", static_cast<uint32_t>(supervision));

    timers::OsClockInterface clockIf;
    struct timespec sleeptime
    {
        .tv_sec = 0, .tv_nsec = 1000000
    };
    while (timers::OsClock::getMonotonicSystemClock() < timeEnd)
    {
        // simulate delay until end time is reached
        // sleep 1ms every time to avoid busy waiting
        clockIf.clockNanosleep(CLOCK_MONOTONIC, 0, &sleeptime, NULL);
    }
}

int main(int32_t argc, char* argv[])
{
    int64_t stateModeArg = 0;
    int64_t delayResponseMsArg = INT64_MAX;
    int32_t varOption;
    int64_t instances = 1;
    useconds_t cycleTimeUs{1000 * 1000};

    std::signal(SIGTERM, signal_handler);
    std::signal(SIGINT, signal_handler);

    // Fetch options from commandline arguments
    while ((varOption = getopt_long(argc, argv, shortOptions, longOptions, NULL)) != -1)
    {
        switch (varOption)
        {
            case 'm':
                stateModeArg = strtol(optarg, NULL, 0);
                break;
            case 'r':
                delayResponseMsArg = strtol(optarg, NULL, 0);
                break;
            case 'i':
                instances = strtol(optarg, NULL, 0);
                break;
            case 'h':
                std::cout << "Usage: StmSimulator [options]" << std::endl;
                std::cout << " -h, --help	        print the help message" << std::endl;
                std::cout << " -m, --mode           set mode of recovery handler (1 - offer, 0 - stop offer)"
                          << std::endl;
                std::cout << " -r, --responsetime   set response time in milliseconds" << std::endl;
                std::cout << " -i, --instances      will offer as many recovery action instances" << std::endl;
                break;
            default:
                // incorrect option
                stateModeArg = 0;
                delayResponseMsArg = INT64_MAX;
        }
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

    // Construct Recovery Actions
    ara::core::Vector<std::unique_ptr<StmRecoveryActionDemo>> recoveryActions;
    recoveryActions.reserve(instances);
    for (const auto& instanceSpec : instanceSpecifier)
    {
        ara::core::InstanceSpecifier stmInstance{ara::core::InstanceSpecifier::Create(instanceSpec).Value()};

        auto recoveryAction = std::make_unique<StmRecoveryActionDemo>(stmInstance);
        recoveryAction->delayResponseMs = delayResponseMsArg;
        if (stateModeArg == 1)
        {
            auto offerResult = recoveryAction->Offer();
        }
        else if (stateModeArg == 0)
        {
            recoveryAction->StopOffer();
        }
        else
        {
            // invalid option
        }
        recoveryActions.push_back(std::move(recoveryAction));
    }

    while (!exitRequested)
    {
        // Do some cyclic task
        usleep(cycleTimeUs);
    }

    rt = ara::core::Deinitialize();

    return 0;
}