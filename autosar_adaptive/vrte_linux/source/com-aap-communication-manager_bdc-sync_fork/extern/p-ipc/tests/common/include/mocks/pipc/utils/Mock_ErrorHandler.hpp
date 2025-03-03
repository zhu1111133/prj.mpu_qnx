#ifndef PIPC_UTILS_TESTING_MOCK_ERROR_HANDLER_HPP
#define PIPC_UTILS_TESTING_MOCK_ERROR_HANDLER_HPP

#include "pipc/ReturnCode.hpp"
#include "pipc/utils/ErrorType.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace utils
{
namespace mock
{
class Mock_ErrorHandler
{
public:
    MOCK_METHOD3(CriticalError, void(ErrorType, const char*, ReturnCode));
};

} // namespace mock
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_TESTING_MOCK_ERROR_HANDLER_HPP
