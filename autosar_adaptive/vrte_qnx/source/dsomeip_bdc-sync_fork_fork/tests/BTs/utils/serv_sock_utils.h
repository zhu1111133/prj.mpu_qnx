#ifndef SERV_SOCK_UTILS_H
#define SERV_SOCK_UTILS_H

#include <algorithm>
#include <arpa/inet.h>
#include <cerrno>
#include <chrono>
#include <cstdint>
#include <fcntl.h>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/select.h>

#include "ara/log/logger.h"
#include "ara/log/sync.h"
#include "utils/Logger.hpp"

namespace sock_utils
{
constexpr size_t MAX_MESSAGE_LENGTH{128};
constexpr std::chrono::milliseconds POLL_RATE{std::chrono::milliseconds{100}};

/**
 * @brief Socket class for radar/fusion C++ clients. It can be used for synchronization.
 *
 */
class ServSock
{
public:
    /**
     * @brief Initializes a TCP socket, with a given IPv4 address and a given PORT, initializes the communication
     * structure, and accepts incoming connections, listening on the combination of given address and port.
     *
     * @param ip The IPv4 address that's going to be used.
     * @param port The PORT that's going to be used.
     * @param poll_rate The connection timeout (by default, it is 500 milliseconds).
     */
    explicit ServSock(const char* ip,
                        uint16_t port,
                        std::chrono::milliseconds poll_rate = std::chrono::milliseconds{500}) noexcept;

    /**
     * @brief Copy constructor is deleted.
     */
    ServSock(const ServSock& other) = delete;

    /**
     * @brief Move constructor, based on the source object
     *
     * @param other The source object
     */
    ServSock(ServSock&& other) noexcept;

    /**
     * @brief Destroys the current object, but before that, actually closes the socket.
     *
     */
    virtual ~ServSock() noexcept;

    /**
     * @brief Copy assignment operator is deleted, move-only object.
     */
    ServSock& operator=(ServSock& other) = delete;

    /**
     * @brief Move assignment operator. Moves the source object into the current object.
     * @param other The source object, that is to be reset.
     * @return ServSock& The current object, updated with the values of the other object.
     */
    ServSock& operator=(ServSock&& other) noexcept;

    /**
     * @brief Sends a message to the connected peer, for which the connection was accepted
     * earlier.
     *
     * @param msg The message that is going to be sent, represented by a string.
     */
    virtual void send_message(const char* msg) const;

    /**
     * @brief Sends a message to the already connected peer. The length is customisable.
     *
     * @param msg The message we are going to send.
     * @param length The length of the msg.
     */
    virtual void send_message(const void* msg, size_t length) const;

    /**
     * @brief Sends a message to the already connected peer.
     *
     * DISCLAIMER: use this only if you know how reinterpret_cast works with the provided Type(this can be different
     * based on compiler/architecture), and if you know how the endianness of the machines are affecting the test apps.
     *
     * @param msg The message we are going to send.
     */
    template<typename T>
    void send_message(const T& msg) const
    {
        send_message(reinterpret_cast<const uint8_t*>(&msg), sizeof(msg));
    }

    /**
     * @brief Receives the message from the designated endpoint, and, if successful, it saves the message received in
     * the given parameter.
     *
     * @param msg The variable to store the message received.
     * @param length The maximum length of the message.
     */

    virtual int get_message(char* msg, size_t length = MAX_MESSAGE_LENGTH) const;

    /**
     * @deprecated
     * @brief gets a message with a given timeout
     * @param msg pointer to char where to store the message
     * @param length the length of the message
     * @param timeout time to wait in milliseconds, default is 10
     * @return size of message, -1 for timeout, -2 for invalid socket or select's rv - 2 for other errors
     */
    virtual int get_message_timeout(char* msg, size_t length = MAX_MESSAGE_LENGTH, const unsigned timeout = 10);

    /**
     * @brief Printing operator overloaded for LogStream (logger) and cliSock (control_channel). 
     * @param ostream The stream that is going to be used (instance of ara::log::LogStream class)
     * @param clisock The current object for which are printed informations about.
     * @return The stream that is used.
    */
    friend ara::log::LogStream& operator <<(ara::log::LogStream& ostream, const std::unique_ptr<ServSock>& servSock);

    /**
     * @brief Get server address.
     * 
     * @return struct sockaddr_in the address.
    */

    inline sockaddr_in get_serAddress() const noexcept 
    {
        return serAddr;
    }


    /**
     * @brief Get client address.
     * 
     * @return struct sockaddr_in the address.
    */

    inline sockaddr_in get_clientAddress() const noexcept 
    {
        return clientAddress;
    }

     /**
     * @brief Retrieves the connection status. If socket is connected to peer, returns true, otherwhise returns false.
     * @param IP IP address of peer
     * @param port PORT number of peer 
     * @return connection status: if connected to indicated peer, true, otherwhise false.
    */

    bool get_connection_status(char * IP, uint16_t port) const;


    /**
     * @brief Retrieves the buffer status (i.e. empty or containing data).
     * @return 0 if buffer is empty and a positive value containing the number of bytes present in buffer otherwise.
    */

    int8_t get_buffer_status(char * msg) const;

    /**
     * @brief Set socket in non blocking mode for reading messages.
     * @param timeout_ms timeout (in milliseconds) that is going to be set.
    */

    void set_non_blocking(const std::chrono::milliseconds& timeout_ms = POLL_RATE);


    /**
     * @brief Restore socket back to blocking mode, as it's created by default. Sets timeout to 0 for reading operations.
    */

    void set_blocking();

protected:
    /**
     * @brief The attributes of the class.
     * -- serSD: the descriptor of the master socket (corresponding to server)
     * -- cliSD: the descriptor of the slave socket (corresponding to client)
     * -- clientAddress: informations concerning corresponding connected client
     */
    int serSD, cliSD;

private:
    /**
     * @brief The attributes of the class.
     * -- poll_rate: accepting connections timeout
     * -- serAddr: contains informations regarding IPv4 address and PORT used
     */
    std::chrono::milliseconds poll_rate;
    struct sockaddr_in serAddr;
    struct sockaddr_in clientAddress;

    /**
     * @brief Get the poll rate.
     *
     * @return std::chrono::milliseconds Returns the poll rate.
     */
    std::chrono::milliseconds get_poll_rate() const noexcept;

};

} // namespace sock_utils
#endif
