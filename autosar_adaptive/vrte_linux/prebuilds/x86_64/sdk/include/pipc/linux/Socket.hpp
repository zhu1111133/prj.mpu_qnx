/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LINUX_SOCKET_HPP
#define PIPC_LINUX_SOCKET_HPP

#include <unistd.h>

namespace pipc
{
namespace lnx
{
/**
 * @brief Base class for sockets.
 */
class Socket
{
public:
    /**
     * @brief Destroy the Socket object.
     */
    ~Socket()
    {
        close();
    }

    /**
     * @brief Close the socket. If the socket is closed no other functionality can be used, and the object can be destroyed
     */
    void close();

    /**
     * @brief Get the File Descriptor
     *
     * @return int Returns the underlying file descriptor.
     */
    int getFileDescriptor() const
    {
        return m_socketFd;
    }

    /**
     * @brief Method that is used to receive a UDS message. The behaviour of this function
     * is influenced by SetBlockingMode. By default this function will block. This function will not block if
     * SetBlockingMode(true, 0) is used, and it will block if SetBlockingMode(false, 0) is used.
     *
     * @param buf Buffer where the received Message will be copied
     * @param bufSize Size of the provided buffer
     * @param amountRead This parameter will be updated with the amout of bytes copied in Buffer. In case of
     * SetBlockingMode(true, 0), the value of this parameter will be set to 0 if there are no messages available
     * @return true If there is a UDS message, or there is no message and SetBlockingMode(true, 0) is used.
     * @return false In case there was an issue. Usually this means that the connection is broken and the socket can be
     * destroyed
     */
    bool recv(void* buf, const size_t bufSize, size_t& amountRead);

    /**
     * @brief Method that is used to receive a UDS message. This Method should not be called in Non-Blocking mode,
     * because there is no delimitation between timeout and actual error
     *
     * @tparam T
     * @param msg Message to be received
     * @return true If there is a UDS message
     * @return false In case there was an issue
     */
    template<typename T>
    bool recv(T& msg)
    {
        size_t amountRead = 0UL;
        bool success      = recv(reinterpret_cast<void*>(&msg), sizeof(T), amountRead);
        return (success && (amountRead == sizeof(T)));
    }

protected:
    Socket() = default;

    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;

    Socket(Socket&& other)
    {
        if (&other != this)
        {
            m_socketFd       = other.m_socketFd;
            other.m_socketFd = -1;
        }
    }

    Socket& operator=(Socket&& other)
    {
        if (&other != this)
        {
            m_socketFd       = other.m_socketFd;
            other.m_socketFd = -1;
        }
        return *this;
    }

    int m_socketFd{-1};
};

} // namespace lnx
} // namespace pipc

#endif // PIPC_LINUX_SOCKET_HPP
