/// @copyright : 2022 Robert Bosch GmbH. All rights reserved

#ifndef PIPC_SD_PROCSOCKETID_HPP
#define PIPC_SD_PROCSOCKETID_HPP

#include <cstdint>

namespace pipc
{
/**
 * @brief Definition of an Id for a Socket.
 *
 * The socket Id represents one pimp socket in PIPC, its Id being a UUID to identify its path in shmem.
 */
using ProcSocketId = uint16_t;

} // namespace pipc

#endif // PIPC_SD_PROCSOCKETID_HPP
