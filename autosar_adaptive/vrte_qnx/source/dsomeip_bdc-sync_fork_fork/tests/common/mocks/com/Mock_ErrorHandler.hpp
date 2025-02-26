#ifndef COM_MOCK_ERRORHANDLER_HPP
#define COM_MOCK_ERRORHANDLER_HPP

#include "pipc/ReturnCode.hpp"
#include "pipc/utils/ErrorType.hpp"

#include <gmock/gmock.h>

namespace com
{
namespace mock
{
class Mock_ErrorHandler
{
public:
    MOCK_METHOD1(CriticalError, void(const char*));
};

} // namespace mock
} // namespace com

#endif // COM_MOCK_ERRORHANDLER_HPP
