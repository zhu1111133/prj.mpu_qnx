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

#ifndef PIPC_LINUX_SOCKET_BASE_HPP
#define PIPC_LINUX_SOCKET_BASE_HPP

#include <unistd.h>

namespace pipc
{
namespace lnx
{
/**
 * @brief Base class for sockets.
 */
class SocketBase
{
public:
    /**
     * @brief Close the socket. If the socket is closed no other functionality can be used, and the object can be destroyed
     */
    void close();

    /**
     * @brief Shutdown the socket.
     */
    void shutdown();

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
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast_extended below:
        The address of '&msg' points to a memory area where the received message is to be stored.
        The reiniterpret_cast is necessary at this point because the library function 'revc' expects a generic 'void*'
        address. Internally, it is received byte by byte and written to the buffer. The reiniterpret_cast does not cause
        any side effects, it is well defined.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast_extended, "The address of '&msg' is reinterpreted as a generic address 'void*'. See rationale.", true) */
        // clang-format onG
        bool success      = recv(reinterpret_cast<void*>(&msg), sizeof(T), amountRead);
        return (success && (amountRead == sizeof(T)));
    }

protected:
    /** @brief Default constructor. */
    SocketBase() = default;

    /** @brief Copy constructor not allowed. */
    SocketBase(const SocketBase&) = delete;

    /** @brief Move constructor. */
    SocketBase(SocketBase&& other)
    {
        if (&other != this)
        {
            m_socketFd       = other.m_socketFd;
            other.m_socketFd = -1;
        }
    }

    /**
     * @brief Destroy the SocketBase object.
     */
    ~SocketBase()
    {
        close();
    }

    /** @brief Copy assignment operator not allowed. */
    SocketBase& operator=(const SocketBase&) = delete;

    /** @brief Move assignment operator. */
    SocketBase& operator=(SocketBase&& other)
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

#endif // PIPC_LINUX_SOCKET_BASE_HPP
