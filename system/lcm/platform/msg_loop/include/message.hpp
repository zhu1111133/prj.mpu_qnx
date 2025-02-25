#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include "messageid.hpp"

namespace stm
{
namespace msg_loop
{

using SeqId = std::uint16_t;

class Message
{
public:
    explicit Message(const MsgId msg_id)
    : _seq_id{65535U}
    , _src_id{EventId::EventAnonymous}
    , _msg_id{msg_id}
    {}

    Message(const Message& that) = delete;
    Message(Message&& that) noexcept = delete;
    Message& operator=(const Message& that) = delete;
    Message& operator=(Message&&) = delete;

    virtual ~Message() noexcept = default;

    virtual SeqId getSeqId() const
    {
        return _seq_id;
    }

    void setSeqId(const SeqId _seqId)
    {
        _seq_id = _seqId;
    }

    virtual MsgId getMsgId() const
    {
        return _msg_id;
    }

    void setSrcId(const SrcEventId src_id)
    {
        _src_id = src_id;
    }

    friend std::ostringstream& operator<<(std::ostringstream& out, const Message& msg)  /*PRQA S 2513, 2107*/
    {
        out << " (src:";
        out << msg._src_id << " ";
        out << " msgid:";
        out << msg.getMsgId() << " ";
        out << "Seq:[" << msg._seq_id << "])";
        return out;
    }

private:
    SeqId _seq_id;                   /// sequence ID of the message
    SrcEventId _src_id;
    MsgId _msg_id;
};

class MessageSyncRequestBase : public Message
{
public:    
    explicit MessageSyncRequestBase(const MsgId msg_id)
    : Message{msg_id}
    {
    }
    virtual ~MessageSyncRequestBase() noexcept = default;   /*PRQA S 2135*/

};

class MessageAsyncRequestBase : public Message
{
public:
    explicit MessageAsyncRequestBase(const MsgId msg_id)
    : Message{msg_id}
    {
    }
    virtual ~MessageAsyncRequestBase() noexcept = default;  /*PRQA S 2135*/

};

class MessageOneWayBase : public Message
{
public:
    explicit MessageOneWayBase(const MsgId msg_id)
    : Message{msg_id}
    {
    }
    virtual ~MessageOneWayBase() noexcept = default;    /*PRQA S 2135*/
};

}  // namespace msg_loop
}  // namespace stm

using stm::msg_loop::Message;   /*PRQA S 2523*/
using stm::msg_loop::MsgId; /*PRQA S 2523*/

#endif  //MESSAGE_HPP
