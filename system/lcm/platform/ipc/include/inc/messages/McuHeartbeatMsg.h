#ifndef MCU_HEART_MSG_H_INCLUDED
#define MCU_HEART_MSG_H_INCLUDED

#include "inc/EincMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class McuHeartbeatMsg : public InEIncMessage
{
public:
    McuHeartbeatMsg()
    : InEIncMessage{MessageId::MCU_HEART_BEAT}
    {}
    ~McuHeartbeatMsg() noexcept override = default;
    void deserialize(IFdbMsgParser &parser) override
    {
        std::ignore = parser;
    }

// EMsgID::GEL_MCU_HEART_BEAT
};

}  // namespace inc
}  // namespace stm

#endif  // PINGREPLYMSG_H_INCLUDED
