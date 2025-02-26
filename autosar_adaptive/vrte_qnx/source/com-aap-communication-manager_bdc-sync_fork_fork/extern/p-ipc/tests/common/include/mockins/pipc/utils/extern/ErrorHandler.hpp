//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_UTILS_ERRORHANDLER_HPP
#define PIPC_UTILS_ERRORHANDLER_HPP

#include "mocks/pipc/utils/Mock_ErrorHandler.hpp"

namespace pipc
{
namespace utils
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object.
 * Extern is used in order to have only one mock instance across multiple source files in the same binary file
 */
extern Mock_ErrorHandler* ErrorHandler;

extern bool CallExitInCriticalError;

} // namespace mock

inline namespace mockin
{
class ErrorHandler
{
public:
    static void CriticalError(ErrorType type, const char* description, ReturnCode returnCode = ReturnCode::kGeneralError)
    {
        // For debugging
        if (type == ErrorType::kPosix)
        {
            perror(description);
        }
        if (mock::ErrorHandler)
        {
            mock::ErrorHandler->CriticalError(type, description, returnCode);
        }

        // TODO: Clean up test of Semaphores for QNX
        if (mock::CallExitInCriticalError)
        {
            exit(1);
        }
    }

    static void Error(ErrorType type, const char* description)
    {
        // For debugging
        if (type == ErrorType::kPosix)
        {
            perror(description);
        }
        if (mock::ErrorHandler)
        {
            mock::ErrorHandler->Error(type, description);
        }
    }
};

} // namespace mockin
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_ERRORHANDLER_HPP
