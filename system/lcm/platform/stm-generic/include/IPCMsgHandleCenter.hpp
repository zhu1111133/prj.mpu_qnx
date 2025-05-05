#ifndef SRC_IPC_MSG_CENTER_HPP
#define SRC_IPC_MSG_CENTER_HPP

#include "inc/Messages.h"

#include "pm/HeartBeat.hpp"
#include "McuSysModeProxy.hpp"

namespace stm
{
namespace ipc
{
class IPCMsgHandleCenter
{
public:
    IPCMsgHandleCenter(
        std::shared_ptr<ecu::McuSysModeProxy> f_mcu_proxy,
        pm::PowerManager &f_power_mgr,
        pm::ShutdownTrigger &shutdown_handler,
        pm::HeartBeat &f_heart_beat)
    : _mcu_proxy{f_mcu_proxy}
    , _power_mgr{f_power_mgr}
    , _shutdown_handler{shutdown_handler}
    , _heart_beat{f_heart_beat}
    {}

    inline void RegisterIPCMsgHandler() /*PRQA S 4211*/
    {
        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::MCU_HEART_BEAT,
            std::bind(&IPCMsgHandleCenter::IPC_handleMcuHeartBeat, this, std::placeholders::_1));

        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::SYSMODE_GET_RSP,
            std::bind(&IPCMsgHandleCenter::getMasterMcuSysModeSucceed, this, std::placeholders::_1));
        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::SYSMODE_SET_RSP,
            std::bind(&IPCMsgHandleCenter::setMasterMcuSysModeSucceed, this, std::placeholders::_1));
        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::SET_PROXY_MCU_MODE_RSP,
            std::bind(&IPCMsgHandleCenter::setProxyMcuSysModeSucceed, this, std::placeholders::_1));
        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::GET_PROXY_MCU_MODE_RSP,
            std::bind(&IPCMsgHandleCenter::getProxyMcuSysModeSucceed, this, std::placeholders::_1));

        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::RESET_RSP,
            std::bind(&IPCMsgHandleCenter::IPC_mcuResetRspMsgHander, this, std::placeholders::_1));

        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::SHUTDOWN_P1_REQ,
            std::bind(&IPCMsgHandleCenter::IPC_shutdownMsgHandler, this, std::placeholders::_1));

        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::HOT_SWITCHED_SYS_MODE,
            std::bind(&IPCMsgHandleCenter::recvHotSwitchedSysMode, this, std::placeholders::_1));
    }

private:
    inline void IPC_shutdownMsgHandler(ipc::IInMessage& msg)    /*PRQA S 4283*/
    {
        static_cast<void>(msg);
        _shutdown_handler.IPC_shutdownMsgHandler();
    }

    inline void IPC_mcuResetRspMsgHander(ipc::IInMessage& msg)  /*PRQA S 4283*/
    {
        static_cast<void>(msg);
        _power_mgr.IPC_mcuResetRspMsgHander();
    }

    inline void getMasterMcuSysModeSucceed(ipc::IInMessage &msg)
    {
        auto& response = static_cast<ipc::SysModeRspMsg&>(msg);
        ecu::SysModeType sys_mode = response.GetSysMode();

        _mcu_proxy->getMasterMcuSysModeSucceed(sys_mode);
    }

    inline void getProxyMcuSysModeSucceed(ipc::IInMessage &msg)
    {
        auto& response = static_cast<ipc::GetProxyMCUModeRspMsg&>(msg);
        uint8_t sys_mode = response.GetSysMode();

        _mcu_proxy->getProxyMcuSysModeSucceed(sys_mode);
    }

    inline void setMasterMcuSysModeSucceed(ipc::IInMessage& msg)
    {
        static_cast<void>(msg);
        _mcu_proxy->setMasterMcuSysModeSucceed();
    }
    
    inline void setProxyMcuSysModeSucceed(ipc::IInMessage& msg)
    {
        static_cast<void>(msg);
        _mcu_proxy->setProxyMcuSysModeSucceed();
    }

    inline void recvHotSwitchedSysMode(ipc::IInMessage& msg)
    {
        auto& notifier = static_cast<ipc::HotSwitchedSysModeMsg&>(msg);
        ecu::SysModeType sys_mode = notifier.GetSysMode();
        _mcu_proxy->recvHotSwitchedSysMode(sys_mode);
    }

    inline void IPC_handleMcuHeartBeat(ipc::IInMessage &msg)
    {
        static_cast<void>(msg);

        _heart_beat.IPC_McuHeartBeatMsgHandler();
    }

private:
    std::shared_ptr<ecu::McuSysModeProxy> _mcu_proxy;
    pm::PowerManager &_power_mgr;
    pm::ShutdownTrigger &_shutdown_handler;
    pm::HeartBeat &_heart_beat;
};



}
}

#endif // SRC_IPC_MSG_CENTER_HPP
