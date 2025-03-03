#ifndef MESSAGE_POWER_MANAGER_HPP
#define MESSAGE_POWER_MANAGER_HPP

#include "message.hpp"

namespace stm
{
namespace evt
{

enum class SupervisionType : uint8_t
{
    NO_TYPE,
    ALIVE,
    DEADLINE,
    LOGICAL
};

class FgmExecutionErrorMsg : public msg_loop::MessageOneWayBase
{
public:
    explicit FgmExecutionErrorMsg(SupervisionType type)
    : MessageOneWayBase{MsgId::kFgmExecutionError}
    , _type{type}
    {
    }

    SupervisionType getType() const
    {
        return _type;
    }

private:
    const SupervisionType _type;
};

class PrepareShutdownMsg : public msg_loop::MessageOneWayBase
{
public:
    PrepareShutdownMsg()
    : MessageOneWayBase{MsgId::kPmShutdownPrepare}
    {
    }
};

}  // namespace evt
}  // namespace stm

#endif  //MESSAGE_ETH_HPP
