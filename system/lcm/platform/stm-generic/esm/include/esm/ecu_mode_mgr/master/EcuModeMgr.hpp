#ifndef ESM_INCLUDE_ESM_ECU_MASTER_MODE_MGR_HPP
#define ESM_INCLUDE_ESM_ECU_MASTER_MODE_MGR_HPP

#include <memory>
#include "EcuModeMgrInternal.hpp"
#include "IEcuModeCustomer.hpp"

namespace stm
{
namespace ecu
{
class EcuModeHypervisor;
class EcuModeMgr : public IEcuModeCustomer
{
public:
    EcuModeMgr(
        msg_loop::EventHelper &event_helper,
        ErrorReporter &error_reporter,
        EcuModeHypervisor &hypervisor,
        uint32_t get_mcu_mode_interval_ms,
        uint32_t max_times,
        int32_t heartbeat_interval_ms);
    ~EcuModeMgr() noexcept override;

    EcuModeMgr(const EcuModeMgr&) = delete;
    EcuModeMgr(EcuModeMgr&& that) = delete;
    EcuModeMgr& operator=(const EcuModeMgr& that) = delete;
    EcuModeMgr& operator=(EcuModeMgr&&) = delete;

    void Init();
    void Run();
    void Stop() const;

    void IPC_updateProvidedSocMode(uint8_t index, ecu::SysModeType sys_mode);

    void RegisterEventNotifier(IEcuModeEventNotifier *event_notifier)
    {
        _internal.RegisterEventNotifier(event_notifier);
    }

    EcuModeMgrInternal& _getInternal()
    {
        return _internal;   /*PRQA S 4024*/
    }

private:
    void ReceiveIndexedEcuMode(uint8_t index, ecu::SysModeType sys_mode) override;

    void UpdateRunningSocMode(ecu::SysModeType sys_mode) override;

private:
    EcuModeMgrInternal _internal;
    msg_loop::EventHelper &_event_helper;
    EcuModeHypervisor &_hypervisor;
};

}  // namespace ecu
}  // namespace stm

#endif  // ESM_INCLUDE_ESM_ECU_MASTER_MODE_MGR_HPP
