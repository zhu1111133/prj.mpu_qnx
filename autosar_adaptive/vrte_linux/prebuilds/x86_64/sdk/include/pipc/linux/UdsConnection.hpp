/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LINUX_UDSCONNECTION_HPP
#define PIPC_LINUX_UDSCONNECTION_HPP

#include "Socket.hpp"
#include "pipc/ReturnCode.hpp"

#include <cstddef>
#include <cstdint>

namespace pipc
{
namespace lnx
{
/**
 * @brief Uds Peer Credentials structure
 */
struct UdsPeerCredentials
{
    pid_t pid; /* PID of sending process.  */
    uid_t uid; /* UID of sending process.  */
    gid_t gid; /* GID of sending process.  */
};

class UdsConnection : public Socket
{
public:
    UdsConnection() = default;

    UdsConnection(const UdsConnection&) = delete;
    UdsConnection& operator=(const UdsConnection&) = delete;

    UdsConnection(UdsConnection&&) = default;
    UdsConnection& operator=(UdsConnection&&) = default;

    ~UdsConnection() = default;

    /**
     * @brief Method used to connect to a socket by using a socketPath. This method should be used on the client side
     *
     * @param socketPath Absolute path of the socket
     * @return true Connected to socket
     * @return false Not connected to socket
     */
    ReturnCode connect(const char* socketPath);

    /**
     * @brief Method used to connect to a socket by using a file descriptor. This method should be used on the server side
     *
     * @param fileDescriptor File descriptor of the accepted client
     * @return true Connected to socket
     * @return false Not connected to socket
     */
    ReturnCode connect(int fileDescriptor);

    /**
     * @brief Method that is used to send a UDS message
     *
     * @param buf Message to be send
     * @param bufSize Size of the message in bytes
     * @return true If the message was send successfully
     * @return false In case there was an issue and the message was not send
     */
    ReturnCode send(const void* buf, const size_t bufSize);

    /**
     * @brief Method that is used to send a UDS message
     *
     * @tparam T
     * @param msg Message to be send
     * @return true If the message was send successfully
     * @return false In case there was an issue and the message was not send
     */
    template<typename T>
    ReturnCode send(const T& msg)
    {
        return send(reinterpret_cast<const void*>(&msg), sizeof(T));
    }

    /**
     * @brief Method used to get the peer credentials
     *
     * @param udsCredentials Structure of type UdsPeerCredentials
     * @return true If the peer credentials could be obtained
     * @return false If the peer credentials could not be obtained.
     */
    ReturnCode getPeerCredentials(UdsPeerCredentials& udsCredentials);

private:
    /**
     * @brief Translate a connection-related posix errno to a PIPC return code.
     *
     * @param error The posix errno.
     * @return ReturnCode The PIPC return code.
     */
    static ReturnCode ErrnoToReturnCode(int error);
};

} // namespace lnx
} // namespace pipc

#endif // PIPC_LINUX_UDSCONNECTION_HPP
