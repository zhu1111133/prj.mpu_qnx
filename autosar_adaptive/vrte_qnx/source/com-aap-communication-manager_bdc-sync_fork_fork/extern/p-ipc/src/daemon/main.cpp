//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "pipc/daemon/Daemon.hpp"
#include "pipc/logger/Logger.hpp"

#include <csignal>

using namespace pipc;

/* RULECHECKER_comment(0, 100, check_definition_duplicate, "False Positive", true_no_defect) */

/**
 * @brief Get daemon instance.
 */
daemon::Daemon& GetMyDaemon()
{
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true) */
    // clang-format on
    static daemon::Daemon daemon{};
    return daemon;
}

/**
 * @brief Get stop signal instance.
 */
utils::Semaphore& GetStopSignal()
{
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true) */
    // clang-format on
    static utils::Semaphore signal{0, false};
    return signal;
}

/**
 * @brief Handler for termination signals.
 *
 * Posts a signal to wake up the main thread and stop the daemon.
 */
void sigint_handler(int)
{
    GetStopSignal().post();
}

/**
 * @brief Main function of the daemon.
 */
int main()
{
    int ret{0};
    try
    {
        daemon::Daemon& myDaemon     = GetMyDaemon();
        utils::Semaphore& stopSignal = GetStopSignal();

        // clang-format off
        /* RULECHECKER_comment(2, 1, check_c_style_cast, "This is the definition provided by the OS and does a C-style cast.", true) */
        // clang-format on
        if (signal(SIGINT, sigint_handler) == SIG_ERR)
        {
            std ::cerr << "Error installing signal handler for SIGINT";
            return 1;
        }

        // clang-format off
        /* RULECHECKER_comment(2, 1, check_c_style_cast, "This is the definition provided by the OS and does a C-style cast.", true) */
        // clang-format on
        if (signal(SIGTERM, sigint_handler) == SIG_ERR)
        {
            std ::cerr << "Error installing signal handler for SIGTERM";
            return 1;
        }

        myDaemon.start();
        stopSignal.wait();
        myDaemon.stop();
    }
    catch (...)
    {
        PIPC_LOG_ERROR() << "Daemon main function caught an exception.";
        ret = 1;
    }
    return ret;
}
