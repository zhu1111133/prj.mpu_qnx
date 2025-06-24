//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PROC_REG_SERVERMSG_HPP
#define PIPC_PROC_REG_SERVERMSG_HPP

#include "pipc/Config.hpp"

#include <unistd.h>

namespace pipc
{
namespace proc_reg
{
// TODO: Rename NodeId to something generic like token
using NodeId = uint8_t;

struct ServerMsg
{
    /** @brief List of all possible messages a server process can send. */
    enum class Id : uint8_t
    {
        /** @brief Registration acknowledged. */
        kRegisterAck = 0,
        /** @brief Registration denied. */
        kRegisterDeny
    };

    /** @brief ID of the server msg. */
    Id id{};
    /** @brief The Node Id, which the daemon has mapped for the proc. */
    NodeId nodeId{};
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROC_REG_SERVERMSG_HPP
