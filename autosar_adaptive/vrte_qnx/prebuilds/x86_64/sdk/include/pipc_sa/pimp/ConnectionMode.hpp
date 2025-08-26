//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_PIMP_CONNECTIONMODE_HPP
#define PIPC_SA_PIMP_CONNECTIONMODE_HPP

#include <cstdint>

namespace pipc_sa
{
namespace pimp
{
/**
 * @brief List of possible socket connection modes.
 *
 * There are 3 different modes to connect to a socket:
 *
 * kStraight (default):
 * Connect to a socket, which was initialized via create in the other process using it.
 *
 * kCrossover:
 * Connect to a socket, which was initialized by another process.
 * In this case one process has to connect to the socket with kStraight and the other one
 * with kCrossover.
 *
 * kLoopBack:
 * Connect to the socket in loop-back mode. Messages sent to this socket are received
 * by the same process.
 */
enum class ConnectionMode : uint8_t
{
    kStraight = 0,
    kCrossover,
    kLoopBack
};

} // namespace pimp
} // namespace pipc_sa

#endif // PIPC_SA_PIMP_CONNECTIONMODE_HPP
