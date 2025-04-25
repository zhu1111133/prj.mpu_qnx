#ifndef PLATFORM_START_SYNC_REQ_MSG_H_INCLUDED
#define PLATFORM_START_SYNC_REQ_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class PlatformStartSyncMsg : public OutEIncMessage
{
public:
    explicit PlatformStartSyncMsg(uint8_t f_start_sts)
    : OutEIncMessage{MessageId::PLATFORM_START_SYNC, EMsgID::REQ_PLATFORM_START_SYNC}
    , _start_Sts{f_start_sts}
    {

    }
    ~PlatformStartSyncMsg() noexcept = default;  /*PRQA S 2135*/

    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        auto& raw_builder = static_cast<CFdbRawMsgBuilder&>(builder);   /*PRQA S 3076*/
        raw_builder.serializer() << _start_Sts;
    }

private:
    uint8_t _start_Sts{0x00};
};

}  // namespace ipc
}  // namespace stm

#endif  // PLATFORM_START_SYNC_REQ_MSG_H_INCLUDED
