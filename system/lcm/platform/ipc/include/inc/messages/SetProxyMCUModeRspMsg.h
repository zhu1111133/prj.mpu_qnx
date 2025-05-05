#ifndef SHUTDOWN_RSP_P2_MSG_H_INCLUDED
#define SHUTDOWN_RSP_P2_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class SetProxyMCUModeRspMsg : public InEIncMessage
{
public:
    SetProxyMCUModeRspMsg()
    : InEIncMessage{MessageId::SET_PROXY_MCU_MODE_RSP}
    {}
    ~SetProxyMCUModeRspMsg() noexcept = default;    /*PRQA S 2135*/

    void deserialize(IFdbMsgParser &parser) override
    {
        std::ignore = parser;
    }
// EMsgID::RSP_MODE_SET
};


}  // namespace inc
}  // namespace stm


#endif  // PINGREPLYMSG_H_INCLUDED
