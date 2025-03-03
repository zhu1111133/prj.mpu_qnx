#ifndef COM_SD_FIND_SERVICE_DISPATCHER_HPP
#define COM_SD_FIND_SERVICE_DISPATCHER_HPP

#include "com/Types.hpp"
#include "sd/Service.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace sd
{
inline namespace mockin
{
class FindServiceDispatcher
{
public:
    void start()
    {
    }

    void stop()
    {
    }

    MOCK_METHOD2(addFindServiceHandler, void(FindServiceHandle, const FindServiceHandler&));

    MOCK_METHOD2(addFindServiceInvocation, void(ServiceHandleContainer&, FindServiceHandle));

    MOCK_METHOD1(removeFindServiceHandler, bool(FindServiceHandle));
};

} // namespace mockin
} // namespace sd
} // namespace com

#endif // COM_SD_FIND_SERVICE_DISPATCHER_HPP
