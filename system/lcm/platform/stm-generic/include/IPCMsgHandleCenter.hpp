#ifndef SRC_IPC_MSG_CENTER_HPP
#define SRC_IPC_MSG_CENTER_HPP

#include "inc/Messages.h"
#include "EcuModeMgrInternal.hpp"
#include "pm/StartSync.hpp"

namespace stm
{
namespace ipc
{
class IPCMsgHandleCenter
{
public:
    IPCMsgHandleCenter(
        mcu::McuProxy &mcu_proxy,
        ecu::EcuModeMgrInternal &ecu_mode_mgr_internal,
        ecu::EcuModeMgr &ecu_mode_mgr,
        pm::PowerManager &power_mgr,
        pm::ShutdownTrigger &shutdown_handler,
        pm::StartSync &start_sync)
    : _mcu_proxy{mcu_proxy}
    , _ecu_mode_mgr_internal{ecu_mode_mgr_internal}
    , _ecu_mode_mgr{ecu_mode_mgr}
    , _power_mgr{power_mgr}
    , _shutdown_handler{shutdown_handler}
    , _start_sync{start_sync}
    {}

    inline void RegisterIPCMsgHandler() /*PRQA S 4211*/
    {
#ifdef ECU_MODE_HAS_SLAVE
        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::PEER_ECU_MODE_GET_RSP,
            std::bind(&IPCMsgHandleCenter::IPC_receivePeerEcuMode, this, std::placeholders::_1));

        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::PEER_ECU_MODE_GET_REQ,
            std::bind(&IPCMsgHandleCenter::IPC_handleRequestEcuMode, this, std::placeholders::_1));
#endif

#ifdef ECU_EP_MASTER
        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::UPDATEING_PROVIDED_SOC_MODE_REQ,
            std::bind(&IPCMsgHandleCenter::IPC_updateProvidedSocMode, this, std::placeholders::_1));
#endif

        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::MCU_HEART_BEAT,
            std::bind(&IPCMsgHandleCenter::IPC_handleMcuHeartBeat, this, std::placeholders::_1));

        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::SYSMODE_GET_RSP,
            std::bind(&IPCMsgHandleCenter::IPC_receiveSysMode, this, std::placeholders::_1));

        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::SYSMODE_SET_RSP,
            std::bind(&IPCMsgHandleCenter::IPC_socModeSyncRspHandler, this, std::placeholders::_1));
        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::START_UP_SYNC_RSP_MSG,
            std::bind(&IPCMsgHandleCenter::IPC_StartSyncRspHandler, this, std::placeholders::_1));


        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::RESET_RSP,
            std::bind(&IPCMsgHandleCenter::IPC_mcuResetRspMsgHander, this, std::placeholders::_1));

        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::SHUTDOWN_P2_REQ,
            std::bind(&IPCMsgHandleCenter::IPC_shutdownP2MsgHandler, this, std::placeholders::_1));

        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::SHUTDOWN_P1_REQ,
            std::bind(&IPCMsgHandleCenter::IPC_shutdownMsgHandler, this, std::placeholders::_1));

        ipc::MessageRouter::getInstance()->RegisterMsgCbk(
            ipc::MessageId::HOT_SWITCHED_SYS_MODE,
            std::bind(&IPCMsgHandleCenter::IPC_receiveHotSwitchedSysMode, this, std::placeholders::_1));
    }

private:
    inline void IPC_shutdownMsgHandler(ipc::IInMessage& msg)    /*PRQA S 4283*/
    {
        static_cast<void>(msg);
        _shutdown_handler.IPC_shutdownMsgHandler();
    }

    inline void IPC_shutdownP2MsgHandler(ipc::IInMessage& msg)  /*PRQA S 4283*/
    {
        static_cast<void>(msg);
        _power_mgr.IPC_shutdownP2MsgHandler();
    }

    inline void IPC_mcuResetRspMsgHander(ipc::IInMessage& msg)  /*PRQA S 4283*/
    {
        static_cast<void>(msg);
        _power_mgr.IPC_mcuResetRspMsgHander();
    }

#ifdef ECU_MODE_HAS_SLAVE
    inline void IPC_receivePeerEcuMode(ipc::IInMessage &msg)
    {
        auto& response = static_cast<ipc::PeerEcuModeRspMsg&>(msg);     /*PRQA S 3076*/
        _ecu_mode_mgr_internal.IPC_receivePeerEcuMode(response.GetIndex(), response.GetSocMode());
    }

    inline void IPC_handleRequestEcuMode(ipc::IInMessage &msg)  /*PRQA S 4211*/
    {
        std::ignore = static_cast<ipc::PeerEcuModeReqMsg&>(msg);      /*PRQA S 3076*/

        _ecu_mode_mgr_internal.IPC_handleRequestEcuMode();
    }
#endif

#ifdef ECU_EP_MASTER
    inline void IPC_updateProvidedSocMode(ipc::IInMessage &msg)
    {
        LOG_DEBUG;

        auto& request = static_cast<ipc::UpdatingProvidedSocModeReqMsg&>(msg);      /*PRQA S 3076*/
        _ecu_mode_mgr.IPC_updateProvidedSocMode(request.GetIndex(), request.GetSocMode());
    }
#endif

    inline void IPC_receiveSysMode(ipc::IInMessage &msg)
    {
        auto& response = static_cast<ipc::SysModeRspMsg&>(msg);
        ecu::SysModeType sys_mode = response.GetSysMode();

        _mcu_proxy.IPC_receiveSysMode(sys_mode);
    }


    inline void IPC_socModeSyncRspHandler(ipc::IInMessage& msg)
    {
        static_cast<void>(msg);
        _mcu_proxy.IPC_socModeSyncRspHandler();
    }

    inline void IPC_receiveHotSwitchedSysMode(ipc::IInMessage& msg)
    {
        auto& notifier = static_cast<ipc::HotSwitchedSysModeMsg&>(msg);
        ecu::SysModeType sys_mode = notifier.GetSysMode();
        _mcu_proxy.IPC_receiveHotSwitchedSysMode(sys_mode);
    }

    inline void IPC_StartSyncRspHandler(ipc::IInMessage& msg)
    {
        static_cast<void>(msg);
        _start_sync.IPC_StartSyncRspHandler();
    }

    inline void IPC_handleMcuHeartBeat(ipc::IInMessage &msg)
    {
        static_cast<void>(msg);
        _ecu_mode_mgr_internal.IPC_handleMcuHeartBeat();
    }

private:
    mcu::McuProxy &_mcu_proxy;
    ecu::EcuModeMgrInternal &_ecu_mode_mgr_internal;
    ecu::EcuModeMgr &_ecu_mode_mgr;
    pm::PowerManager &_power_mgr;
    pm::ShutdownTrigger &_shutdown_handler;
    pm::StartSync &_start_sync;
};



}
}

#endif // SRC_IPC_MSG_CENTER_HPP
