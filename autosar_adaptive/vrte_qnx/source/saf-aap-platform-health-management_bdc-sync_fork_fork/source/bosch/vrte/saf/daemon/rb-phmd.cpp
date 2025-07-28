//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2020-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <sys/types.h>

#include <cstdint>
#include <iostream>

#include "bosch/vrte/saf/common/PhmSignalHandler.hpp"
#include "bosch/vrte/saf/daemon/PhmDaemon.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/watchdog/WatchdogImpl.hpp"

#ifdef BINARY_TEST_ENABLE_HEAP_MEASUREMENT
#    include "bosch/vrte/saf/heap/tracer.hpp"
#endif

#ifdef UNITTEST_MAIN_TO_FUNCTION
#    include "MockInitialization.h"
#else
#    include <ara/core/initialization.h>
#    include <ara/log/sync.h>
#endif

#ifdef UNITTEST_MAIN_TO_FUNCTION
std::weak_ptr<AraCoreInitializationMock> araCoreInitializationMock_ptr;
#endif

namespace
{
/// @brief Timestamp when main method starts
struct timespec startTime
{
    0, 0
};

/// @brief Timestamp when initialization finishes (just before kRunning is reported)
// coverity[autosar_cpp14_m3_4_1_violation] block scope definition is intentionally avoided for maintainability
struct timespec initFinishedTime
{
    0, 0
};

/// @brief Start the measurement of the initialization process
/// @param[in] f_osClock_r Clock abstraction
void startMeasurement(const bosch::vrte::saf::timers::OsClockInterface& f_osClock_r)
{
    // In case getting the timestamp fails, the resulting measurement will be 0
    (void)f_osClock_r.clockGetTime(&startTime);
}
/// @brief Stop the measurement of the initialization process
/// Prints out the time it took for initialization
/// @param[in] f_osClock_r Clock abstraction
/// @param[in] f_logger_r The logger for logging the measured time
void endMeasurement(const bosch::vrte::saf::timers::OsClockInterface& f_osClock_r,
                    bosch::vrte::saf::logging::PhmLogger& f_logger_r)
{
    // In case getting the timestamp fails, the resulting measurement will be 0
    (void)f_osClock_r.clockGetTime(&initFinishedTime);
    // coverity[autosar_cpp14_a4_7_1_violation] monotonic clock is used, so the time difference is always positive
    const long secDiff{initFinishedTime.tv_sec - startTime.tv_sec};
    // coverity[autosar_cpp14_a4_7_1_violation] monotonic clock is used, so the time difference is always positive
    const long nsDiff{initFinishedTime.tv_nsec - startTime.tv_nsec};
    // coverity[autosar_cpp14_a4_7_1_violation] max long 2,147,483,647 ms which ~ 24.8 days which nobody will wait for
    const long ms{(secDiff * 1000 /*ms per sec*/) + (nsDiff / 1000000 /*ns per ms*/)};
    f_logger_r.LogDebug() << "Phm Daemon: Initialization took " << ms << " ms";
}
}  // namespace

/// @file rb-phmd.cpp
/// @brief Main function and thus entry point of the PHM daemon
/// @param[in] argc Number of command line arguments (first argument is the executable name itself)
/// @param[in] argv Array pointing to the command line arguments (first argument is the executable name itself)
/// @return execution status of PHM daemon to the operating system
/// - 0 on successful execution
/// - EXIT_FAILURE (1) if initialization could not be performed due to an error
/// @details
/// 1. Initializes ara::core
/// 2. Register signal handling
/// 3. Set up the logger and a PhmDaemon object
/// 4. Initialize the PhmDaemon object
/// 5. Enters the cyclic loop if initialization was successful (cyclic loop can be terminated by a signal received)
/// 6. De-initialize ara::core after the cyclic execution
#ifdef UNITTEST_MAIN_TO_FUNCTION
int rb_phmd_main(int argc, char** argv)
#else
int main(int argc, char** argv)
#endif
{
    int returnValue{EXIT_SUCCESS};

    // Overall try-catch block for exception handling
    try
    {
        if (!bosch::vrte::saf::common::PhmSignalHandler::ignoreTerminationSignals())
        {
            return EXIT_FAILURE;
        }

        bosch::vrte::saf::timers::OsClockInterface osClock{};
        startMeasurement(osClock);

        ara::core::Result<void> rt{ara::core::Initialize()};
        if (rt.HasValue() == false)
        {
            ara::core::ErrorCode ec{rt.Error()};
            std::cerr << "Phm Daemon: ara::core initialization error: " << ec.Message() << "[" << ec.SupportData()
                      << "]\n";
            return EXIT_FAILURE;
        }

        bosch::vrte::saf::logging::PhmLogger& logger_r{
            bosch::vrte::saf::logging::PhmLogger::getLogger(bosch::vrte::saf::logging::PhmLogger::EContext::factory)};
        std::unique_ptr<bosch::vrte::saf::watchdog::IWatchdogIf> watchdog{};
        watchdog = std::make_unique<bosch::vrte::saf::watchdog::WatchdogImpl>();
        bosch::vrte::saf::daemon::PhmDaemon daemon{osClock, logger_r, std::move(watchdog)};

        // coverity[autosar_cpp14_a15_5_2_violation] This warning comes from pipc-sa(external library)
        const bosch::vrte::saf::daemon::PhmDaemon::EInitCode initResult{daemon.init(argc, argv)};

        if (bosch::vrte::saf::daemon::PhmDaemon::EInitCode::kNoError == initResult)
        {
            endMeasurement(osClock, logger_r);
            ara::exec::ExecutionClient client{};

#ifdef BINARY_TEST_ENABLE_HEAP_MEASUREMENT
            bosch::vrte::saf::heap::Tracer::Enable();
#endif
            const bool isRunning{
                daemon.startCyclicExec(client, bosch::vrte::saf::common::PhmSignalHandler::receivedTerminationSignal)};

            if (!isRunning)
            {
                logger_r.LogError() << "Phm Daemon: Start of cyclic execution failed.";
                returnValue = EXIT_FAILURE;
            }
        }
        else if (bosch::vrte::saf::daemon::PhmDaemon::EInitCode::kPrintHelpOrVersion == initResult)
        {
            logger_r.LogInfo() << "Phm Daemon: will exit.";
        }
        else
        {
            logger_r.LogError() << "Phm Daemon: Initialization failed!";
            returnValue = EXIT_FAILURE;
        }

        // Workaround for PWI #58150
        ara::log::Sync();

        rt = ara::core::Deinitialize();
        if (rt.HasValue() == false)
        {
            ara::core::ErrorCode ec{rt.Error()};
            std::cerr << "Phm Daemon: ara::core deinitialize error: " << ec.Message() << "[" << ec.SupportData()
                      << "]\n";
            returnValue = EXIT_FAILURE;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Phm Daemon: Initialization failed due to standard exception: " << e.what() << ".\n";
        returnValue = EXIT_FAILURE;
    }
    catch (...)
    {
        std::cerr << "Phm Daemon: Initialization failed due to exception!\n";
        returnValue = EXIT_FAILURE;
    }

    return returnValue;
}
