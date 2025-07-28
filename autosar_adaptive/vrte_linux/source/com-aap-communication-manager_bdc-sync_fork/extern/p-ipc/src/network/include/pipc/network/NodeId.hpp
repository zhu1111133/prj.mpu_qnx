/// @copyright : 2022 Robert Bosch GmbH. All rights reserved

#ifndef PIPC_NETWORK_NODEID_HPP
#define PIPC_NETWORK_NODEID_HPP

#include <cstdint>

namespace pipc
{
namespace network
{
/**
 * @brief Definition of an Id for a Node.
 *
 * A node represents one process in PIPC, its Node Id being a UUID to identify it.
 */
using NodeId = uint8_t;
} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_NODEID_HPP
