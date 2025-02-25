#ifndef SHUTDOWN_RSP_P1_MSG_H_INCLUDED
#define SHUTDOWN_RSP_P1_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class ShutdownP1RspMsg : public OutEIncMessage
{
public:
    ShutdownP1RspMsg()
    : OutEIncMessage{MessageId::SHUTDOWN_P1_RSP, EMsgID::RSP_SHUTDOWN_P1}
    {}
    ~ShutdownP1RspMsg() noexcept = default; /*PRQA S 2135*/
    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        std::ignore = builder;
    }
};

}  // namespace inc
}  // namespace stm


#endif  // PINGREPLYMSG_H_INCLUDED
