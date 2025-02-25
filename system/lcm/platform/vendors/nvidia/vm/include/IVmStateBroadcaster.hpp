#ifndef VM_INLCUDE_IVM_STATE_BROADCASTER_HPP
#define VM_INLCUDE_IVM_STATE_BROADCASTER_HPP

#include "ara/sm/impl_type_vmstatetype.h"

namespace stm
{
namespace vm
{
class IVmStateBroadcaster
{
public:
    /// @brief broadcast when state changed
    /// @param state 
    virtual void Broadcast(ara::sm::VMStateType state) = 0;

    virtual ~IVmStateBroadcaster() noexcept = default;
};

}  // namespace vm
}  // namespace stm


#endif // VM_INLCUDE_IVM_STATE_BROADCASTER_HPP
