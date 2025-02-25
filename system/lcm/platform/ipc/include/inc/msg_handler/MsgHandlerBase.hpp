#ifndef MESSAGE_HADNLER_BASE_HPP_INCLUDED
#define MESSAGE_HADNLER_BASE_HPP_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/IProtocol.hpp"
#include "utilitymacros.hpp"

namespace stm
{
namespace ipc
{

class Handler
{
public:
    explicit Handler(uint8_t id);
    virtual ~Handler() noexcept = default;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(Handler);

    uint8_t getHandlerId() const;

    // This operation sends the specified message.
    virtual void SendMessage(IOutMessage &msg) = 0;

protected:
    // A unique identifier for the handler.
    // Note: This is the id that should be used in the "to" field of messages that are to be sent out this handler.
    uint8_t _id;
};


inline uint8_t Handler::getHandlerId() const
{
    return _id;
}

}  // namespace inc
}  // namespace stm

#endif  // ADAPTER_H_INCLUDED
