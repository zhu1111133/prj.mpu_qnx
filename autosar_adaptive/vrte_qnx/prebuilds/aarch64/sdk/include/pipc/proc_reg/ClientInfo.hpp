//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PROC_REG_CLIENTINFO_HPP
#define PIPC_PROC_REG_CLIENTINFO_HPP

#include "pipc/Config.hpp"

#include <unistd.h>

namespace pipc
{
namespace proc_reg
{
/** @brief All information related to a client. */
struct ClientInfo
{
    /** @brief Process Identifier String. */
    char const (&procIdentifier)[PIPC_MAX_PROCID_STRING_LENGTH];
    /** @brief The process' uid. */
    uid_t uid{};
    /** @brief The process' pid. */
    pid_t pid{};
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROC_REG_CLIENTINFO_HPP
