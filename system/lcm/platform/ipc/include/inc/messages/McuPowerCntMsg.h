#ifndef MCU_POWER_CNT_MSG_H_INCLUDED
#define MCU_POWER_CNT_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class McuPowerCntMsg : public InEIncMessage
{
public:
    McuPowerCntMsg()
    : InEIncMessage{MessageId::MCU_POWER_CYCLE}
    {}
    ~McuPowerCntMsg() noexcept = default;   /*PRQA S 2135*/

    uint8_t GetPowerCycle() const
    {
        return power_cycle;
    }

    void deserialize(IFdbMsgParser &parser) override
    {
        auto& raw_parser = static_cast<CFdbRawMsgParser&>(parser);  /*PRQA S 3076*/
        raw_parser.deserializer() >> power_cycle >> app_cycle >> boot_cycle;
    }
private:
    uint8_t   power_cycle{0u};
    uint8_t   app_cycle{0u};
    uint8_t   boot_cycle{0u};

};

}  // namespace inc
}  // namespace stm

#endif  // PINGREPLYMSG_H_INCLUDED
