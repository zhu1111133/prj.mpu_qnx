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

#ifndef PHMDAEMONCMDLINEPARSER_HPP_INCLUDED
#define PHMDAEMONCMDLINEPARSER_HPP_INCLUDED

#include <unistd.h>

#include <iostream>

#include "bosch/vrte/saf/daemon/PhmDaemonConfig.hpp"
#include "bosch/vrte/saf/daemon/VersionInfo_RbPhmd.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace daemon
{

/// @brief Parse and evaluate the arguments given to the PHM daemon
///
/// @tparam OStreamType Type of the output stream is configurable via this template
/// parameter to perform dependency injection for
/// - testing purposes primarily and
/// - to enable the exchange of the output stream used easily (for safety-relevant releases of the PHM)
///
/// @details The class is final, as no derived class is needed.
/// @todo Replace std::ostream as a default
/// @todo Provide an interface for getopt() function for:
/// - to be able to replace the getopt() with a safe option parsing function (as a replacement for getopt() function)
/// - to perform extended fault injection tests for the command line parser
/// @todo Provide a parser accepting a
template <typename OStreamType = std::ostream>
class PhmDaemonCmdLineParser final
{
public:
    /// @brief Ctor
    /// @param[in] f_ostream Reference to a stream object (like std::cout) to print out
    /// parse infos and errors
    // cppcheck-suppress constParameter
    explicit PhmDaemonCmdLineParser(OStreamType& f_ostream = std::cout) noexcept : ostream{f_ostream}
    {
    }

    /// @brief Parse the options given to the daemon process
    /// @param[in] f_argc Number of arguments (first argument is the executable name)
    /// @param[in] f_argv Array pointing to the arguments
    /// @return
    /// - 0 if parsing was successful and we can proceed with initialization
    /// - -1 if an error occurred or an option for direct termination
    /// was specified.
    ///
    /// @details Coverage justification for default case:
    /// the real getopt() function is used in unit tests as in the productive embedded code,
    /// which, on any unknown argument produces a '?' char, which is covered by tests.
    /// The default case is made as fallthrough for the unkown char case
    /// which will end the loop and returns the method. So even if getopt() would
    /// not produce a '?' char, the default fallthrough will terminate the loop.
    int8_t parseOptions(int f_argc, char* const* f_argv) const noexcept
    {
        int8_t result{0};

        while (0 == result)
        {
            const int c{::getopt(f_argc, f_argv, "vh")};
            if (c == -1)
            {
                break;
            }
            else
            {
                // coverity[autosar_cpp14_a4_7_1_violation] getopt will return one of {char, -1}
                switch (static_cast<char>(c))
                {
                    case 'v':
                    {
                        printVersion();
                        result = 1;  // terminates the loop
                        break;
                    }
                    case 'h':
                    {
                        printUsage();
                        result = 1;  // terminates the loop
                        break;
                    }
                    default:
                    {
                        printUsage();
                        result = -1;  // terminates the loop
                        break;
                    }
                }
            }
        }

        // Resetting getopt, as it uses global variables in the process to operate properly.
        // All subsequent calls to getopt would fail and no parsing occurs, if it's not reset.
        optind = 1;

        return result;
    }

private:
    /// @brief Print out the current version and info to the user
    void printVersion() const noexcept
    {
        ostream << "Adaptive AUTOSAR release " << PhmDaemonConfig::getApRelease()
                << " of Platform Health Management Daemon\n"
                << "Name and version of Platform Health Management daemon binary:\n"
                << VersionInfo_RbPhmd() << "\n"
                << "This daemon determines global supervision state based on the supervision of\n"
                << "applications, each <periodicity> ms\n"
                << "and triggers configured actions based on the result of evaluation.\n"
                << "Default value of <periodicity> is 10 ms.\n"
                << "The <periodicity> can be changed by providing a machine configuration file\n"
                << "\n";
    }

    /// @brief Print out the help to the user
    void printUsage() const noexcept
    {
        ostream << "Syntax: rb-phmd -h\n"
                << "        rb-phmd -v\n"
                << "\n";

        ostream << "Options:\n"
                << " -h Displays this help\n"
                << " -v Displays version information\n"
                << "\n";
    }

    /// @brief Output stream for info/error messages for the user
    OStreamType& ostream;
};

}  // namespace daemon
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
