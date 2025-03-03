#ifndef SHUTDOWN_RSP_P2_DONE_MSG_H_INCLUDED
#define SHUTDOWN_RSP_P2_DONE_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class ShutdownP2DoneRspMsg : public InEIncMessage
{
public:
    ShutdownP2DoneRspMsg()
    : InEIncMessage{MessageId::SHUTDOWN_P2_DONE_RSP}
    {}
    ~ShutdownP2DoneRspMsg() noexcept = default; /*PRQA S 2135*/

    void deserialize(IFdbMsgParser &parser) override
    {
        std::ignore = parser;
    }

// EMsgID::RSP_SHUTDOWN_P2_DONE
};

}  // namespace inc
}  // namespace stm

#endif  // SHUTDOWN_RSP_P2_DONE_MSG_H_INCLUDED
