#ifndef RCM_REQ_MSG_H_INCLUDED
#define RCM_REQ_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/EincMessage.hpp"

namespace stm
{
namespace ipc
{

class RcmReqMsg : public OutEIncMessage
{
public:
    explicit RcmReqMsg()
    : OutEIncMessage{MessageId::RCM_REQ, EMsgID::REQ_RCM}
    {
    }
    ~RcmReqMsg() noexcept = default;    /*PRQA S 2135*/

    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        static_cast<void>(builder);
    }

private:
};

}  // namespace ipc
}  // namespace stm

#endif  // RCM_REQ_MSG_H_INCLUDED
