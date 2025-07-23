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
struct FindServiceDispatcherId
{
    NetworkBindingEnum binding_;
    FindServiceId handleId_;
};

class FindServiceDispatcher
{
public:
    void start()
    {
    }

    void stop()
    {
    }

    MOCK_METHOD2(addFindServiceHandler, void(FindServiceDispatcherId, const FindServiceHandler&));

    MOCK_METHOD2(addFindServiceInvocation, void(ServiceHandleContainer&, FindServiceDispatcherId));

    MOCK_METHOD1(removeFindServiceHandler, bool(FindServiceDispatcherId));
};

} // namespace mockin
} // namespace sd
} // namespace com

#endif // COM_SD_FIND_SERVICE_DISPATCHER_HPP
