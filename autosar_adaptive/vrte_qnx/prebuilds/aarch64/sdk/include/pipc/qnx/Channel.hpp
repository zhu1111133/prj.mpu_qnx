//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_QNX_CHANNEL_HPP
#define PIPC_QNX_CHANNEL_HPP

#include "Message.hpp"
#include "Types.hpp"

#include <iostream>
#include <sys/dispatch.h>

namespace pipc
{
namespace qnx
{
/**
 * @brief QNX-specific ReplyToken.
 *
 * Required to send a response to an incoming message, the
 * reply token shall have every information for that.
 */
#if defined(__QNX__) && __QNX__ >= 800
using ReplyToken = rcvid_t;
#else
using ReplyToken = int;
#endif

/** @brief Class for setting up a QNX channel. */
class Channel
{
public:
    /** @brief Constructor via path name. */
    Channel(const char* name) : name_(name), isOpen_(false)
    {
    }

    /** @brief Destructor for closing the channel. */
    ~Channel();

    /** @brief Create the node. */
    void create();

    /** @brief Close the node. */
    void close();

    /**
     * @brief Receive a message and get a reply token.
     *
     * This version returns the message's recvid as replyToken, so the
     * receiver can choose an appropriate reply for the sender.
     * Note that the sender stays blocked until a reply has been sent.
     *
     * @return
     * True if a message has been received, false if the channel is closed.
     *
     * @todo
     * We can make this safer: replyToken can be an object, which checks
     * whether a reply has been sent upon destruction. If no reply has been
     * sent by the user, an empty reply can be sent automatically.
     */
    template<typename T>
    bool receive(Message<T>& msg, MsgInfo& info, ReplyToken& replyToken)
    {
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "No illegal casts occur", true)
        return receive(*reinterpret_cast<Message<void>*>(&msg), sizeof(Message<T>), info, replyToken);
    }

    /**
     * @brief Receive a message without the possiblity to reply.
     *
     * This version for receiving can be used, if the caller does not
     * need to send a reply message.
     *
     * @return
     * True if a message has been received, false if the channel is closed.
     */
    template<typename T>
    bool receive(Message<T>& msg, MsgInfo& info)
    {
        ReplyToken replyToken;
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "No illegal casts occur", true)
        bool running = receive(*reinterpret_cast<Message<void>*>(&msg), sizeof(Message<T>), info, replyToken);
        if (running && replyToken > 0)
        {
            ::MsgReply(replyToken, EOK, NULL, 0UL);
        }
        return running;
    }

    /**
     * @brief Reply to a message.
     *
     * Send a reply to the message identified by the replyToken.
     *
     * @return
     * True if a message has been received, false if the channel is closed.
     */
    template<typename T>
    void reply(const T& msg, ReplyToken replyToken)
    {
        ::MsgReply(replyToken, EOK, &msg, sizeof(T));
    }

private:
    /**
     * @brief Receive a message.
     *
     * Blocks on the channel until a new message is received.
     * The caller gets the recvid of the message as replyToken,
     * so a reply can be sent if required.
     *
     * @return
     * True if a message has been received, false if the channel is closed.
     */
    bool receive(Message<void>& msg, size_t size, MsgInfo& info, ReplyToken& replyToken);

    /** @brief The name of the node (for internal reference). */
    const char* name_;
    /** @brief name_attach_t structure from QNX's name_attach call. */
    name_attach_t* attach_{};
    /** @brief Info whether the node is currently open or not. */
    bool isOpen_;
};

} // namespace qnx
} // namespace pipc

#endif // PIPC_QNX_CHANNEL_HPP
