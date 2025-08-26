#ifndef COM_ERRORHANDLER_HPP
#define COM_ERRORHANDLER_HPP

#include "mocks/com/Mock_ErrorHandler.hpp"

namespace com
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
static Mock_ErrorHandler* ErrorHandler;
} // namespace mock

class ErrorHandler
{
public:
    static void CriticalError(const char* description)
    {
        mock::ErrorHandler->CriticalError(description);
    }
};

} // namespace pipc

#endif // COM_ERRORHANDLER_HPP
