#ifndef MCU_MODE_REQ_MSG_H_INCLUDED
#define MCU_MODE_REQ_MSG_H_INCLUDED

#include "inc/EincMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class SysModeReqMsg : public OutEIncMessage
{
public:
    SysModeReqMsg()
    : OutEIncMessage{MessageId::SYSMODE_GET_REQ, EMsgID::REQ_GET_MASTER_SOC_MODE}
    {
    }
    ~SysModeReqMsg() noexcept override = default;

    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        std::ignore = builder;
    }
};

}  // namespace inc
}  // namespace stm

#endif  // PINGREPLYMSG_H_INCLUDED
