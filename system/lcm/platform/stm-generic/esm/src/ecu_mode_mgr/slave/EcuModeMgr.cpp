#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "EcuModeMgr.hpp"
#include "inc/msg_router/MessageRouter.h" /*PRQA S 1060*/
#include "inc/Messages.h"

#include "esm/IEcuModeEventNotifier.hpp"

namespace stm
{
namespace ecu
{

EcuModeMgr::EcuModeMgr(
    msg_loop::EventHelper &event_helper,
    ErrorReporter &error_reporter,
    uint32_t get_mcu_mode_interval_ms,
    uint32_t max_times,
    int32_t heartbeat_interval_ms)
: _internal{
    *this,
    1,
    event_helper,
    error_reporter,
    get_mcu_mode_interval_ms,
    max_times,
    heartbeat_interval_ms}
, _event_helper{event_helper}
{
    LOG_DEBUG << "role: SLAVE";
}

EcuModeMgr::~EcuModeMgr() noexcept
{
    constexpr uint32_t unused = 0;
    static_cast<void>(unused);
}

void EcuModeMgr::Init()
{
    _event_helper.Start();
    _internal.Init();
}

void EcuModeMgr::Run()
{
    _internal.Run();
}

void EcuModeMgr::Stop()
{
    _internal.Stop();
    _event_helper.Stop();
}

void EcuModeMgr::ReceiveIndexedEcuMode(uint8_t index, ecu::SysModeType sys_mode)
{
    static_cast<void>(index);
    static_cast<void>(sys_mode);
}

void EcuModeMgr::UpdateRunningSocMode(ecu::SysModeType sys_mode)
{
    // as slave ecu mode mgr, forward the updating ecu mode to master here
    ipc::ForwardUpdatingProvidedSocModeReqMsg request{_internal.GetIndex(), sys_mode};
    ipc::MessageRouter::getInstance()->SendMessage(request);
}

}  // namespace ecu
}  // namespace stm
