#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "SysModeMgr.hpp"
#include "global_config.hpp"
#include "SysModeGetImpl.hpp"

namespace stm
{
namespace ecu
{

SysModeMgr::SysModeMgr(msg_loop::EventHelper &f_event_helper)
  : _event_helper{f_event_helper}
  , _old_mmcu_sysmode{SysModeType::Reserved}
{
    LOG_DEBUG << "SysModeMgr proxy num: " << "[" << std::to_string(ECU_NUM) << "]";
    _get_mode_timer = std::make_unique<OneshotTimer>(6000, *this, &SysModeMgr::timerOutHandler);
    _event_helper.AttachTimer(*_get_mode_timer);
    _proxies_modes.fill(SysModeType::Reserved);
}


void SysModeMgr::Start() const
{
    _event_helper.Start();
}

void SysModeMgr::Stop() const
{
    _event_helper.DeattachTimer(*_get_mode_timer);
    _event_helper.Stop();
}

void SysModeMgr::stopTimer()
{
    //LOG_DEBUG;
    std::ignore = _get_mode_timer->Disable();
}

void SysModeMgr::timerOutHandler()
{
    LOG_ERROR << "get sysmode timeout,set value to invalid";
    ara::sm::EcuModeType proxy_vec{};
    for (auto& proxy_mode : _proxies_modes) {
        std::ignore = proxy_mode;
        proxy_vec.SysModes.push_back(static_cast<ara::sm::SysModeType>(SysModeType::Invalid));
    }
    updateSysModeToGetter(proxy_vec);
}

void SysModeMgr::enableTimer()
{
    //LOG_DEBUG;
    std::ignore = _get_mode_timer->Enable();
}

void SysModeMgr::fillAllModes(ecu::SysModeType f_mode)
{
    //LOG_DEBUG;
    std::fill(_proxies_modes.begin(), _proxies_modes.end(), f_mode);
}

void SysModeMgr::updateSysModeToGetter(ara::sm::EcuModeType& f_modes) {
    // LOG_DEBUG;
    const auto implPtr = _sysModeGetImpl.lock();
    if (implPtr) {
        implPtr->sysModeUpdated(f_modes);
    }
}

void SysModeMgr::UpdateFromProxy(uint8_t f_proxy_id, ecu::SysModeType f_sys_mode) /*PRQA S  4211*/
{
    //LOG_DEBUG;
    _event_helper.PostTask(std::bind(&SysModeMgr::handleProxySysMode, this, f_proxy_id, f_sys_mode));  /*PRQA S  4126*/
}

void SysModeMgr::handleProxySysMode(uint8_t f_proxy_id, ecu::SysModeType f_sys_mode)
{
    //LOG_DEBUG << "index: " << std::to_string(f_proxy_id) << ", f_sys_mode: " << SysModeType_Enum_To_String(f_sys_mode);

    if (f_proxy_id > _proxies_modes.size()) {
        LOG_ERROR << "index out of range: " << f_proxy_id << ", pls check";
        return;
    }

    _proxies_modes[f_proxy_id] = f_sys_mode;
    LOG_DEBUG << "Proxy " << std::to_string(f_proxy_id) << " updated SysMode to: " << SysModeType_Enum_To_String(f_sys_mode);
    //broadcast all soc mode to oberserver
    if (areAllSocProxyModeUpdated()) {
        if ((_old_mmcu_sysmode !=  f_sys_mode) &&  (f_proxy_id == PROXY_MMCU))
        {
            notifySocModeToObserver(f_sys_mode);
            _old_mmcu_sysmode = f_sys_mode;
        }
    }
    //update sysmode to getter
    if (areAllProxyModesUpdated()) {
        stopTimer();
        ara::sm::EcuModeType proxy_vec{};
        for (auto& proxy_mode : _proxies_modes) {
            proxy_vec.SysModes.push_back(static_cast<ara::sm::SysModeType>(proxy_mode));
        }

        for (size_t index = 0; index < proxy_vec.SysModes.size(); ++index) {
            LOG_DEBUG << "index: " << std::to_string(index) << " - " << "mode: "<< std::to_string(static_cast<uint8_t>(proxy_vec.SysModes[index]));
        }
        updateSysModeToGetter(proxy_vec);
    }
}


void SysModeMgr::setProxySysMode(ecu::SysModeType f_sys_mode) 
{
    LOG_DEBUG;

    setAllProxySysModes(f_sys_mode);
}

void SysModeMgr::getProxySysMode()
{
    //LOG_DEBUG;

    enableTimer();
    getAllProxySysModes();
}

bool SysModeMgr::isValidForProxyId2(uint8_t f_proxy_id, ecu::SysModeType f_sys_mode) const
{
    return ((f_proxy_id == 2) && (f_sys_mode == ecu::SysModeType::On || f_sys_mode == ecu::SysModeType::SWUpdate));
}

void SysModeMgr::setAllProxySysModes(ecu::SysModeType f_sys_mode)
{
    auto& proxy = proxies[0];
    for (uint8_t proxy_id = 0; proxy_id < ECU_NUM; proxy_id++) {
        if (proxy) {
            LOG_DEBUG << "setAllProxySysModes: ----->" << std::to_string(proxy_id);

            proxy->setProxySysMode(proxy_id,f_sys_mode);
        }
    }
}

void SysModeMgr::getAllProxySysModes()
{
    auto& proxy = proxies[0];
    for (uint8_t proxy_id = 0; proxy_id < ECU_NUM; proxy_id++) {
        if (proxy) {
            LOG_DEBUG << "getAllProxySysModes: <-----" << std::to_string(proxy_id);
            proxy->getProxySysMode(proxy_id);
        }
    }
}

void SysModeMgr::notifySocModeToObserver(ecu::SysModeType f_sys_mode)
{
    for (auto& observer : _observers) {
        observer.get().NotifySysModeChanged(f_sys_mode);
    }
}

bool SysModeMgr::areAllSocProxyModeUpdated()
{
    if (getProxyMode(PROXY_MMCU) == SysModeType::Reserved) {
        return false;
    }

    return true;
}

bool SysModeMgr::areAllProxyModesUpdated() const 
{
    //LOG_DEBUG;
    for (const auto& mode : _proxies_modes) {
        if (mode == ecu::SysModeType::Reserved) {
            //LOG_DEBUG << "some proxy not get sysmode";
            return false;
        }
    }
    //LOG_DEBUG;
    return true;
}



}  // namespace ecu
}  // namespace stm
