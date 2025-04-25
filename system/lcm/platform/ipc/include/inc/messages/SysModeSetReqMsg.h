#ifndef SYSMODE_SYNC_REQ_MSG_H_INCLUDED
#define SYSMODE_SYNC_REQ_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"
#include "ecu_state/EcuState_Enum.hpp"

namespace stm
{
namespace ipc
{

class SysModeSetReqMsg : public OutEIncMessage
{
public:
    explicit SysModeSetReqMsg(ecu::SysModeType sys_mode)
    : OutEIncMessage{MessageId::SYSMODE_SET_REQ, EMsgID::REQ_SET_MASTER_SOC_MODE}
    , _sys_mode{sys_mode}
    {}
    ~SysModeSetReqMsg() noexcept = default;    /*PRQA S 2135*/

    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        auto& raw_builder = static_cast<CFdbRawMsgBuilder&>(builder);   /*PRQA S 3076*/
        raw_builder.serializer()
            << static_cast<uint8_t>(_sys_mode);
    }

private:
    ecu::SysModeType _sys_mode;
};

}  // namespace inc
}  // namespace stm

#endif  // PINGREPLYMSG_H_INCLUDED
