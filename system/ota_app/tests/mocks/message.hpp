#pragma once
#include "mock_core_base.hpp"

namespace bosch { namespace bsw { namespace swupdate { namespace com {

using SeqId = UInt32;

class Message {
public:
    using Result = ErrorCode;
    explicit Message(const MessageInfo& info) : m_seqId(0), m_info(info) {}
    Message(const MessageInfo& info, SeqId seq) : m_seqId(seq), m_info(info) {}
    virtual ~Message() = default;
    SeqId   getSeqId() const { return m_seqId; }
    MsgType getMsgType() const { return m_info.getMsgType(); }
    MsgId   getMsgId()   const { return m_info.getMsgId(); }
protected:
    SeqId       m_seqId;
    MessageInfo m_info;
};

}}}} // namespaces