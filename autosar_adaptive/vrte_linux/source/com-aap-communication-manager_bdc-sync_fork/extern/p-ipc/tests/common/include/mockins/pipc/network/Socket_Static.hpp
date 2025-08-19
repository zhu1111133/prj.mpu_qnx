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
