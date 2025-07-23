/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_NETWORK_PTMPLAYER_HPP
#define PIPC_NETWORK_PTMPLAYER_HPP

#include "pipc/protocol/DefaultLayer.hpp"

namespace pipc
{
namespace network
{
/**
 * @brief PTMP Layer for PIMP Sockets.
 *
 * The PTMP Layer on the network layer simply passes the received messages.
 */
using PtmpLayer = protocol::DefaultLayer;

} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_PTMPLAYER_HPP
