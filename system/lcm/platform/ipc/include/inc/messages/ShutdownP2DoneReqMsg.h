#ifndef SHUTDOWN_P2_DONE_REQ_MSG_H_INCLUDED
#define SHUTDOWN_P2_DONE_REQ_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class ShutdownP2DoneReqMsg : public OutEIncMessage
{
public:
    ShutdownP2DoneReqMsg()
    : OutEIncMessage{MessageId::SHUTDOWN_P2_DONE_REQ, EMsgID::REQ_SHUTDOWN_P2_DONE}
    {}
    ~ShutdownP2DoneReqMsg() noexcept = default; /*PRQA S 2135*/
    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        std::ignore = builder;
    }
};

}  // namespace inc
}  // namespace stm


#endif  // SHUTDOWN_P2_DONE_REQ_MSG_H_INCLUDED
