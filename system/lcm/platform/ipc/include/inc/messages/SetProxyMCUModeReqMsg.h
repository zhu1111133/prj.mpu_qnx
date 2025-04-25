#ifndef SHUTDOWN_P2_REQ_MSG_H_INCLUDED
#define SHUTDOWN_P2_REQ_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{
class SetProxyMCUModeReqMsg : public OutEIncMessage
{
public:
    explicit SetProxyMCUModeReqMsg(uint8_t f_set_mode)
    : OutEIncMessage{MessageId::SET_PROXY_MCU_MODE_REQ, EMsgID::REQ_SET_PROXY_MCU_MODE,EDomain::SLAVE_MCU}
    , _set_mode{f_set_mode}
    {

    }
    ~SetProxyMCUModeReqMsg() noexcept = default;  /*PRQA S 2135*/

    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        auto& raw_builder = static_cast<CFdbRawMsgBuilder&>(builder);   /*PRQA S 3076*/
        raw_builder.serializer() << _set_mode;
    }

private:
    uint8_t _set_mode{0xFF};
};

}  // namespace inc
}  // namespace stm


#endif  // PINGREPLYMSG_H_INCLUDED
