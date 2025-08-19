#ifndef SOMEIP_MOCK_DEFINES_HPP
#define SOMEIP_MOCK_DEFINES_HPP

#include "ClientMsgs.hpp"
#include "ServerMsgs.hpp"

/** @brief Maximum number of messages that the socket can held. */
const size_t MAX_SOCKET_MESSAGES = 256;
/** @brief Size of ServerMsg. */
const size_t SIZE_OF_SERVER_MSG = sizeof(someip_mock::ServerMsg);
/** @brief Size of ClientMsg. */
const size_t SIZE_OF_CLIENT_MSG = sizeof(someip_mock::ClientMsg);
/** @brief Maximum sample size of the socket. */
constexpr size_t MAX_SAMPLE_SIZE = SIZE_OF_SERVER_MSG > SIZE_OF_CLIENT_MSG ? SIZE_OF_SERVER_MSG : SIZE_OF_CLIENT_MSG;
/** @brief Name used to create the socket. */
const char* SOCKET_NAME = "socket_someip_mock";

#endif
