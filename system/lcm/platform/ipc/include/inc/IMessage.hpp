#ifndef IMESSAGE_H_INCLUDED
#define IMESSAGE_H_INCLUDED

#include "inc/MessageInfo.hpp"
#pragma GCC diagnostic push /*PRQA S 1040*/
#pragma GCC diagnostic ignored "-Wunused-parameter" /*PRQA S 1040*/
#include "IFdbMsgBuilder.h"
#pragma GCC diagnostic pop  /*PRQA S 1040*/

using ipc::fdbus::IFdbMsgBuilder;   /*PRQA S 2523*/
using ipc::fdbus::IFdbMsgParser;    /*PRQA S 2523*/

namespace stm
{
namespace ipc
{

class IOutMessage
{
public:
    virtual void serialize(IFdbMsgBuilder &builder) = 0;
    virtual ~IOutMessage() = default;
    virtual EMsgHandler getMsgHandler() const = 0;
    virtual MessageId getMessageId() const = 0;
    virtual EDomain getDomain() const = 0;
};

class IInMessage
{
public:
    virtual void deserialize(IFdbMsgParser &parser) = 0;
    virtual ~IInMessage() = default;
    virtual EMsgHandler getMsgHandler() const = 0;
    virtual MessageId getMessageId() const = 0;
};

}  // namespace ipc
}  // namespace stm

#endif  // MESSAGE_H_INCLUDED
