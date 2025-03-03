/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PROC_REG_CLIENTMSG_HPP
#define PIPC_PROC_REG_CLIENTMSG_HPP

#include "pipc/Config.hpp"
#include "pipc/utils/FixedString.hpp"

#include <stdint.h>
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
    Id id;
    /** @brief Process Identifier String. */
    char procIdentifier[PIPC_MAX_PROCID_STRING_LENGTH];
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROC_REG_CLIENTMSG_HPP
