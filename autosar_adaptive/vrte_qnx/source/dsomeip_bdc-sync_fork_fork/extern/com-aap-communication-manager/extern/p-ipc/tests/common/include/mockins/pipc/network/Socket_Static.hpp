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

#ifndef PIPC_NETWORK_SOCKET_HPP
#define PIPC_NETWORK_SOCKET_HPP

#include "mocks/pipc/network/Mock_TISocket.hpp"

namespace pipc
{
namespace network
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
static Mock_TISocket* MockSocket;

} // namespace mock

inline namespace mockin
{
/**
 * @brief Stubbed Socket class with a redirection to a static mock object.
 *
 * @remark
 * This is a PoC to check how we can mock objects, which are created
 * internally in other objects we want to test.
 */
class Socket
{
public:
    /** @brief Method redirection. */
    ReturnCode connect(const char* name, ConnectionMode connectionMode = ConnectionMode::kStraight) noexcept
    {
        return mock::MockSocket->connect(name, connectionMode);
    }
};

} // namespace mockin
} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_SOCKET_HPP
