#ifndef SYSMODE_SYNC_RSP_MSG_H_INCLUDED
#define SYSMODE_SYNC_RSP_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class SysModeSetRspMsg : public InEIncMessage
{
public:
    SysModeSetRspMsg()
    : InEIncMessage{MessageId::SYSMODE_SET_RSP}
    {}
    ~SysModeSetRspMsg() noexcept = default;    /*PRQA S 2135*/

    void deserialize(IFdbMsgParser &parser) override
    {
        std::ignore = parser;
    }
// EMsgID::RSP_MODE_SET
};

}  // namespace inc
}  // namespace stm

#endif  // PINGREPLYMSG_H_INCLUDED
