#ifndef IPC_INCLUDE_INC_EINC_MESSAGE_HPP
#define IPC_INCLUDE_INC_EINC_MESSAGE_HPP

#include "inc/IMessage.hpp"
#include "messages/EINCMsgCfg.hpp"

#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{
#ifdef ECU_EP_MASTER    /*PRQA S 1074   EOF*/
    constexpr EDomain g_domain{EDomain::MASTER_MCU};
#else
    constexpr EDomain g_domain{EDomain::SLAVE_MCU};
#endif

/// @brief helper class for handling einc message
class OutEIncMessage : public IOutMessage
{
public:

    OutEIncMessage(MessageId general_id, EMsgID sub_msg_id, EDomain domain = g_domain)
    : IOutMessage{}
    , _general_id{general_id}
    , _sub_msg_id{sub_msg_id}
    , _domain{domain}
    {
    }

    ~OutEIncMessage() noexcept override = default;
    EMsgHandler getMsgHandler() const override
    {
        return EMsgHandler::EINC;
    }

    MessageId getMessageId() const override
    {
        return _general_id;
    }

    EDomain getDomain() const override
    {
        return _domain;
    }

    void serialize(IFdbMsgBuilder &builder) override
    {
        auto& raw_builder = static_cast<CFdbRawMsgBuilder&>(builder);   /*PRQA S 3076*/
        raw_builder.serializer() << static_cast<uint8_t>(_sub_msg_id);

        ExtraSerialize(builder);
    }

    virtual void ExtraSerialize(IFdbMsgBuilder &builder) = 0;

protected:
    const MessageId _general_id;
    const EMsgID _sub_msg_id;
    EDomain _domain;
};

class ForwardOutEIncMessage : public OutEIncMessage
{
public:
    ForwardOutEIncMessage(MessageId general_id, EMsgID sub_msg_id)
    : OutEIncMessage{general_id, sub_msg_id, EDomain::MASTER_MCU}
    {
    }

    ~ForwardOutEIncMessage() noexcept override = default;

    void ExtraSerialize(IFdbMsgBuilder &builder) final
    {
        auto& raw_builder = static_cast<CFdbRawMsgBuilder&>(builder);   /*PRQA S 3076*/
        raw_builder.serializer() << static_cast<uint8_t>(_general_id);

        ForwardExtraSerialize(builder);
    }

    virtual void ForwardExtraSerialize(IFdbMsgBuilder &builder) = 0;
private:
    EDomain _domain{EDomain::MASTER_MCU};
};

class InEIncMessage : public IInMessage
{
public:
    explicit InEIncMessage(MessageId general_id)
    : IInMessage{}
    , _general_id{general_id}
    {
    }

    ~InEIncMessage() noexcept override = default;
    EMsgHandler getMsgHandler() const override
    {
        return EMsgHandler::EINC;
    }

    MessageId getMessageId() const override
    {
        return _general_id;
    }
private:
    const MessageId _general_id;
};

}  // namespace ipc
}  // namespace stm

#endif  // IPC_INCLUDE_INC_EINC_MESSAGE_HPP
