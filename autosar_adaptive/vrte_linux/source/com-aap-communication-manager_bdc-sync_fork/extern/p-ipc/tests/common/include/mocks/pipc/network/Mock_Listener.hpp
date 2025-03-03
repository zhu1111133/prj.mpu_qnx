/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_NETWORK_MOCK_LISTENER_HPP
#define PIPC_NETWORK_MOCK_LISTENER_HPP

#include "pipc/ReturnCode.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace network
{
namespace mock
{
template<typename, typename>
class Mock_Listener
{
public:
    template<typename... Args>
    Mock_Listener(Args&&...)
    {
    }

    template<typename... TArgs>
    bool scheduleCommand(TArgs&&...)
    {
        return scheduleCommand_();
    }

    MOCK_METHOD0_T(scheduleCommand_, bool());

    MOCK_METHOD0_T(poll, ReturnCode());

    MOCK_METHOD0_T(start, void());

    MOCK_METHOD0_T(stop, void());
};

} // namespace mock
} // namespace pimp
} // namespace pipc

#endif // PIPC_NETWORK_MOCK_LISTENER_HPP
