#ifndef CLIENT_SOCK_UTILS_H
#define CLIENT_SOCK_UTILS_H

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
constexpr std::chrono::milliseconds POLL_RATE{500};

/**
 * @brief Socket class for radar/fusion C++ clients. It can be used for synchronization.
 *
 */
class ClientSock
{
public:
    /**
     * @brief Initializes a TCP socket, with a given IPv4 address and a given PORT, initializes the communication
     * structure, and tries to establish a connection to the given endpoint.
     *
     * @param ip The IPv4 address that's going to be used.
     * @param port The PORT that's going to be used.
     * @param poll_rate The connection timeout (by default, it is 500 milliseconds).
     */
    explicit ClientSock(const char* ip,
                        uint16_t port,
                        std::chrono::milliseconds poll_rate = POLL_RATE) noexcept;

    /**
     * @brief Copy constructor is deleted.
     */
    ClientSock(const ClientSock& other) = delete;

    /**
     * @brief Move constructor, based on the source object
     *
     * @param other The source object
     */
    ClientSock(ClientSock&& other) noexcept;

    /**
     * @brief Destroys the current object, but before that, actually closes the socket.
     *
     */
    virtual ~ClientSock() noexcept;

    /**
     * @brief Copy assignment operator is deleted, move-only object.
     */
    ClientSock& operator=(ClientSock& other) = delete;

    /**
     * @brief Move assignment operator. Moves the source object into the current object.
     * @param other The source object, that is to be reset.
     * @return ClientSock& The current object, updated with the values of the other object.
     */
    ClientSock& operator=(ClientSock&& other) noexcept;

    /**
     * @brief Sends a message to the designated destination, represented by the IPv4 address and PORT, give in the
     * constructor.
     *
     * @param msg The message we are going to send, represented by a string.
     */
    virtual void send_message(const char* msg) const;

    /**
     * @brief Sends a message to the designated destination, represented by the IPv4 address and PORT, give in the
     * constructor.
     *
     * @param msg The message we are going to send.
     * @param length The length of the msg.
     */
    virtual void send_message(const void* msg, size_t length) const;

    /**
     * @brief Sends a message to the designated destination, represented by the IPv4 address and PORT, give in the
     * constructor.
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
    friend ara::log::LogStream& operator <<(ara::log::LogStream& ostream, const std::unique_ptr<ClientSock>& clisock);

protected:
    /**
     * @brief The attributes of the class.
     * -- cliSockDes: the descriptor socket
     */
    int cliSockDes;

private:
    /**
     * @brief The attributes of the class.
     * -- poll_rate: the connection timeout
     * -- serAddr: contains informations regarding IPv4 address and PORT used
     */
    std::chrono::milliseconds poll_rate;
    struct sockaddr_in serAddr;

    /**
     * @brief Get the poll rate.
     *
     * @return std::chrono::milliseconds Returns the poll rate.
     */
    std::chrono::milliseconds get_poll_rate() const noexcept;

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
};

} // namespace sock_utils
#endif
