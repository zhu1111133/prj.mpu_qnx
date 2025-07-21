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
