/// © 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#ifndef COM_ERRORHANDLER_HPP
#define COM_ERRORHANDLER_HPP

#include "ara/core/error_code.h"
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

    static void CriticalError(ara::core::ErrorCode errorCode)
    {
        CriticalError(errorCode.Domain().Message(errorCode.Value()));
    }
};

} // namespace mockin
} // namespace com

#endif // COM_ERRORHANDLER_HPP
