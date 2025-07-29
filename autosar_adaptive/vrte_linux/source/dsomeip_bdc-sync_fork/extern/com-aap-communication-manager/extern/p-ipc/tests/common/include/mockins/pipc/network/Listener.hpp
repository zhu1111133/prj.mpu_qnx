/// @copyright : 2022 Robert Bosch GmbH. All rights reserved

#ifndef PIPC_NETWORK_LISTENER_HPP
#define PIPC_NETWORK_LISTENER_HPP

#include "mocks/pipc/network/Mock_Listener.hpp"

namespace pipc
{
namespace network
{
inline namespace mockin
{
template<typename TReceiver, typename TSocket = void>
using Listener = mock::Mock_Listener<TReceiver, TSocket>;

} // namespace mockin
} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_LISTENER_HPP
