#ifndef SYSMODE_MGR_HPP
#define SYSMODE_MGR_HPP

#include "ara/sm/impl_type_ecumodetype.h"
#include "EventHelper.hpp"
#include "ISysModeProxy.hpp"
#include "esm/ISysModeObserver.hpp"

#include <memory>
#include <array>

namespace stm
{
namespace ecu
{

class SysModeGetImpl;
class SysModeMgr
{
public:
    explicit SysModeMgr(msg_loop::EventHelper &f_event_helper);
    ~SysModeMgr() noexcept
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }

    SysModeMgr(const SysModeMgr&) = delete;
    SysModeMgr(SysModeMgr&& that) = delete;
    SysModeMgr& operator=(const SysModeMgr& that) = delete;
    SysModeMgr& operator=(SysModeMgr&&) = delete;

    void Start() const;
    void Stop() const;

    void AddProxy(std::shared_ptr<ISysModeProxy> proxy) {
        proxies.push_back(proxy);
    }

    void UpdateFromProxy(uint8_t f_proxy_id, ecu::SysModeType f_sys_mode);
    void handleProxySysMode(uint8_t f_proxy_id, ecu::SysModeType f_sys_mode);

    void addSysModeObserver(std::reference_wrapper<ISysModeObserver> f_notifier)
    {
        _observers.push_back(f_notifier);
    }
    bool isValidForProxyId2(uint8_t f_proxy_id, ecu::SysModeType f_sys_mode) const;
    void registerSysModeGetImpl(std::weak_ptr<SysModeGetImpl> f_sysModeGetImplPtr) {
        _sysModeGetImpl = f_sysModeGetImplPtr;
    }

    void updateSysModeToGetter(ara::sm::EcuModeType&  f_modes);
    void notifySocModeToObserver(ecu::SysModeType f_sys_mode);
    void setProxySysMode(ecu::SysModeType f_sys_mode);
    void getProxySysMode();
    bool areAllProxyModesUpdated() const;
    bool areAllSocProxyModeUpdated();
    ecu::SysModeType getProxyMode(uint8_t index) const {
        if (index < _proxies_modes.size()) {
            return _proxies_modes[index];
        }

        return ecu::SysModeType::Invalid;
    }

    void storeProxyMode(uint8_t index, ecu::SysModeType mode) {
        if (index < _proxies_modes.size()) {
            _proxies_modes[index] = mode;
        }
    }

    void fillAllModes(ecu::SysModeType f_mode);
private:
    void enableTimer();
    void timerOutHandler();
    void stopTimer();
    void setAllProxySysModes(ecu::SysModeType f_sys_mode);
    void getAllProxySysModes();
    std::vector<std::shared_ptr<ISysModeProxy>> proxies{};
    std::vector<std::reference_wrapper<ISysModeObserver>> _observers{};
    std::array<ecu::SysModeType, ECU_NUM> _proxies_modes;
    msg_loop::EventHelper &_event_helper;
    uint8_t _proxyId;
    std::weak_ptr<SysModeGetImpl> _sysModeGetImpl;
    ecu::SysModeType _old_mmcu_sysmode;
    using OneshotTimer = msg_loop::OneshotTimer<SysModeMgr>;
    OneshotTimer::Ptr _get_mode_timer{nullptr};
};

}  // namespace ecu
}  // namespace stm

#endif  // SYSMODE_MGR_HPP
