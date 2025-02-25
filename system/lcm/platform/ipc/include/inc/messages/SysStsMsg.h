#ifndef SYS_STS_MSG_H_INCLUDED
#define SYS_STS_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class SysStsMsg : public OutEIncMessage
{
public:
    SysStsMsg(uint8_t sys_sts)  /*PRQA S 2180*/
    : OutEIncMessage{MessageId::SYS_STS, EMsgID::SYS_STS_MSG}
    , _sys_sts{sys_sts}
    {}
    ~SysStsMsg() noexcept = default;    /*PRQA S 2135*/

    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        auto& raw_builder = static_cast<CFdbRawMsgBuilder&>(builder);   /*PRQA S 3076*/
        raw_builder.serializer() << _sys_sts;
    }

private:
    uint8_t _sys_sts;
};

}  // namespace inc
}  // namespace stm


#endif  // PINGREPLYMSG_H_INCLUDED
