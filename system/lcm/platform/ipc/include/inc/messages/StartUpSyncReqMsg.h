#ifndef START_UP_SYNC_MSG_H_INCLUDED
#define START_UP_SYNC_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"
#include "inc/EincMessage.hpp"

namespace stm
{
namespace ipc
{

class StartUpSyncReqMsg : public OutEIncMessage
{
public:
    StartUpSyncReqMsg()
    : OutEIncMessage{MessageId::START_UP_SYNC_MSG, EMsgID::REQ_START_SYNC}
    {

    }
    ~StartUpSyncReqMsg() noexcept = default;  /*PRQA S 2135*/

    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        std::ignore = builder;
    }
};

}  // namespace ipc
}  // namespace stm

#endif  // PINGREPLYMSG_H_INCLUDED
