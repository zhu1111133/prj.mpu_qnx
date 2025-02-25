#ifndef INCLUDE_RCM_TRIGGER
#define INCLUDE_RCM_TRIGGER

#include "esm/IEcuModeEventNotifier.hpp"

namespace stm
{
namespace rcm
{

/// @brief used to notify MCU that current sys mode is RCM
class RCMTrigger :  public IEcuModeEventNotifier 
{
public:
    RCMTrigger() = default;
    ~RCMTrigger() noexcept override = default;
    RCMTrigger(const RCMTrigger&) = delete;
    RCMTrigger(const RCMTrigger&&) = delete;
    RCMTrigger& operator=(const RCMTrigger&) = delete;
    RCMTrigger& operator=(RCMTrigger&&) = delete;
protected:
    void SyncResult(bool result, stm::ecu::SysModeType sys_mode) override;
    void SysModeChanged(stm::ecu::SysModeType sys_mode) override;
private:
    void sendRCMRequestToMCU();
};

}  // namespace pm
}  // namespace stm

#endif
