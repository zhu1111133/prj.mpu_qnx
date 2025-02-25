#ifndef ESM_INCLUDE_ESM_ECU_MODE_NOTIFIER_TYPE_HPP
#define ESM_INCLUDE_ESM_ECU_MODE_NOTIFIER_TYPE_HPP

#include "esm/EcuModeFormat.hpp"
#include "message.hpp"
#include "ara/sm/triggerout_ecustatenotifier_skeleton.h"
#include "ecu_state/EcuState_Enum.hpp"
#include "ara/core/vector.h"
namespace stm
{
namespace ecu
{

template<uint64_t NUM>
inline void Helper_BuildEcuModeNotifierType(
    const std::array<SysModeType, NUM> &soc_modes,
    GenericEcuModeNotifierType &ecu_mode)
{
    for (auto& sys_mode : soc_modes) {
        ecu_mode.SysModes.push_back(static_cast<ara::sm::SysModeType>(sys_mode));
    }
}

}  // namespace ecu
}  // namespace stm
#endif  // ESM_INCLUDE_ESM_ECU_MODE_NOTIFIER_TYPE_HPP
