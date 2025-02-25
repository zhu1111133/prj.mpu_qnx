#ifndef SHUTDOWN_RSP_P2_MSG_H_INCLUDED
#define SHUTDOWN_RSP_P2_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class ShutdownP2RspMsg : public OutEIncMessage
{
public:
    ShutdownP2RspMsg()
    : OutEIncMessage{MessageId::SHUTDOWN_P2_RSP, EMsgID::RSP_SHUTDOWN_P2}
    {}
    ~ShutdownP2RspMsg() noexcept = default; /*PRQA S 2135*/
    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        std::ignore = builder;
    }
};


}  // namespace inc
}  // namespace stm


#endif  // PINGREPLYMSG_H_INCLUDED
