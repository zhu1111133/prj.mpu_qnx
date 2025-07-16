/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
    char (&procIdentifier)[PIPC_MAX_PROCID_STRING_LENGTH];
    /** @brief The process' uid. */
    uid_t uid;
    /** @brief The process' pid. */
    pid_t pid;
};

} // namespace proc_reg
} // namespace pipc

#endif // PIPC_PROC_REG_CLIENTINFO_HPP
