#ifndef ESM_INCLUDE_ESM_IECU_MODE_EVENT_NOTIFIER_HPP
#define ESM_INCLUDE_ESM_IECU_MODE_EVENT_NOTIFIER_HPP

#include <cstdint>
#include "ecu_state/EcuState_Enum.hpp"

namespace stm
{

class IEcuModeEventNotifier
{
public:
    /// @brief called when peer ecu mode received
    /// @param result whether native sys mode is the same as peer sys mode
    /// @param sys_mode native sys mode
    virtual void SyncResult(bool result, stm::ecu::SysModeType sys_mode) = 0;

    /// @brief called when sys mode changed through TriggerInOut_SysModeRequest
    /// @param sys_mode 
    virtual void SysModeChanged(stm::ecu::SysModeType sys_mode) = 0;

    virtual ~IEcuModeEventNotifier() noexcept = default;
};

}  // namespace stm


#endif // ESM_INCLUDE_ESM_IECU_MODE_EVENT_NOTIFIER_HPP
