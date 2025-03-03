#ifndef RESET_REQ_MSG_H_INCLUDED
#define RESET_REQ_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class ResetReqMsg : public OutEIncMessage
{
public:
    explicit ResetReqMsg(uint8_t reset_type)
    : OutEIncMessage{MessageId::RESET_REQ, EMsgID::REQ_RESET}
    , _reset_type{reset_type}
    {

    }
    ~ResetReqMsg() noexcept = default;  /*PRQA S 2135*/

    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        auto& raw_builder = static_cast<CFdbRawMsgBuilder&>(builder);   /*PRQA S 3076*/
        raw_builder.serializer() << _reset_type;
    }

private:
    uint8_t _reset_type{0xFF};
};

}  // namespace ipc
}  // namespace stm

#endif  // PINGREPLYMSG_H_INCLUDED
