#ifndef MCU_PROXY_INCLUDE_MCU_PROXY_HPP
#define MCU_PROXY_INCLUDE_MCU_PROXY_HPP

#include "ecu_state/EcuState_Enum.hpp"
#include "einc/IEincStateObserver.hpp"
#include "EventHelper.hpp"
#include "RetriedRequester.hpp"
#include "ISysModeChangedFromHostNotifier.hpp"

namespace stm
{
namespace mcu
{

class SysModeHost;
class McuProxy : public ipc::IEincStateObserver
{
public:
    McuProxy(msg_loop::EventHelper &event_helper, ISysModeChangedFromHostNotifier &notifier);
    ~McuProxy() noexcept override;

    McuProxy(const McuProxy&) = delete;
    McuProxy(McuProxy&& that) = delete;
    McuProxy& operator=(const McuProxy& that) = delete;
    McuProxy& operator=(McuProxy&&) = delete;

    void Init();
    void DeInit();

    /// @brief set sys_mode by client through ara::com, forward to mcu directly
    /// @param sys_mode 
    void Request_setSysModeFromExternal(ecu::SysModeType sys_mode);
    void IPC_socModeSyncRspHandler();
    void IPC_receiveSysMode(ecu::SysModeType sys_mode);
    void IPC_receiveHotSwitchedSysMode(ecu::SysModeType sys_mode);

    void Online() override;

    void Reset();

    void DebugIf_SetHost(SysModeHost *host)
    {
        _host = host;
    }
private:
    void setSysMode(ecu::SysModeType sys_mode);
    void getPairedSysModeFailed();
    void handleReceiveSysMode(ecu::SysModeType sys_mode);

private:
    RetriedRequester _get_paired_sys_mode_requester;
    RetriedRequester _soc_mode_update_notifier_requester;
    msg_loop::EventHelper &_event_helper;
    ISysModeChangedFromHostNotifier &_notifier;

    SysModeHost *_host{nullptr};

};

}  // namespace mcu
}  // namespace stm

#endif  // MCU_PROXY_INCLUDE_MCU_PROXY_HPP
