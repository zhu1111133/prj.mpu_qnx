#ifndef MCU_SYSMODE_PROXY_HPP
#define MCU_SYSMODE_PROXY_HPP

#include "EventHelper.hpp"
#include "ecu_state/EcuState_Enum.hpp"
#include "inc/Messages.h"
#include "einc/IEincStateObserver.hpp"
#include "ISysModeProxy.hpp"
#include "RetriedRequester.hpp"
namespace stm
{
namespace ecu
{
class SysModeMgr;
class McuSysModeProxy : public ipc::IEincStateObserver, public ISysModeProxy
{
public:
    McuSysModeProxy(msg_loop::EventHelper &f_event_helper);
    McuSysModeProxy(msg_loop::EventHelper &f_event_helper, std::shared_ptr<SysModeMgr> f_sysModeMgrPtr);
    McuSysModeProxy(const McuSysModeProxy&) = delete;
    McuSysModeProxy(const McuSysModeProxy&&) = delete;
    McuSysModeProxy& operator=(const McuSysModeProxy&) = delete;
    McuSysModeProxy& operator=(McuSysModeProxy&&) = delete;
    virtual ~McuSysModeProxy() noexcept = default;

    void Init();
    void DeInit();
    void handleSysMode(uint8_t f_proxy_id, ecu::SysModeType f_sys_mode);
    void setMasterMcuSysModeSucceed();
    void setProxyMcuSysModeSucceed();
    void getProxyMcuSysModeSucceed(uint8_t f_sys_mode);
    void getMasterMcuSysModeSucceed(ecu::SysModeType f_sys_mode);
    void recvHotSwitchedSysMode(ecu::SysModeType f_sys_mode);
    void setMasterMcuSysModeFailed();
    void setProxyMcuSysModeFailed();
    void getMasterMcuSysModeFailed();
    void getProxyMcuSysModeFailed();
protected:
    void Online() override;
    void setProxySysMode(uint8_t f_proxy_id, ecu::SysModeType f_sys_mode) override;
    void getProxySysMode(uint8_t f_proxy_id) override;

private:
    msg_loop::EventHelper &_event_helper;
    std::shared_ptr<SysModeMgr> _sysModeMgr{nullptr};
    RetriedRequester _get_master_mcu_sys_mode_requester;
    RetriedRequester _get_proxy_mcu_sys_mode_requester;
    RetriedRequester _set_master_mcu_sys_mode_requester;
    RetriedRequester _set_proxy_mcu_sys_mode_requester;
};

}  // namespace ecu
}  // namespace stm

#endif  // MCU_SYSMODE_PROXY_HPP
