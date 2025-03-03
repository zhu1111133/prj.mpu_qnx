#ifndef IPC_INCLUDE_INC_MESSAGES_UPDATING_PROVIDED_ECU_MODE_REQ_MSG_H
#define IPC_INCLUDE_INC_MESSAGES_UPDATING_PROVIDED_ECU_MODE_REQ_MSG_H

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"
#include "ecu_state/EcuState_Enum.hpp"
namespace stm
{
namespace ipc
{
class ForwardUpdatingProvidedSocModeReqMsg : public ForwardOutEIncMessage
{
public:
    ForwardUpdatingProvidedSocModeReqMsg(uint8_t index, stm::ecu::SysModeType sys_mode)
    : ForwardOutEIncMessage{MessageId::UPDATEING_PROVIDED_SOC_MODE_REQ, EMsgID::GEL_SSOC_2_MSOC_FORWARD}
    , _index{index}
    , _sys_mode{static_cast<uint8_t>(sys_mode)}
    {
    }

    ~ForwardUpdatingProvidedSocModeReqMsg() noexcept = default; /*PRQA S 2135*/

    void ForwardExtraSerialize(IFdbMsgBuilder &builder) override
    {
        auto& raw_builder = static_cast<CFdbRawMsgBuilder&>(builder);   /*PRQA S 3076*/
        raw_builder.serializer()
            << _index
            << _sys_mode
            << 0xFF;
    }

private:
    uint8_t _index;
    uint8_t _sys_mode;
};

class UpdatingProvidedSocModeReqMsg : public InEIncMessage
{
public:
    explicit UpdatingProvidedSocModeReqMsg()
    : InEIncMessage{MessageId::UPDATEING_PROVIDED_SOC_MODE_REQ}
    {}
    ~UpdatingProvidedSocModeReqMsg() noexcept = default;    /*PRQA S 2135*/

    uint8_t GetIndex()  const
    {
        return _index;
    }

    ecu::SysModeType GetSocMode() const
    {
        return static_cast<ecu::SysModeType>(_sys_mode);
    }

    void deserialize(IFdbMsgParser &parser) override
    {
        auto& raw_parser = static_cast<CFdbRawMsgParser&>(parser);  /*PRQA S 3076*/
        raw_parser.deserializer()
            >> _index
            >> _sys_mode;
    }
private:
    uint8_t _index{0xFF};
    uint8_t _sys_mode{0xFF};
};

}  // namespace inc
}  // namespace stm

#endif  // IPC_INCLUDE_INC_MESSAGES_UPDATING_PROVIDED_ECU_MODE_REQ_MSG_H
