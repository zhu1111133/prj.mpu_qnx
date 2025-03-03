#ifndef IPC_INCLUDE_INC_MESSAGES_FORWARD_FROM_MMCU_MSG_H
#define IPC_INCLUDE_INC_MESSAGES_FORWARD_FROM_MMCU_MSG_H

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class ForwardFromMMcuMsg : public InEIncMessage
{
public:
    ForwardFromMMcuMsg()
    : InEIncMessage{MessageId::FOWARD_FROM_MMCU_MSG}
    {
    }

    ~ForwardFromMMcuMsg() noexcept = default;   /*PRQA S 2135*/

    void deserialize(IFdbMsgParser &parser) override
    {
        auto& raw_parser = static_cast<CFdbRawMsgParser&>(parser);  /*PRQA S 3036,3076*/
        raw_parser.deserializer() >> _sub_id;
    }

    MessageId GetSubId() const { return static_cast<MessageId>(_sub_id); /*PRQA S 3036, 4899*/ }
private:
    uint8_t _sub_id{0xFF};
};


}  // namespace inc
}  // namespace stm

#endif  // IPC_INCLUDE_INC_MESSAGES_FORWARD_FROM_MMCU_MSG_H
