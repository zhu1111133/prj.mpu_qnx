#ifndef PIPC_NETWORK_SOCKET_HPP
#define PIPC_NETWORK_SOCKET_HPP

#include "mocks/pipc/network/Mock_TISocket.hpp"
#include "pipc/Config.hpp"
#include "pipc/pimp/ConnectionMode.hpp"

namespace pipc
{
namespace network
{
inline namespace mockin
{
using Socket = testing::NiceMock<mock::Mock_TISocket>;
} // namespace mockin
} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_SOCKET_HPP
