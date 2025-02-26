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

#ifndef PIPC_LINUX_UDSLISTENER_HPP
#define PIPC_LINUX_UDSLISTENER_HPP

#include "SocketBase.hpp"

#include <sys/types.h>

namespace pipc
{
namespace lnx
{
/**
 * @brief Class used on the Uds server side to be able to listen to clients connections
 *
 */
class UdsListener final : public SocketBase
{
public:
    // Due to aggregate initialization changes in C++17, we cannot use = default
    // See https://stackoverflow.com/a/47656804 for more information
    UdsListener() : SocketBase()
    {
    }

    /** @brief Copy constructor not allowed. */
    UdsListener(const UdsListener&) = delete;

    /** @brief Move constructor not allowed. */
    UdsListener(UdsListener&&) = delete;

    /** @brief Explicit destructor to comply to rule of five. */
    ~UdsListener() = default;

    /** @brief Copy assignment operator not allowed. */
    UdsListener& operator=(const UdsListener&) = delete;

    /** @brief Move assignment operator not allowed. */
    UdsListener& operator=(UdsListener&&) = delete;

    /**
     * @brief Creates the listening socket
     *
     * @param socketPath String representing the path of the uds server.
     * @return true If the socket was created successfully
     * @return false If there was an error and the socket was not created
     */
    bool createSocket(const char* socketPath, mode_t mode = 0600U);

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
