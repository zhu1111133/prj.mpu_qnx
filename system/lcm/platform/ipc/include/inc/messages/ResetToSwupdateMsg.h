#ifndef RESET_TO_SWUPDATE_MSG_H_INCLUDED
#define RESET_TO_SWUPDATE_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class ReqToSwupdateMsg : public OutEIncMessage
{
public:
    ReqToSwupdateMsg()
    : OutEIncMessage{MessageId::REQ_TO_SWUPDATE_MSG, EMsgID::REQ_TO_SWUPDATE}
    {
    }
    ~ReqToSwupdateMsg() noexcept = default; /*PRQA S 2135 */ 

    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        static_cast<void>(builder);
    }
};

}  // namespace inc
}  // namespace stm

#endif  // PINGREPLYMSG_H_INCLUDED
