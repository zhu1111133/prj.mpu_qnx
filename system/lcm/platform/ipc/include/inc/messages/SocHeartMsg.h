#ifndef SOC_HEART_MSG_H_INCLUDED
#define SOC_HEART_MSG_H_INCLUDED

#include "inc/EincMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class SocHeartMsg : public OutEIncMessage
{
public:
    SocHeartMsg()
    : OutEIncMessage{MessageId::SOC_HEART_BEAT, EMsgID::GEL_SOC_HEART_BEAT}
    {}
    ~SocHeartMsg() noexcept override = default;

    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        std::ignore = builder;
    }
};

}  // namespace inc
}  // namespace stm

#endif  // PINGREPLYMSG_H_INCLUDED
