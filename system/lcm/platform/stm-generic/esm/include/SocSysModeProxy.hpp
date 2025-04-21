#ifndef SOC_SYSMODE_PROXY_HPP
#define SOC_SYSMODE_PROXY_HPP

#include "EventHelper.hpp"
#include "ecu_state/EcuState_Enum.hpp"
#include "inc/Messages.h"
#include "ISysModeProxy.hpp"
#include "einc/IEincStateObserver.hpp"

namespace stm
{
namespace ecu
{
class SysModeMgr;
class SocSysModeProxy : public ipc::IEincStateObserver, public ISysModeProxy
{
public:
    SocSysModeProxy(msg_loop::EventHelper &f_event_helper);
    SocSysModeProxy(msg_loop::EventHelper &f_event_helper, std::shared_ptr<SysModeMgr> f_sysModeMgrPtr);
    SocSysModeProxy(const SocSysModeProxy&) = delete;
    SocSysModeProxy(const SocSysModeProxy&&) = delete;
    SocSysModeProxy& operator=(const SocSysModeProxy&) = delete;
    SocSysModeProxy& operator=(SocSysModeProxy&&) = delete;
    virtual ~SocSysModeProxy() noexcept = default;

protected:
    void Online() override;
    void setProxySysMode(uint8_t f_proxy_id, ecu::SysModeType f_sys_mode) override;
    void getProxySysMode(uint8_t f_proxy_id) override;
    void handleSysMode(ecu::SysModeType f_sys_mode);
private:
    msg_loop::EventHelper &_event_helper;
    std::shared_ptr<SysModeMgr> _sysModeMgr{nullptr};
};

}  // namespace ecu
}  // namespace stm

#endif  // SOC_SYSMODE_PROXY_HPP
