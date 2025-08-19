/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PIMP_CONNECTIONMODE_HPP
#define PIPC_PIMP_CONNECTIONMODE_HPP

#include <cstdint>

namespace pipc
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
} // namespace pipc

#endif // PIPC_PIMP_CONNECTIONMODE_HPP
