#ifndef PIPC_UTILS_ERRORHANDLER_HPP
#define PIPC_UTILS_ERRORHANDLER_HPP

#include "mocks/pipc/utils/Mock_ErrorHandler.hpp"

namespace pipc
{
namespace utils
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
static Mock_ErrorHandler* ErrorHandler = nullptr;

static bool CallExitInCriticalError = true;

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
        // Call exit(1) instead of abort to enable CTC++ to still generate coverage
        // TODO: Clean up test of Semaphores for QNX
        if (mock::CallExitInCriticalError)
        {
            exit(1);
        }
    }
};

} // namespace mockin
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_ERRORHANDLER_HPP
