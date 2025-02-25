#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "EcuModeMgr.hpp"
#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"
#include "EcuModeHypervisor.hpp"
#include "global_config.hpp"


namespace stm
{
namespace ecu
{

EcuModeMgr::EcuModeMgr(
    msg_loop::EventHelper &event_helper,
    ErrorReporter &error_reporter,
    EcuModeHypervisor &hypervisor,
    uint32_t get_mcu_mode_interval_ms,
    uint32_t max_times,
    int32_t heartbeat_interval_ms)
    : IEcuModeCustomer()
    , _internal{
        *this,
        0,
        event_helper,
        error_reporter,
        get_mcu_mode_interval_ms,
        max_times,
        heartbeat_interval_ms}
    , _event_helper{event_helper}
    , _hypervisor{hypervisor}
{
    LOG_DEBUG << "role: MASTER";

}

EcuModeMgr::~EcuModeMgr() noexcept
{
    constexpr uint32_t unused = 0;
    if (unused >= 0)
    {
    }
}

void EcuModeMgr::Init()
{
    _hypervisor.Init();

    _event_helper.Start();
    _internal.Init();
}

void EcuModeMgr::Run()
{
    _internal.Run();
}

void EcuModeMgr::Stop() const /*PRQA S 4211*/
{
    _internal.Stop();
    _event_helper.Stop();
    _hypervisor.Deinit();
}

void EcuModeMgr::IPC_updateProvidedSocMode(uint8_t index, ecu::SysModeType sys_mode)
{
    _hypervisor.UpdateProvidedSysMode(index, sys_mode);
}

void EcuModeMgr::ReceiveIndexedEcuMode(uint8_t index, ecu::SysModeType sys_mode)
{
    _hypervisor.UpdateProvidedSysMode(index, sys_mode);
}

void EcuModeMgr::UpdateRunningSocMode(ecu::SysModeType sys_mode)
{
    _hypervisor.UpdateProvidedSysMode(_internal.GetIndex(), sys_mode);
}

}  // namespace ecu
}  // namespace stm
