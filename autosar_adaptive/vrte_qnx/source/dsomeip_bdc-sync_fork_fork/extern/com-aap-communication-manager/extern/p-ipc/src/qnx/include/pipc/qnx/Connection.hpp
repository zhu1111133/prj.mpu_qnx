//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_QNX_CONNECTION_HPP
#define PIPC_QNX_CONNECTION_HPP

#include "Message.hpp"
#include "Types.hpp"

namespace pipc
{
namespace qnx
{
/** @brief Class for setting up a QNX connection. */
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is used in Client.cpp from proc_reg qnx namespace
class Connection
// clang-format on
{
public:
    /** @brief Constructor via path name. */
    Connection(const char* channelName) : nodeId_(channelName)
    {
    }

    /**
     * @brief Constructor via tuple of pid/chid.
     */
    Connection(pid_t pId, ChannelId chId) : nodeId_(nullptr), pId_(pId), chId_(chId)
    {
    }

    /** @brief Destructor */
    ~Connection();

    /** @brief Connect to the node */
    bool connect();

    /** @brief Disconnect from the node */
    void disconnect();

    /**
     * @brief Send a QNX message of type T over the connection.
     *
     * @return
     * True if the send was successful, false otherwise.
     */
    template<typename T>
    bool send(const Message<T>& msg)
    {
        return send(&msg, sizeof(Message<T>));
    }

    /**
     * @brief Send a QNX message of type T over the connection and receive a
     * reply.
     *
     * @return
     * True if the send was successful, false otherwise.
     */
    template<typename T, typename U>
    bool send(const Message<T>& msg, U& reply)
    {
        return send(&msg,
                    sizeof(Message<T>),
                    &reply,
                    sizeof(reply));
    }

private:
    /** @brief Internal send method. */
    bool send(const void* msg, size_t size, void* reply = nullptr, size_t sizeReply = 0UL);

    /** @brief Id of the node to connect to (if connecting via path). */
    const char* nodeId_;
    /** @brief pid of the node to connect to (if connecting via pid/chid tuple).
     */
    pid_t pId_{};
    /** @brief chid of the node to connect to (if connecting via pid/chid tuple).
     */
    ChannelId chId_{};
    /** @brief QNX coid required for addressing the right connection */
    int coId_{-1};
};

} // namespace qnx
} // namespace pipc

#endif // PIPC_QNX_CONNECTION_HPP
