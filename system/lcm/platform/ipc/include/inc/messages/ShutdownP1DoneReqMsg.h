#ifndef SHUTDOWN_P1_DONE_REQ_MSG_H_INCLUDED
#define SHUTDOWN_P1_DONE_REQ_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class ShutdownP1DoneReqMsg : public OutEIncMessage
{
public:
    ShutdownP1DoneReqMsg()
    : OutEIncMessage{MessageId::SHUTDOWN_P1_DONE_REQ, EMsgID::REQ_SHUTDOWN_P1_DONE}
    {
    }
    ~ShutdownP1DoneReqMsg() noexcept = default; /*PRQA S 2135*/

    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        std::ignore = builder;
    }
};

}  // namespace inc
}  // namespace stm


#endif  // SHUTDOWN_P1_DONE_REQ_MSG_H_INCLUDED
