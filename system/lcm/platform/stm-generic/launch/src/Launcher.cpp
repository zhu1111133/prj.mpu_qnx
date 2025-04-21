#define STM_LOG_CONTEXT LCH

#include "logging.hpp"

#include "fgutils.hpp"
#include "stringutils.hpp" /*PRQA S 1060*/

#include "Launcher.hpp"
#include "global_config.hpp"

#include "inc/Messages.h"
#include "inc/msg_router/MessageRouter.h"
#include "evt/message_fgm.hpp"
#include "evt/message_osm.hpp" /*PRQA S 1060*/
#include "evt/message_sh.hpp"
#include "evt/message_power_manager.hpp" /*PRQA S 1060*/
#include "ecu_state/EcuState_Enum.hpp"

namespace stm
{
namespace launch
{

Launcher::Launcher(
    msg_loop::EventHelper &event_helper,
    FgStateCollector &fg_state_collector,
    AswLauncher &asw_launcher)
: ISysModeObserver()
, _event_helper{event_helper}
, _sys_mode{ecu::SysModeType::Reserved}
, _fg_state_collector{fg_state_collector}
, _asw_launcher{asw_launcher}
{
    LOG_DEBUG;

    _event_helper.RegisterEventCallback(
        MsgId::kInitialMachineStsRsp,
        std::bind(&Launcher::handleInitialMachineStsMsg, this, std::placeholders::_1));
    _event_helper.RegisterEventCallback(
        MsgId::kPmShutdownPrepare,
        std::bind(&Launcher::handlePrepareShutdownMsg, this, std::placeholders::_1));        

    _event_helper.RegisterEventCallback(
        MsgId::kFgmFGStateSetResult,
        std::bind(&Launcher::handleFGStateSetResultMsg, this, std::placeholders::_1));

    _event_helper.RegisterEventCallback(
        MsgId::kAliveTokenReq,
        std::bind(&Launcher::handleAliveTokenReqMsg, this, std::placeholders::_1));
}

void Launcher::Init() const
{
    _event_helper.Start();

    _asw_launcher.Init();

    const auto task = [this] () -> void
    {
        _condition_met_helper->Run();
    };
    _event_helper.PostTask(task);
}

void Launcher::Stop() const
{
    _event_helper.Stop();
}

void Launcher::NotifySyncResult(bool result, ecu::SysModeType sys_mode)
{
    LOG_DEBUG;
    // ignored
    std::ignore = sys_mode;

    _asw_launcher.HandleSocModeSyncResult(result);

}

void Launcher::NotifySysModeChanged(ecu::SysModeType sys_mode)
{
    LOG_DEBUG;
    const auto task = [this, sys_mode] () -> void
    {
        LOG_DEBUG << ecu::SysModeType_Enum_To_String(_sys_mode)
            << " -> "  << ecu::SysModeType_Enum_To_String(sys_mode);
        _sys_mode = sys_mode;
        handleSettingNewState();

        _asw_launcher.HandleSettingNewState(sys_mode);
    };

    _event_helper.PostTask(task);
}

void Launcher::ConditionSatifiedNotify() /*PRQA S  4211*/
{
    startBSWIf();
}

void Launcher::handleSettingNewState()
{
    const std::string str_soc_mode = ecu::SysModeType_Enum_To_String(_sys_mode);
    switch (_condition_met_helper->GetState())
    {
    case CheckState::CHECK_FAILED:
    {
        LOG_ERROR << "BSW launch condition check failed, check why";
    }
    break;
    case CheckState::CHECKING:
    {
        LOG_INFO << "still in checking, update sys_mode only: " << str_soc_mode;
    }
    break;
    case CheckState::CHECK_OK:
    {
        LOG_INFO << "conditions already met, try changing state(" << str_soc_mode << ")";
        startBSWIf();
    }
    break;
    default:
    {
         break;
    }
    }
}

void Launcher::handleAliveTokenReqMsg(Message &msg) const   /*PRQA S 4283*/
{
    std::ignore = msg;
    _event_helper.SendEventTo<EventId::EventSuperVision>(std::make_unique<evt::AliveTokenRsp>("EventLauncher"));
}

void Launcher::handleInitialMachineStsMsg(Message &msg) const
{
    LOG_DEBUG;

    const auto& msgInitialMachineStsRsp = static_cast<evt::InitialMachineStateRsp&>(msg); /*PRQA S 3076*/

    const auto& state = msgInitialMachineStsRsp.getMachineInitStatus();
    if (state == evt::MachineInitStatus::MACHINESTATE_TRANSITION_SUCCESS) {
        _condition_met_helper->Meet(BswLaunchCondition::MACHINE_FG_STARTUP);
    } else {
        _condition_met_helper->SetFailed();
    }
}

void Launcher::handlePrepareShutdownMsg(Message &msg)
{
    LOG_DEBUG;

    std::ignore = static_cast<evt::PrepareShutdownMsg&>(msg); /*PRQA S 3076*/
    _asw_launcher.HandleTerminate();
    stopBSW();

    setFGState(FunctionGroupMachineFG::NAME, FunctionGroupMachineFGState::SHUTDOWN);
}

void Launcher::handleFGStateSetResultMsg(Message &msg)
{
    const auto& msgFGStateSetResult = static_cast<evt::FgmFGStateSetResult&>(msg);       /*PRQA S  3076*/

    const auto fg_info = msgFGStateSetResult.getFgmResultInfo();
    const uint64_t set_state_result = msgFGStateSetResult.getFgmResultType();
    switch (set_state_result)
    {
    case evt::EV_FGM_SET_FG_STATE_FAIL:
    {
        const auto data = SplitString(fg_info, ';');
        if (data.size() > 1U)
        {
            const auto& fg_name = data[0];
            const auto& fg_state = data[1];
            LOG_DEBUG << "|EV_FGM_SET_FG_STATE_FAIL: " << fg_name << ":" << fg_state;
            _fg_state_collector.ReportFgStateSetFailed(fg_name);
            if (fg_name == FunctionGroupSysModeFG::NAME)
            {
                _asw_launcher.sysModeStartResult(false);
            }
            if (fg_name == FunctionGroupPlatformFG::NAME)
            {
                LOG_DEBUG << "| platform start failed ,send platform msg to MCU";
                ipc::PlatformStartSyncMsg msg(0x00);
                ipc::MessageRouter::getInstance()->SendMessage(msg);
            }
        }
    }
    break;
    case evt::EV_FGM_SET_FG_STATE_SUCCESS:  /*PRQA S 4011*/
    {
        const auto data = SplitString(fg_info, ';');
        if (data.size() > 1U)
        {
            const auto& fg_name = data[0];
            const auto& fg_state = data[1];
            LOG_DEBUG << "|EV_FGM_SET_FG_STATE_SUCCESS: " << fg_name << ":" << fg_state;
            _fg_state_collector.ReceiveFgStateSetOK(fg_name, fg_state);
            if (fg_name == FunctionGroupSysModeFG::NAME)
            {
                _asw_launcher.sysModeStartResult(true);
            }

            if ((fg_name == FunctionGroupPlatformFG::NAME) && (fg_state != FunctionGroupCommon::OFF))
            {
                LOG_DEBUG << "| platform start successed,send platform msg to MCU";
                ipc::PlatformStartSyncMsg msg(0x01);
                ipc::MessageRouter::getInstance()->SendMessage(msg);
            }
        }
    }
    default:
    {
         break;
    }
    }
}

void Launcher::stopBSW() const
{
    LOG_INFO;

    setFGState(FunctionGroupPlatformFG::NAME, FunctionGroupCommon::OFF);
    setFGState(FunctionGroupSysModeFG::NAME, FunctionGroupCommon::OFF);
}

void Launcher::startBSWIf() const
{
    LOG_INFO;

    if (_sys_mode != ecu::SysModeType::Reserved) {
        setFGState(FunctionGroupSysModeFG::NAME, SysModeType_Enum_To_String(_sys_mode));
    }
}

void Launcher::setFGState(const std::string &name, const std::string &state) const
{
    std::string command = CreateFGRequestData({name}, state);
    LOG_DEBUG << "Launcher setState: " << command;
    _event_helper.SendEventTo<EventId::EventFgmManager>(std::make_unique<evt::FgmSetFGState>(command));
}

}  // namespace launch
}  // namespace stm
