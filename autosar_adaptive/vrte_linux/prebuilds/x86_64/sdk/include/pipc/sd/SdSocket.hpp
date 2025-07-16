/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_SD_SDSOCKET_HPP
#define PIPC_SD_SDSOCKET_HPP

#include "pipc/network/Socket.hpp"

#include <cstring>

namespace pipc
{
namespace sd
{
/**
 * @brief Socket used for communication between SD server and client.
 *
 * @remark
 * Sockets are named PIPC_PREFIX_SD_SOCKETS<nodeId>.
 */
class SdSocket : public network::Socket
{
    // Required to represent the node id number in the socket path.
    static_assert(PIPC_MAX_NODES <= 255, "Max no. of nodes must fit within a uint8.");

public:
    /** @brief We adhere to the TISocket interface. */
    operator network::TISocket<SdSocket>&()
    {
        return *reinterpret_cast<network::TISocket<SdSocket>*>(this);
    }

    /**
     * @brief Create a socket with the given node id.
     *
     * @param nodeId The node id of the socket.
     * @return ReturnCode kOk or error code.
     */
    ReturnCode create(network::NodeId nodeId)
    {
        // Longest path: <PIPC_PREFIX_SD_SOCKETS> + "/" + "xyz"
        char path[sizeof(PIPC_PREFIX_SD_SOCKETS) + 4UL];
        strcpy(path, PIPC_PREFIX_SD_SOCKETS);
        sprintf(&path[sizeof(PIPC_PREFIX_SD_SOCKETS) - 1UL], "%u", static_cast<uint32_t>(nodeId));
        return network::Socket::create(path, 0600U, nodeId);
    }

    /**
     * @brief Connect to a socket with the given node id.
     *
     * @param nodeId The node id of the socket.
     * @return ReturnCode kOk or error code.
     */
    ReturnCode connect(network::NodeId nodeId)
    {
        // Longest path: <PIPC_PREFIX_SD_SOCKETS> + "/" + "xyz"
        char path[sizeof(PIPC_PREFIX_SD_SOCKETS) + 4UL];
        strcpy(path, PIPC_PREFIX_SD_SOCKETS);
        sprintf(&path[sizeof(PIPC_PREFIX_SD_SOCKETS) - 1UL], "%u", static_cast<uint32_t>(nodeId));

        // The server's node id is fixed to 0.
        return network::Socket::connect(path, pimp::ConnectionMode::kStraight, 0U);
    }
};

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_SDSOCKET_HPP
