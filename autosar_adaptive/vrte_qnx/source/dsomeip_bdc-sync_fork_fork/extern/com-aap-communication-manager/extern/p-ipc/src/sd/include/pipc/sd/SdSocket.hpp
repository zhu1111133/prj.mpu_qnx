//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
    using BaseClass = network::Socket;

    // Required to represent the node id number in the socket path.
    static_assert(PIPC_MAX_DAEMON_NODES <= 255U, "Max no. of nodes must fit within a uint8.");

public:
    SdSocket() : BaseClass()
    {
    }

    /** @brief We adhere to the TISocket interface. */
    explicit operator network::TISocket<SdSocket> &()
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The current SdSocket object is reinterpreted as a generic template interface socket object. This works because
        the standard SdSocket type is set as template parameter for the generic template interface socket type. Each
        method of the generic type called up is used internally for the method of the original SdSocket object.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The current SdSocket object is represented by a generic template interface socket object. See rationale.", true) */
        // clang-format on
        return *reinterpret_cast<network::TISocket<SdSocket>*>(this);
    }

    /**
     * @brief Create a socket with the given node id.
     *
     * @param nodeId The node id of the socket.
     * @return ReturnCode kOk or error code.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    ReturnCode create(network::NodeId nodeId)
    {
        // Longest path: <PIPC_PREFIX_SD_SOCKETS> + "/" + "xyz"
        char path[sizeof(PIPC_PREFIX_SD_SOCKETS) + 4UL];
        static_cast<void>(strcpy(path, PIPC_PREFIX_SD_SOCKETS));
        static_cast<void>(sprintf(&path[sizeof(PIPC_PREFIX_SD_SOCKETS) - 1UL], "%u", static_cast<uint32_t>(nodeId)));
        return network::Socket::create(path, 0600U, nodeId);
    }

    /**
     * @brief Connect to a socket with the given node id.
     *
     * @param nodeId The node id of the socket.
     * @return ReturnCode kOk or error code.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
    ReturnCode connect(network::NodeId nodeId)
    {
        // Longest path: <PIPC_PREFIX_SD_SOCKETS> + "/" + "xyz"
        char path[sizeof(PIPC_PREFIX_SD_SOCKETS) + 4UL];
        static_cast<void>(strcpy(path, PIPC_PREFIX_SD_SOCKETS));
        static_cast<void>(sprintf(&path[sizeof(PIPC_PREFIX_SD_SOCKETS) - 1UL], "%u", static_cast<uint32_t>(nodeId)));

        // The server's node id is fixed to 0.
        return network::Socket::connect(path, pimp::ConnectionMode::kStraight, 0U);
    }
};

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_SDSOCKET_HPP
