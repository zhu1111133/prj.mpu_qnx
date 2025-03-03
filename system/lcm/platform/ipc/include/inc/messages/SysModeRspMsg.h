#ifndef MCU_MODE_RSP_MSG_H_INCLUDED
#define MCU_MODE_RSP_MSG_H_INCLUDED

#include "inc/EincMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"
#include "global_config.hpp"
#include "ecu_state/EcuState_Enum.hpp"

namespace stm
{
namespace ipc
{

class SysModeRspMsg : public InEIncMessage
{
public:
    ecu::SysModeType GetSysMode() const
    {
        return _sys_mode;
    }
    explicit SysModeRspMsg()
    : InEIncMessage{MessageId::SYSMODE_GET_RSP}
    {}
    ~SysModeRspMsg() noexcept override = default;
    void deserialize(IFdbMsgParser &parser) override
    {
        uint8_t sys_mode{0xFF};
        auto& raw_parser = static_cast<CFdbRawMsgParser&>(parser); /*PRQA S 3076*/
        raw_parser.deserializer() >> sys_mode;
        _sys_mode = static_cast<ecu::SysModeType>(sys_mode); /*PRQA S 4899*/
    }

private:
    ecu::SysModeType _sys_mode{ecu::SysModeType::Reserved};
};

class HotSwitchedSysModeMsg : public InEIncMessage
{
public:
    ecu::SysModeType GetSysMode() const
    {
        return _sys_mode;
    }
    explicit HotSwitchedSysModeMsg()
    : InEIncMessage{MessageId::HOT_SWITCHED_SYS_MODE}
    {}
    ~HotSwitchedSysModeMsg() noexcept override = default;
    void deserialize(IFdbMsgParser &parser) override
    {
        uint8_t sys_mode{0xFF};
        auto& raw_parser = static_cast<CFdbRawMsgParser&>(parser); /*PRQA S 3076*/
        raw_parser.deserializer() >> sys_mode;
        _sys_mode = static_cast<ecu::SysModeType>(sys_mode); /*PRQA S 4899*/
    }

private:
    ecu::SysModeType _sys_mode{ecu::SysModeType::Reserved};
};

}  // namespace inc
}  // namespace stm

#endif  // PINGREPLYMSG_H_INCLUDED
