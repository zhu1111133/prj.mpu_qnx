#ifndef SHUTDOWN_P1_DONE_RSP_MSG_H_INCLUDED
#define SHUTDOWN_P1_DONE_RSP_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class ShutdownP1DoneRspMsg : public InEIncMessage
{
public:
    ShutdownP1DoneRspMsg()
    : InEIncMessage{MessageId::SHUTDOWN_P1_DONE_RSP}
    {}
    ~ShutdownP1DoneRspMsg() noexcept = default; /*PRQA S 2135*/

    void deserialize(IFdbMsgParser &parser) override
    {
        std::ignore = parser;
    }
// EMsgID::RSP_SHUTDOWN_P1_DONE
};

}  // namespace inc
}  // namespace stm


#endif  // SHUTDOWN_P1_DONE_RSP_MSG_H_INCLUDED
