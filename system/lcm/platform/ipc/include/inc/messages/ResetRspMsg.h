#ifndef RESET_RSP_MSG_H_INCLUDED
#define RESET_RSP_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class ResetRspMsg : public InEIncMessage
{
public:
    ResetRspMsg()
    : InEIncMessage{MessageId::RESET_RSP}
    {}
    ~ResetRspMsg() noexcept = default;  /*PRQA S 2135*/

    void deserialize(IFdbMsgParser &parser) override
    {
        std::ignore = parser;
    }
// EMsgID::RSP_RESET
};

}  // namespace ipc
}  // namespace stm

#endif  // PINGREPLYMSG_H_INCLUDED
