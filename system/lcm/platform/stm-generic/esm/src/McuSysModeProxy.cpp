#define STM_LOG_CONTEXT ALL
#include "logging.hpp"
#include "stringutils.hpp"

#include "McuSysModeProxy.hpp"

#include "inc/msg_router/MessageRouter.h"
#include "global_config.hpp"
#include "SysModeMgr.hpp"

namespace stm
{
namespace ecu
{

McuSysModeProxy::McuSysModeProxy(msg_loop::EventHelper &f_event_helper)
  : _event_helper{f_event_helper}
  , _get_master_mcu_sys_mode_requester{
    f_event_helper,
    3,
    std::chrono::milliseconds(100),
    std::bind(&McuSysModeProxy::getMasterMcuSysModeFailed, this)} /*PRQA S 4055*/
  , _get_proxy_mcu_sys_mode_requester{
    f_event_helper,
    3,
    std::chrono::milliseconds(100),
    std::bind(&McuSysModeProxy::getProxyMcuSysModeFailed, this)} /*PRQA S 4055*/
  , _set_master_mcu_sys_mode_requester{
    f_event_helper,
    3,
    std::chrono::milliseconds(100),
    std::bind(&McuSysModeProxy::setMasterMcuSysModeFailed, this)} /*PRQA S 4055*/
  , _set_proxy_mcu_sys_mode_requester{
    f_event_helper,
    3,
    std::chrono::milliseconds(100),
    std::bind(&McuSysModeProxy::setProxyMcuSysModeFailed, this)} /*PRQA S 4055*/
{
    LOG_DEBUG;
}


void McuSysModeProxy::Init()
{
    _get_master_mcu_sys_mode_requester.Init();
    _get_proxy_mcu_sys_mode_requester.Init();
    _set_master_mcu_sys_mode_requester.Init();
    _set_proxy_mcu_sys_mode_requester.Init();
}

void McuSysModeProxy::DeInit()
{
    _get_master_mcu_sys_mode_requester.DeInit();
    _get_proxy_mcu_sys_mode_requester.DeInit();
    _set_master_mcu_sys_mode_requester.DeInit();
    _set_proxy_mcu_sys_mode_requester.DeInit();
}

McuSysModeProxy::McuSysModeProxy(msg_loop::EventHelper &f_event_helper, std::shared_ptr<SysModeMgr> f_sysModeMgrPtr)
  : _event_helper{f_event_helper}
  , _sysModeMgr{f_sysModeMgrPtr}
  , _get_master_mcu_sys_mode_requester{
    f_event_helper,
    3,
    std::chrono::milliseconds(100),
    std::bind(&McuSysModeProxy::getMasterMcuSysModeFailed, this)} /*PRQA S 4055*/
  , _get_proxy_mcu_sys_mode_requester{
    f_event_helper,
    3,
    std::chrono::milliseconds(100),
    std::bind(&McuSysModeProxy::getProxyMcuSysModeFailed, this)} /*PRQA S 4055*/
  , _set_master_mcu_sys_mode_requester{
    f_event_helper,
    3,
    std::chrono::milliseconds(100),
    std::bind(&McuSysModeProxy::setMasterMcuSysModeFailed, this)} /*PRQA S 4055*/
  , _set_proxy_mcu_sys_mode_requester{
    f_event_helper,
    3,
    std::chrono::milliseconds(100),
    std::bind(&McuSysModeProxy::setProxyMcuSysModeFailed, this)} /*PRQA S 4055*/
{
    LOG_DEBUG;
}

//when einc online, wo need get mcu mode
void McuSysModeProxy::Online()
{
    LOG_DEBUG;
    _event_helper.PostTask([this] () -> void
    {
        _get_master_mcu_sys_mode_requester.RequestState([] () -> void
        {
            ipc::SysModeReqMsg msg;
            ipc::MessageRouter::getInstance()->SendMessage(msg);
        });
    });
}

void McuSysModeProxy::getProxySysMode(uint8_t f_proxy_id)
{
    //LOG_DEBUG;

    if (PROXY_MMCU == f_proxy_id)
    {
        _event_helper.PostTask([this] () -> void
        {
            LOG_DEBUG << "getProxySysMode Master";
            _get_master_mcu_sys_mode_requester.RequestState([this] ()  -> void
            {
                LOG_DEBUG << "getProxySysMode master";
                ipc::SysModeReqMsg msg;
                ipc::MessageRouter::getInstance()->SendMessage(msg);
            });
        });
    }
    else if (PROXY_SMCU == f_proxy_id)
    {
        _event_helper.PostTask([this] () -> void
        {
            LOG_DEBUG << "getProxySysMode SALVE";
            _get_proxy_mcu_sys_mode_requester.RequestState([this] () -> void
            {
                LOG_DEBUG << "getProxySysMode slave";
                ipc::GetProxyMCUModeReqMsg msg;
                ipc::MessageRouter::getInstance()->SendMessage(msg);
            });
        });
    }
    else 
    {

    }
}

void McuSysModeProxy::getProxyMcuSysModeSucceed(uint8_t f_sys_mode)
{
    //LOG_DEBUG;

    ecu::SysModeType sys_mode{SysModeType::Reserved};
    _event_helper.PostTask([this, f_sys_mode, &sys_mode] () -> void
    {
        if (_get_proxy_mcu_sys_mode_requester.IsDone()) {
            return;
        }
        _get_proxy_mcu_sys_mode_requester.Done();


        if (f_sys_mode == 0x00)
        {
            sys_mode = ecu::SysModeType::On;
            LOG_INFO << "get proxy mcu succeed: normal";
        }
        else if (f_sys_mode == 0x01)
        {
            sys_mode = ecu::SysModeType::SWUpdate;
            LOG_INFO << "get proxy mcu succeed: bootloader";
        }
        else
        {
            LOG_ERROR << "invalid mode get from proxy mcu";
        }
        handleSysMode(PROXY_SMCU, sys_mode);
    });
}

void McuSysModeProxy::getMasterMcuSysModeSucceed(ecu::SysModeType f_sys_mode)
{
    //LOG_DEBUG;

    _event_helper.PostTask([this, f_sys_mode] () -> void
    {
        if (_get_master_mcu_sys_mode_requester.IsDone()) {
            return;
        }
        _get_master_mcu_sys_mode_requester.Done();

        LOG_DEBUG << "get master SysMode succeed: " << SysModeType_Enum_To_String(f_sys_mode);

        handleSysMode(PROXY_MMCU, f_sys_mode);
    });
}

void McuSysModeProxy::getMasterMcuSysModeFailed()
{
    LOG_ERROR;
    _event_helper.PostTask([this] () -> void
    {
        _get_master_mcu_sys_mode_requester.Done();
    });
}

void McuSysModeProxy::getProxyMcuSysModeFailed()
{
    LOG_ERROR;
    _event_helper.PostTask([this] () -> void
    {
        _get_proxy_mcu_sys_mode_requester.Done();
    });
}

void McuSysModeProxy::handleSysMode(uint8_t f_proxy_id, ecu::SysModeType f_sys_mode)
{
    //LOG_DEBUG;
    _event_helper.PostTask([this, f_proxy_id, f_sys_mode] () -> void
    {
        //notify soc mode change to sysmode mgr
        if (_sysModeMgr) {
            _sysModeMgr->UpdateFromProxy(f_proxy_id, f_sys_mode);
        }
    });
}

void McuSysModeProxy::setProxySysMode(uint8_t f_proxy_id, ecu::SysModeType f_sys_mode)
{
    //LOG_DEBUG << "set specific proxy sysmode";
    if (PROXY_MMCU == f_proxy_id)
    {
        LOG_DEBUG << "setProxySysMode Master";
        _event_helper.PostTask([this,f_proxy_id, f_sys_mode] () -> void
        {

            _set_master_mcu_sys_mode_requester.RequestState([this,f_proxy_id, f_sys_mode] () -> void
            {
                    LOG_DEBUG << "master setting SysMode to: " << SysModeType_Enum_To_String(f_sys_mode);
                    ipc::SysModeSetReqMsg msg(f_sys_mode);
                    ipc::MessageRouter::getInstance()->SendMessage(msg);
            });
        });
    }
    else if (PROXY_SMCU == f_proxy_id)
    {
        LOG_DEBUG << "set slave proxy sysmode";
        _event_helper.PostTask([this,f_proxy_id, f_sys_mode] () -> void
        {
            _set_proxy_mcu_sys_mode_requester.RequestState([this,f_proxy_id, f_sys_mode] () -> void
            {
                    uint8_t proxy_mode_set{0xFF};
                    if (f_sys_mode == ecu::SysModeType::On)
                    {
                        proxy_mode_set = 0x00;
                        LOG_DEBUG << "slave setting SysMode to: " << SysModeType_Enum_To_String(f_sys_mode);
                    }
                    else if (f_sys_mode == ecu::SysModeType::SWUpdate)
                    {
                        proxy_mode_set = 0x01;
                        LOG_DEBUG << "slave setting SysMode to: " << SysModeType_Enum_To_String(f_sys_mode);
                    }
                    else
                    {
                        LOG_ERROR << "invalid mode set to proxy mcu";
                    }
                    ipc::SetProxyMCUModeReqMsg msg(proxy_mode_set);
                    ipc::MessageRouter::getInstance()->SendMessage(msg);
            });
        });
    }
    else
    {
    }
}

void McuSysModeProxy::setMasterMcuSysModeSucceed()
{
    LOG_DEBUG;
    _event_helper.PostTask([this] () -> void
    {
        _set_master_mcu_sys_mode_requester.Done();
    });
}

void McuSysModeProxy::setProxyMcuSysModeSucceed()
{
    LOG_DEBUG;
    _event_helper.PostTask([this] () -> void
    {
        _set_proxy_mcu_sys_mode_requester.Done();
    });
}

void McuSysModeProxy::setMasterMcuSysModeFailed()
{
    LOG_ERROR;
    _event_helper.PostTask([this] () -> void
    {
        _set_master_mcu_sys_mode_requester.Done();
    });
}

void McuSysModeProxy::setProxyMcuSysModeFailed()
{
    LOG_ERROR;
    _event_helper.PostTask([this] () -> void
    {
        _set_proxy_mcu_sys_mode_requester.Done();
    });
}

void McuSysModeProxy::recvHotSwitchedSysMode(ecu::SysModeType f_sys_mode)
{
    LOG_DEBUG;

    _event_helper.PostTask([this, f_sys_mode] () -> void
    {
        handleSysMode(PROXY_MMCU,f_sys_mode);
    });
}

}  // namespace ecu
}  // namespace stm

