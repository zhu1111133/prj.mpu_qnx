#ifndef IPC_INCLUDE_INC_MESSAGES_PEER_ECU_MODE_REQ_MSG_H
#define IPC_INCLUDE_INC_MESSAGES_PEER_ECU_MODE_REQ_MSG_H

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class ForwardPeerEcuModeReqMsg : public ForwardOutEIncMessage
{
public:
    ForwardPeerEcuModeReqMsg()
    : ForwardOutEIncMessage{MessageId::PEER_ECU_MODE_GET_REQ, g_forward_2_mmcu_sub_id}
    {}
    ~ForwardPeerEcuModeReqMsg() noexcept = default; /*PRQA S 2135 */

    void ForwardExtraSerialize(IFdbMsgBuilder &builder) override
    {
        std::ignore = builder;
    }
};

class PeerEcuModeReqMsg : public InEIncMessage
{
public:
    PeerEcuModeReqMsg()
    : InEIncMessage{MessageId::PEER_ECU_MODE_GET_REQ}
    {}
    ~PeerEcuModeReqMsg() noexcept = default;    /*PRQA S 2135 */

    void deserialize(IFdbMsgParser &parser) override
    {
        std::ignore = parser;
    }
};

}  // namespace inc
}  // namespace stm

#endif  // IPC_INCLUDE_INC_MESSAGES_PEER_ECU_MODE_REQ_MSG_H
