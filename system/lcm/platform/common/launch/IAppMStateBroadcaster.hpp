#ifndef COMMON_LAUNCH_IAPPM_STATE_BROADCASTER_HPP
#define COMMON_LAUNCH_IAPPM_STATE_BROADCASTER_HPP

#include "ara/sm/impl_type_appmstatetype.h"

namespace stm
{
namespace launch
{
class IAppMStateBroadcaster
{
public:
    /// @brief broadcast when state changed
    /// @param state 
    virtual void Broadcast(ara::sm::AppMStateType state) = 0;

    virtual ~IAppMStateBroadcaster() noexcept = default;
};

}  // namespace launch
}  // namespace stm


#endif // COMMON_LAUNCH_IAPPM_STATE_BROADCASTER_HPP
