#define STM_LOG_CONTEXT ALL
#include "logging.hpp"
#include "stringutils.hpp"

#include "SocSysModeProxy.hpp"

#include "inc/msg_router/MessageRouter.h"
#include "global_config.hpp"
#include "SysModeMgr.hpp"

namespace stm
{
namespace ecu
{

SocSysModeProxy::SocSysModeProxy(msg_loop::EventHelper &f_event_helper)
  : _event_helper{f_event_helper}
{
    LOG_DEBUG;
}

SocSysModeProxy::SocSysModeProxy(msg_loop::EventHelper &f_event_helper, std::shared_ptr<SysModeMgr> f_sysModeMgrPtr)
  : _event_helper{f_event_helper}
  , _sysModeMgr{f_sysModeMgrPtr}
{
    LOG_DEBUG;
}

void SocSysModeProxy::setProxySysMode(uint8_t f_proxy_id, ecu::SysModeType f_sys_mode)
{
    std::ignore = f_proxy_id;
    LOG_DEBUG << "Proxy " << " setting SysMode to: " << SysModeType_Enum_To_String(f_sys_mode);
}

void SocSysModeProxy::getProxySysMode(uint8_t f_proxy_id)
{
    LOG_DEBUG;
    std::ignore = f_proxy_id;
}

void SocSysModeProxy::handleSysMode(ecu::SysModeType f_sys_mode)
{
    //notify soc mode change to sysmode mgr
    if (_sysModeMgr) {
        _sysModeMgr->UpdateFromProxy(2,f_sys_mode);
    }
}

}  // namespace ecu
}  // namespace stm

