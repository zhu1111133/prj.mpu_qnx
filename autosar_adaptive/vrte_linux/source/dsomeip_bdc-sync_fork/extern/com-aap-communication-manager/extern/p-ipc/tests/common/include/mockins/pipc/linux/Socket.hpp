/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LINUX_SOCKET_HPP
#define PIPC_LINUX_SOCKET_HPP

#include "mocks/pipc/linux/Mock_Socket.hpp"

namespace pipc
{
namespace lnx
{
inline namespace mockin
{
using Socket = mock::Mock_Socket;

} // namespace mockin
} // namespace lnx
} // namespace pipc

#endif // PIPC_LINUX_SOCKET_HPP
