#ifndef START_UP_SYNC_RSP_MSG_H_INCLUDED
#define START_UP_SYNC_RSP_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class StartUpSyncRspMsg : public InEIncMessage
{
public:
    StartUpSyncRspMsg()
    : InEIncMessage{MessageId::START_UP_SYNC_RSP_MSG}
    {

    }
    ~StartUpSyncRspMsg() noexcept = default;  /*PRQA S 2135*/

    void deserialize(IFdbMsgParser &parser) override
    {
        std::ignore = parser;
    }

private:
};

}  // namespace ipc
}  // namespace stm

#endif  // PINGREPLYMSG_H_INCLUDED
