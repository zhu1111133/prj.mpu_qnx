//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <sys/types.h>

#include <cstdint>
#include <iostream>

#include "bosch/vrte/saf/daemon/PhmDaemon.hpp"
#include "bosch/vrte/saf/daemon/PhmSignalHandler.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/watchdog/WatchdogImpl.hpp"

#ifdef UNITTEST_MAIN_TO_FUNCTION
#    include "MockInitialization.h"
#else
#    include <ara/core/initialization.h>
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
struct timespec initFinishedTime
{
    0, 0
};
/// @brief Start the measurement of the initialization process
/// @param[in] f_osClock_r Clock abstraction
void startMeasurement(const bosch::vrte::saf::timers::OsClockInterface& f_osClock_r)
{
    // In case getting the timestamp fails, the resulting measurement will be 0
    (void)f_osClock_r.clockGetTime(CLOCK_MONOTONIC, &startTime);
}
/// @brief Stop the measurement of the initialization process
/// Prints out the time it took for initialization
/// @param[in] f_osClock_r Clock abstraction
/// @param[in] f_logger_r The logger for logging the measured time
void endMeasurement(const bosch::vrte::saf::timers::OsClockInterface& f_osClock_r,
                    bosch::vrte::saf::logging::PhmLogger& f_logger_r)
{
    // In case getting the timestamp fails, the resulting measurement will be 0
    (void)f_osClock_r.clockGetTime(CLOCK_MONOTONIC, &initFinishedTime);
    const auto secDiff = initFinishedTime.tv_sec - startTime.tv_sec;
    const auto nsDiff = initFinishedTime.tv_nsec - startTime.tv_nsec;
    const auto ms = (secDiff * 1000 /*ms per sec*/) + (nsDiff / 1000000 /*ns per ms*/);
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
    if (!bosch::vrte::saf::daemon::PhmSignalHandler::ignoreTerminationSignals())
    {
        return EXIT_FAILURE;
    }

    bosch::vrte::saf::timers::OsClockInterface osClock{};
    startMeasurement(osClock);

    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    bosch::vrte::saf::logging::PhmLogger& logger_r{
        bosch::vrte::saf::logging::PhmLogger::getLogger(bosch::vrte::saf::logging::PhmLogger::EContext::factory)};
    std::unique_ptr<bosch::vrte::saf::watchdog::IWatchdogIf> watchdog;
    watchdog = std::make_unique<bosch::vrte::saf::watchdog::WatchdogImpl>();
    bosch::vrte::saf::daemon::PhmDaemon daemonWorker{osClock, logger_r, std::move(watchdog)};
    int returnValue = 0;

    // Overall try-catch block for exception handling
    try
    {
        const auto initResult = daemonWorker.init(argc, argv);

        if (bosch::vrte::saf::daemon::PhmDaemon::EInitCode::kNoError == initResult)
        {
            endMeasurement(osClock, logger_r);
            ara::exec::ExecutionClient client{};
            daemonWorker.cyclic(client, bosch::vrte::saf::daemon::PhmSignalHandler::receivedTerminationSignal);
        }
        else if (bosch::vrte::saf::daemon::PhmDaemon::EInitCode::kPrintHelpOrVersion == initResult)
        {
            logger_r.LogInfo() << "PHM Daemon: Daemon process will exit.";
            returnValue = EXIT_SUCCESS;
        }
        else
        {
            logger_r.LogError()
                << "PHM Daemon: Initialization of the PHM daemon failed! PHM daemon process will be terminated.";
            returnValue = EXIT_FAILURE;
        }

        rt = ara::core::Deinitialize();
        if (rt.HasValue() == false)
        {
            ara::core::ErrorCode ec = rt.Error();
            std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
            returnValue = EXIT_FAILURE;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Initialization of the PHM daemon failed due to standard exception " << e.what() << ", "
                  << "PHM daemon process will be terminated.\n";
        returnValue = EXIT_FAILURE;
    }
    catch (...)
    {
        std::cerr
            << "Initialization of the PHM daemon failed due to exception! PHM daemon process will be terminated.\n";
        returnValue = EXIT_FAILURE;
    }

    return returnValue;
}
