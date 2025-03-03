#ifndef ESM_INCLUDE_ESM_IECU_MODE_CUSTOMER_HPP
#define ESM_INCLUDE_ESM_IECU_MODE_CUSTOMER_HPP

#include <cstdint>
#include "ecu_state/EcuState_Enum.hpp"

namespace stm
{

namespace ecu
{
class IEcuModeCustomer
{
public:
    virtual ~IEcuModeCustomer() noexcept = default;

    /// @brief receive indexed sys mode, do extra action here
    /// @param index
    /// @param sys_mode
    virtual void ReceiveIndexedEcuMode(uint8_t index, SysModeType sys_mode) = 0;

    /// @brief update running sys mode from other internal modules, do extra action here
    /// @param sys_mode
    virtual void UpdateRunningSocMode(SysModeType sys_mode) = 0;
};

}  // namespace ecu
}  // namespace stm

#endif  // ESM_INCLUDE_ESM_IECU_MODE_CUSTOMER_HPP
