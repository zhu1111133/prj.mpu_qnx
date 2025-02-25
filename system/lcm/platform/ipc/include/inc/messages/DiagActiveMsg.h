#ifndef DIAG_ACTIVE_MSG_H_INCLUDED
#define DIAG_ACTIVE_MSG_H_INCLUDED

#include "inc/EincMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class DiagActiveMsg : public OutEIncMessage
{
public:
    DiagActiveMsg()
    : OutEIncMessage{MessageId::DIAG_ACTIVE, EMsgID::GEL_DIAG_ACTIVE}
    {
    }
    ~DiagActiveMsg() noexcept = default;    /*PRQA S 2135*/
    void ExtraSerialize(IFdbMsgBuilder &builder) override
    {
        std::ignore = builder;
    }
};

}  // namespace ipc
}  // namespace stm

#endif  // PINGREPLYMSG_H_INCLUDED
