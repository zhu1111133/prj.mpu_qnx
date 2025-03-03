/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LINUX_UDSLISTENER_HPP
#define PIPC_LINUX_UDSLISTENER_HPP

#include "Socket.hpp"

#include <sys/types.h>

namespace pipc
{
namespace lnx
{
/**
 * @brief Class used on the Uds server side to be able to listen to clients connections
 *
 */
class UdsListener : public Socket
{
public:
    UdsListener() = default;

    UdsListener(const UdsListener&) = delete;
    UdsListener& operator=(const UdsListener&) = delete;

    UdsListener(UdsListener&&) = delete;
    UdsListener& operator=(UdsListener&&) = delete;

    /**
     * @brief Creates the listening socket
     *
     * @param socketPath String representing the path of the uds server.
     * @return true If the socket was created successfully
     * @return false If there was an error and the socket was not created
     */
    bool createSocket(const char* socketPath, mode_t mode = 0600);

    /**
     * @brief Blocks until a client connection is accepted. The block can be exited by closing the listener socket.
     *
     * @return int -1 in case of error or positive integer representing the file descriptor of the accepted client
     */
    int acceptClient();
};

} // namespace lnx
} // namespace pipc

#endif // PIPC_LINUX_UDSLISTENER_HPP
