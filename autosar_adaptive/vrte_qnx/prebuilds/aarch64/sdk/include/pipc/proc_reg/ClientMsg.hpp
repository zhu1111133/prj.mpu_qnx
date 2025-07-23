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

#ifndef PIPC_PROC_REG_CLIENTMSG_HPP
#define PIPC_PROC_REG_CLIENTMSG_HPP

#include "pipc/Config.hpp"

#include <unistd.h>

namespace pipc
{
namespace proc_reg
{
struct ClientMsg
{
    /** @brief List of all possible messages a client process can send. */
    enum class Id : uint8_t
    {
        /** @brief Register request. */
        kRegisterReq = 0
    };

    /** @brief ID of the request. */
    Id id{};
    /** @brief Process Identifier String. */
    char procIdentifier[PIPC_MAX_PROCID_STRING_LENGTH]{};
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROC_REG_CLIENTMSG_HPP
