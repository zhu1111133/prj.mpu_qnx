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

#ifndef PIPC_LINUX_UDSCONNECTION_HPP
#define PIPC_LINUX_UDSCONNECTION_HPP

#include "SocketBase.hpp"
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
    pid_t pid{0}; /* PID of sending process.  */
    uid_t uid{0U}; /* UID of sending process.  */
    gid_t gid{0U}; /* GID of sending process.  */
};

class UdsConnection final : public SocketBase
{
public:
    // Due to aggregate initialization changes in C++17, we cannot use = default
    // See https://stackoverflow.com/a/47656804 for more information
    UdsConnection() : SocketBase()
    {
    }

    UdsConnection(const UdsConnection&) = delete;
    UdsConnection& operator=(const UdsConnection&) = delete;

    UdsConnection(UdsConnection&&) = default;
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    // clang-format on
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
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    template<typename T>
    ReturnCode send(const T& msg)
    {
        // Here, the reinterpret_cast was replaced, as it is not necessary to use it here. Which can always be cast on a
        // void* by a static_cast.
        return send(static_cast<const void*>(&msg), sizeof(T));
    }

    /**
     * @brief Method used to get the peer credentials
     *
     * @param udsCredentials Structure of type UdsPeerCredentials
     * @return true If the peer credentials could be obtained
     * @return false If the peer credentials could not be obtained.
     */
    ReturnCode getPeerCredentials(UdsPeerCredentials& udsCredentials);

    /**
     * @brief Get the Connection pid.
     *
     * @return pid_t.
     */
    pid_t getPid() const;

private:
    /**
     * @brief Translate a connection-related posix errno to a PIPC return code.
     *
     * @param error The posix errno.
     * @return ReturnCode The PIPC return code.
     */
    static ReturnCode ErrnoToReturnCode(int error);

    /** @brief Connection pid. */
    pid_t pid_{0};
};

} // namespace lnx
} // namespace pipc

#endif // PIPC_LINUX_UDSCONNECTION_HPP
