#ifndef MCU_PROXY_INLCUDE_ISYSMODE_CHANGED_FROM_HOST_NOTIFIER_HPP
#define MCU_PROXY_INLCUDE_ISYSMODE_CHANGED_FROM_HOST_NOTIFIER_HPP
#include "ecu_state/EcuState_Enum.hpp"

namespace stm
{
namespace mcu
{
class ISysModeChangedFromHostNotifier
{
public:
    /// @brief receive sys mode update from host side
    /// @param sys_mode 
    virtual void ReceiveSysModeFromHost(ecu::SysModeType sys_mode) = 0;

    virtual ~ISysModeChangedFromHostNotifier() noexcept = default;
};

}  // namespace mcu
}  // namespace stm


#endif // MCU_PROXY_INLCUDE_ISYSMODE_CHANGED_FROM_HOST_NOTIFIER_HPP
