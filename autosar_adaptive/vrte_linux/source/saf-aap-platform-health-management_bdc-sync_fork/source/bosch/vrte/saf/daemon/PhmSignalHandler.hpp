//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file PhmSignalHandler.hpp
/// @brief Signal Handler implementation to be used for daemon executable.

#ifndef PHMSIGNALHANDLER_HPP_INCLUDED
#define PHMSIGNALHANDLER_HPP_INCLUDED

/* RULECHECKER_comment(0, 4, check_include_signal, "csignal is used for signal handling", true_no_defect) */
#include <atomic>
#include <csignal>
#include <cstdlib>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace daemon
{

/// @brief Signal Handler class to be used for daemon executable
class PhmSignalHandler
{
public:
    /// @brief Default Constructor
    PhmSignalHandler() = delete;

    /// @brief Received Termination Signal Flag
    /// @details Flag which shall be set incase PHM daemon receives any signal.
    /// The flag is declared as atomic to ensure that in case the signal handler is executed in a
    /// separate thread, the read and write access to this flag will be atomic in nature.
    static std::atomic<bool> receivedTerminationSignal;

    /// @brief Signal handler structure
    /* RULECHECKER_comment(0, 4, check_union_object, "struct sigaction is internally having\
     union type from the standard header signal.h", true_low) */
    static struct sigaction act;

    /// @brief Signal handler
    /// @details Signal handler for handling various signals like SIGTERM, SIGINT, etc.
    /// This function sets a receivedTerminationSignal flag to true indicating it has received a signal.
    /// @param [in] f_signo  Signal number received (this argument is passed by the Kernel
    /// on triggering a signal to rb-phmd).
    static void sigHandler(int f_signo) noexcept(true);

    /// @brief Register Signal handler
    /// @details Function to register the signal handlers for different signals which can be handled.
    /// @return Attaching success (true), otherwise failed (false)
    static bool registerHandler(void) noexcept(true);

    /// @brief Set termination signals SIGINT and SIGTERM to be ignored
    /// @return True, if configuring process to ignore those signals succeeded, else false
    static bool ignoreTerminationSignals(void) noexcept(true);
};

}  // namespace daemon
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
