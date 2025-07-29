//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "bosch/vrte/saf/daemon/PhmSignalHandler.hpp"

#include <cassert>
#include <iostream>
#include <map>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace daemon
{
std::atomic<bool> PhmSignalHandler::receivedTerminationSignal{false};

/* RULECHECKER_comment(0, 4, check_union_object, "struct sigaction is internally having\
 union type from the standard header signal.h", true_low) */
// Signal handler structure
struct sigaction PhmSignalHandler::act
{
};

void PhmSignalHandler::sigHandler(int f_signo) noexcept(true)
{

    if ((f_signo == SIGINT) || (f_signo == SIGTERM))
    {
        PhmSignalHandler::receivedTerminationSignal = true;
        return;
    }

    // Method called for invalid signal
    assert(false);
}

bool PhmSignalHandler::ignoreTerminationSignals(void) noexcept(true)
{
    /* RULECHECKER_comment(0, 3, check_union_object, "struct sigaction is internally having\
     union type from the standard header signal.h", true_low) */
    struct sigaction ignoreSignal;
    // Initialize a set to contain no signals
    if (sigemptyset(&ignoreSignal.sa_mask) != 0)
    {
        return false;
    }
    /* RULECHECKER_comment(0,4, check_c_style_cast, "External POSIX API", true_low) */
    /* RULECHECKER_comment(0,3, check_cast_integer_to_pointer, "External POSIX API", true_low) */
    // Set signal handler to ignore this signal
    ignoreSignal.sa_handler = SIG_IGN;
    // Since, no special flag settings are required, it is set to 0
    ignoreSignal.sa_flags = 0;

    bool success = true;
    if (-1 == sigaction(SIGTERM, &ignoreSignal, NULL))
    {
        std::cerr << "ERROR: Calling sigaction() to ignore SIGTERM failed!" << std::endl;
        success = false;
    }
    if (-1 == sigaction(SIGINT, &ignoreSignal, NULL))
    {
        std::cerr << "ERROR: Calling sigaction() to ignore SIGINT failed!" << std::endl;
        success = false;
    }

    return success;
}

// Function to register the signal handlers for different signals which can be handled.
//  Notes:
//     1. Not all signals can be handled (e.g., SIGKILL and SIGSTOP cannot be handled)
//     2. Handlers for the signals which STOP a process (changes the state to STOPPED) are not caught
//        because, rb-phmd should not be terminated for these signals.
//        Example: SIGTSTP, SIGTTIN, SIGTTOU
bool PhmSignalHandler::registerHandler(void) noexcept(true)
{
    // Initialize a set to contain no signals
    if (sigemptyset(&PhmSignalHandler::act.sa_mask) != 0)
    {
        return false;
    }
    // Register the signal handler function
    PhmSignalHandler::act.sa_handler = PhmSignalHandler::sigHandler;
    // Since, no special flag settings are required, it is set to 0
    PhmSignalHandler::act.sa_flags = 0;

    bool isSuccess = true;

    if (-1 == sigaction(SIGTERM, &act, NULL))
    {
        std::cerr << "ERROR: Calling sigaction() to catch SIGTERM failed!" << std::endl;
        isSuccess = false;
    }
    if (-1 == sigaction(SIGINT, &act, NULL))
    {
        std::cerr << "ERROR: Calling sigaction() to catch SIGINT failed!" << std::endl;
        isSuccess = false;
    }

    return isSuccess;
}

}  // namespace daemon
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
