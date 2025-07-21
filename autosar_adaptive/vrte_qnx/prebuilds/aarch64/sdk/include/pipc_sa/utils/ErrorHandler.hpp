//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_UTILS_ERRORHANDLER_HPP
#define PIPC_SA_UTILS_ERRORHANDLER_HPP

#include "ErrorType.hpp"
#include "pipc_sa/ReturnCode.hpp"
#include "pipc_sa/logger/Logger.hpp"
#include "pipc_sa/psx/Psx.hpp"

#include <cstring>

#ifndef PIPC_SA_NORETURN
// clang-format off
#define PIPC_SA_NORETURN [[noreturn]]
// clang-format on
#endif

namespace pipc_sa
{
namespace utils
{
/**
 * @brief Class to receive errors and act upon them.
 *
 * This is a (first) wrapper to decide an action to be taken, once
 * an error has been detected. It is currently used to exit the
 * program in case of critical errors in normal code.
 *
 * @todo
 * We don't have a clear concept on error handling yet,
 * this needs to be defined. Currently this class is mainly used for
 * wrapping any exit(1) calls to mock them in tests, and also to be able
 * to print debug messages for posix errors.
 *
 * Some ideas:
 * We could derive class-specific error callbacks for more elegant
 * error handling in the code.
 * For example: Let there be an ErrorHandler for class pub_sub and additional
 * error sources like PublisherBase, which also receive the PublisherBase object.
 * Then we can easily change the callbacks to print more or less detail and
 * prefix the messages with info like "PublisherBase: " in the error callback
 */
class ErrorHandler
{
public:
    /**
     * @brief Callback for a critical error.
     *
     * The intent of this function is to have a hook for handling
     * critical errors. We currently print a debug message and then
     * shut down the process.
     * @param type Error type. default is kGeneral.
     *      In case of POSIX errors, use kPosix
     * @param description Some additional textual description of ther error.
     *      In case of POSIX errors, use this value to specify the posix function that was called.
     *      Default is "unknown"
     * @param returnCode A returnCode that is available in the context of the error. Default is kGeneralError.
     */
    PIPC_SA_NORETURN static void CriticalError(ErrorType type          = ErrorType::kGeneral,
                                            const char* description = "unknown",
                                            ReturnCode returnCode   = ReturnCode::kGeneralError)
    {
        switch (type)
        {
        case ErrorType::kGeneral:
        {
            PIPC_SA_LOG_FATAL() << "General error with code " << ToString(returnCode) << ": " << description;
            break;
        }
        case ErrorType::kPosix:
        {
            PIPC_SA_LOG_FATAL() << description << " : " << std::strerror(errno);
            break;
        }
        }
        // keyword-check-suppress
        psx::abort();
    }

    /**
     * @brief Callback for an error.
     *
     * The intent of this function is to have a hook for handling
     * non-critical errors. We currently print a debug message.
     */
    static void Error(ErrorType type, const char* description)
    {
        switch (type)
        {
        case ErrorType::kGeneral:
        {
            PIPC_SA_LOG_ERROR() << description;
            break;
        }
        case ErrorType::kPosix:
        {
            PIPC_SA_LOG_ERROR() << description << " : " << std::strerror(errno);
            break;
        }
        }
    }
};

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_ERRORHANDLER_HPP
