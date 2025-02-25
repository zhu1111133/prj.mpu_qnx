#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "McuProxy.hpp"
#include "SysModeHost.hpp"
#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"


namespace stm
{
namespace mcu
{

McuProxy::McuProxy(msg_loop::EventHelper &event_helper, ISysModeChangedFromHostNotifier &notifier)
: ipc::IEincStateObserver{}
, _get_paired_sys_mode_requester{
    event_helper,
    6,
    std::chrono::milliseconds(500),
    std::bind(&McuProxy::getPairedSysModeFailed, this)} /*PRQA S 4055*/
, _soc_mode_update_notifier_requester{
    event_helper,
    2,
    std::chrono::milliseconds(1000)}
, _event_helper{event_helper}
, _notifier{notifier}
{
}

void McuProxy::getPairedSysModeFailed()
{
    LOG_ERROR;
}

void McuProxy::Init()
{
    _get_paired_sys_mode_requester.Init();
    _soc_mode_update_notifier_requester.Init();
}

void McuProxy::DeInit()
{
    _soc_mode_update_notifier_requester.DeInit();
    _get_paired_sys_mode_requester.DeInit();
}

void McuProxy::Request_setSysModeFromExternal(ecu::SysModeType sys_mode)
{
    LOG_DEBUG;

    // sys_mode sent to MCU
    setSysMode(sys_mode);
}

McuProxy::~McuProxy() noexcept
{
    constexpr uint32_t unused = 0;
    static_cast<void>(unused);
}

void McuProxy::setSysMode(ecu::SysModeType sys_mode)
{
    _soc_mode_update_notifier_requester.RequestState([this, sys_mode] () -> void
    {
        ipc::SysModeSetReqMsg msg(sys_mode);
        ipc::MessageRouter::getInstance()->SendMessage(msg);
    });

#ifdef SYS_MODE_HOST_SOC
    _event_helper.PostTask([this, sys_mode] () -> void
    {
        if (_host != nullptr) {
            _host->SetSysMode(sys_mode);
        }
    });
#endif
}

void McuProxy::IPC_socModeSyncRspHandler()
{
    _soc_mode_update_notifier_requester.Done();
}

void McuProxy::Online()
{
    LOG_DEBUG;
    _get_paired_sys_mode_requester.RequestState([] () -> void
    {
        ipc::SysModeReqMsg msg;
        ipc::MessageRouter::getInstance()->SendMessage(msg);
    });
}

void McuProxy::IPC_receiveSysMode(ecu::SysModeType sys_mode)
{
    LOG_DEBUG;
    _event_helper.PostTask([this, sys_mode] () -> void
    {
        if (_get_paired_sys_mode_requester.IsDone()) {
            return;
        }
        _get_paired_sys_mode_requester.Done();

        handleReceiveSysMode(sys_mode);
    });
}

void McuProxy::IPC_receiveHotSwitchedSysMode(ecu::SysModeType sys_mode)
{
    LOG_DEBUG;
    _event_helper.PostTask([this, sys_mode] () -> void
    {
        handleReceiveSysMode(sys_mode);
    });
}

void McuProxy::handleReceiveSysMode(ecu::SysModeType sys_mode)
{
#ifdef SYS_MODE_HOST_SOC
    if (_host != nullptr) {
        sys_mode = _host->GetSysMode();
    }
#endif
    _notifier.ReceiveSysModeFromHost(sys_mode);
}

void McuProxy::Reset()
{
    LOG_DEBUG;
    _event_helper.PostTask([this] () -> void
    {
        LOG_INFO << "Reset called";
        ipc::ResetReqMsg msg(SOFT_RESET);
        ipc::MessageRouter::getInstance()->SendMessage(msg);
    });
}

}  // namespace mcu
}  // namespace stm
