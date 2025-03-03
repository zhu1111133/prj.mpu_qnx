#ifndef COMMON_PM_IAPP_INIT_DONE_NOtiFIER_HPP
#define COMMON_PM_IAPP_INIT_DONE_NOtiFIER_HPP

#include "ecu_state/EcuState_Enum.hpp"

namespace stm
{
namespace pm
{

class IAppInitDoneNotifier
{
public:
    /// @brief when all apps reported, notify out with sys mode
    /// @param sys_mode 
    virtual void AppInitPhaseFinished(ecu::SysModeType sys_mode) = 0;
    virtual ~IAppInitDoneNotifier() noexcept = default;
};

}  // namespace pm
}  // namespace stm
#endif /* COMMON_PM_IAPP_INIT_DONE_NOtiFIER_HPP */
