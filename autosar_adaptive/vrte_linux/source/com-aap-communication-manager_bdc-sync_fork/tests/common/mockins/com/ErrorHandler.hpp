#ifndef COM_ERRORHANDLER_HPP
#define COM_ERRORHANDLER_HPP

#include "mocks/com/Mock_ErrorHandler.hpp"

namespace com
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
extern Mock_ErrorHandler* ErrorHandler;
} // namespace mock

inline namespace mockin
{
class ErrorHandler
{
public:
    static void CriticalError(const char* description)
    {
        mock::ErrorHandler->CriticalError(description);
    }
};

} // namespace mockin
} // namespace com

#endif // COM_ERRORHANDLER_HPP
