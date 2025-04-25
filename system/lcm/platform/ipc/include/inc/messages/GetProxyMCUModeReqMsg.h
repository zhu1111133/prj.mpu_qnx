#ifndef SHUTDOWN_P2_DONE_REQ_MSG_H_INCLUDED
#define SHUTDOWN_P2_DONE_REQ_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class GetProxyMCUModeReqMsg : public OutEIncMessage
{
public:
    GetProxyMCUModeReqMsg()
    : OutEIncMessage{MessageId::GET_PROXY_MCU_MODE_REQ, EMsgID::REQ_GET_PROXY_MCU_MODE,EDomain::SLAVE_MCU}
    {}
    ~GetProxyMCUModeReqMsg() noexcept = default; /*PRQA S 2135*/
    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        std::ignore = builder;
    }
};

}  // namespace inc
}  // namespace stm


#endif  // SHUTDOWN_P2_DONE_REQ_MSG_H_INCLUDED
