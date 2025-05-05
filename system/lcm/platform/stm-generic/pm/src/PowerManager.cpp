#define STM_LOG_CONTEXT ALL
#include "logging.hpp"


#include "stringutils.hpp"
#include "pm/IErrorReporter.hpp"

#include "pm/PowerManager.hpp"
#include "pm/PowerManagerHelper.hpp" /*PRQA S 1060*/

#include <chrono>
#include <thread>

#include <set>
#include "fgutils.hpp" /*PRQA S 1060*/
#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"

#include "evt/message_fgm.hpp"
#include "evt/message_sh.hpp"
#include "evt/message_osm.hpp" /*PRQA S 1060*/
#include "global_config.hpp"

namespace stm
{
namespace pm
{

PowerManager::PowerManager(IErrorReporter &error_reporter, msg_loop::EventHelper& f_event_helper)
: IShutdownSignalReceiver()
, IAppShutdownStateReceiver()
, IBSWShutdownStateReceiver()
, IMachineFgShutdownStateReceiver()
, _error_reporter{error_reporter}
, _event_helper{f_event_helper}
, _observers{}
, _shutdown_type{ShutdownType::IDLE}
{
    LOG_DEBUG;
}


void PowerManager::Stop() const
{
    _event_helper.Stop();
}

void PowerManager::Init()
{
    LOG_INFO  << "post run timeout: " << "[" << kPostRunTimeoutValue << "]" << "ms "
                << "prepare shutdown timeout: " << "[" <<  kPrepareShutdownTimeoutValue << "]" << "ms "
                << "machineFG shutdown timeout: " << "[" <<  kMachineFGShutdownTimeoutValue << "]" << "ms ";

    _event_helper.RegisterEventCallback(MsgId::kFgmExecutionError, std::bind(&PowerManager::handleFgmExecutionErrorMsg, this, std::placeholders::_1));
    _event_helper.RegisterEventCallback(MsgId::kAliveTokenReq, std::bind(&PowerManager::handleAliveTokenReqMsg, this, std::placeholders::_1));
    _event_helper.Start();
    _state_timer = std::make_unique<OneshotTimer>(kPostRunTimeoutValue, *this, &PowerManager::postRunTimeout);
    _event_helper.AttachTimer(*_state_timer);
}

void PowerManager::IPC_mcuResetRspMsgHander() const
{
    LOG_DEBUG;
}

void PowerManager::IPC_shutdownP2MsgHandler() const
{
    LOG_DEBUG;
}

void PowerManager::handleAliveTokenReqMsg(Message &msg) const/*PRQA S 4212, 4211, 4283*/
{
    std::ignore = msg;
    _event_helper.SendEventTo<EventId::EventSuperVision>(std::make_unique<evt::AliveTokenRsp>("EventPowerManager"));
}

void PowerManager::handleFgmExecutionErrorMsg(Message &msg) const
{
    LOG_DEBUG;

    if (_shutdown_type != ShutdownType::IDLE) {
        LOG_WARN << "In shutting down phase, error report has been disabled";
        return;
    }

    auto& pm_fgm_execution_error_msg = static_cast<evt::FgmExecutionErrorMsg&>(msg);    /*PRQA S 3076*/

    const auto supervision_type = pm_fgm_execution_error_msg.getType();

    _error_reporter.Report(ReportId::PHM_SUPERVISION_FAILED, supervision_type);
}

void PowerManager::postRunTimeout()
{
    LOG_INFO << "Changing shutdown state to AppShutdownStart, due to PostRun timeout";

    notifyPowerState(StateNotifyType::APP_SHUTDOWN_TIMEOUT);
    doAppShutdownPhaseFinished();
}

void PowerManager::prepareShutdownTimeout()
{
    LOG_INFO << "Changing shutdown state to BswShutdownStart, due to prepare shutdown timeout";
    doBSWShutdownPhaseFinished();
}

void PowerManager::machinefgShutdownTimeout()
{
    LOG_INFO << "Changing shutdown state to MachineFGShutdown , due to machineFG shutdown timeout";
    doMachineFgShutdownPhaseFinished();
}


void PowerManager::Run() const
{
}

void PowerManager::AddObserver(IPowerStateObserver *observer)
{
    _observers.push_back(observer);
}

void PowerManager::ShutdownSignalReceived()
{
    const auto task = [this] () -> void
    {
        if (_shutdown_type != ShutdownType::IDLE) {
            LOG_ERROR << "expect ShutdownType::IDLE, actual: " << _shutdown_type;
            return;
        }
        LOG_INFO << "IDLE -> APP_SHUTDOWN_START";
        _shutdown_type = ShutdownType::APP_SHUTDOWN_START;
        _event_helper.SendEventTo<EventId::EventOsmState>(
            std::make_unique<evt::OsmStateMsg>(evt::OsmState::OSM_STATE_PREPARE_SHUTDOWN));
        // kill rb-dm firstly due to send tcp disconnect and can response positive ack
        KillHelper::kill_rb_dm();

        LOG_INFO << "post run timer activated (" << kPostRunTimeoutValue << " ms). ";
        std::ignore = _state_timer->Enable(kPostRunTimeoutValue);

        notifyPowerState(StateNotifyType::APP_SHUTDOWN_START);
    };
    _event_helper.PostTask(task);
}

/*HlAPPFG, SYSMODEFG ,PLATFORMFG shutdown successfule or prepare shutdown timer timeout will go here*/
void PowerManager::AppShutdownPhaseFinished()
{
    const auto task = [this] () -> void
    {
        doAppShutdownPhaseFinished();
    };
    _event_helper.PostTask(task);
}

void PowerManager::doAppShutdownPhaseFinished()
{
    if (_shutdown_type != ShutdownType::APP_SHUTDOWN_START) {
        LOG_ERROR << "expect ShutdownType::APP_SHUTDOWN_START, actual: " << _shutdown_type;
        return;
    }
    LOG_INFO << "APP_SHUTDOWN_START -> BSW_SHUTDOWN_START";
    _shutdown_type = ShutdownType::BSW_SHUTDOWN_START;

    std::ignore = _state_timer->Disable();

    //KillHelper::kill_phmd();

    _event_helper.SendEventTo<EventId::EventEcuModeManager>(
        std::make_unique<evt::PrepareShutdownMsg>());

    _event_helper.SendEventTo<EventId::EventOsmState>(
        std::make_unique<evt::OsmStateMsg>(evt::OsmState::OSM_STATE_PREPARE_SHUTDOWN_LEGACY));
    _event_helper.SendEventTo<EventId::EventOsmState>(
        std::make_unique<evt::OsmStateMsg>(evt::OsmState::OSM_STATE_ALL_CMP_PREPARE_SHUTDOWN));
    _event_helper.SendEventTo<EventId::EventOsmState>(
        std::make_unique<evt::OsmStateMsg>(evt::OsmState::OSM_STATE_SHUTDOWN));

    _event_helper.SendEventTo<EventId::EventLauncher>(
        std::make_unique<evt::PrepareShutdownMsg>());

    LOG_INFO << "prepare shutdown timer activated (" << kPrepareShutdownTimeoutValue << " ms). ";
    _state_timer->SetMethod(&PowerManager::prepareShutdownTimeout);
    std::ignore = _state_timer->Enable(kPrepareShutdownTimeoutValue);
}

/*HlAPPFG, SYSMODEFG ,PLATFORMFG shutdown successfule or prepare shutdown timer timeout will go here*/
void PowerManager::BSWShutdownPhaseFinished()
{
    const auto task = [this] () -> void
    {
        doBSWShutdownPhaseFinished();
    };
    _event_helper.PostTask(task);
}

void PowerManager::doBSWShutdownPhaseFinished()
{
    if (_shutdown_type != ShutdownType::BSW_SHUTDOWN_START) {
        LOG_ERROR << "expect ShutdownType::BSW_SHUTDOWN_START, actual: " << _shutdown_type;
        return;
    }
    LOG_INFO << "BSW_SHUTDOWN_START -> MACHINE_FG_SHUTDOWN_START";
    _shutdown_type = ShutdownType::MACHINE_FG_SHUTDOWN_START;

    std::ignore = _state_timer->Disable();

    LOG_INFO << "machineFG shutdown timer activated (" << kMachineFGShutdownTimeoutValue << " ms). ";
    _state_timer->SetMethod(&PowerManager::machinefgShutdownTimeout);
    std::ignore = _state_timer->Enable(kMachineFGShutdownTimeoutValue);

    notifyPowerState(StateNotifyType::MACHINE_FG_SHUTDOWN_START);
}

void PowerManager::MachineFgShutdownPhaseFinished()
{
    const auto task = [this] () -> void
    {
        doMachineFgShutdownPhaseFinished();
    };
    _event_helper.PostTask(task);
}

void PowerManager::doMachineFgShutdownPhaseFinished()
{
    LOG_DEBUG;
    if (_shutdown_type != ShutdownType::MACHINE_FG_SHUTDOWN_START) {
        LOG_ERROR << "expect ShutdownType::MACHINE_FG_SHUTDOWN_START, actual: " << _shutdown_type;
        return;
    }
    LOG_INFO << "MACHINE_FG_SHUTDOWN_START -> MACHINE_FG_SHUTDOWN_END";

    std::ignore = _state_timer->Disable();
    _shutdown_type = ShutdownType::MACHINE_FG_SHUTDOWN_END;

    P2ShutdownStart();
}

void PowerManager::P2ShutdownStart()
{
    const auto task = [this] () -> void
    {
        doP2ShutdownStart();
    };
    _event_helper.PostTask(task);
}

void PowerManager::doP2ShutdownStart()
{
    if (_shutdown_type != ShutdownType::MACHINE_FG_SHUTDOWN_END) {
        LOG_ERROR << "expect ShutdownType::MACHINE_FG_SHUTDOWN_END, actual: " << _shutdown_type;
        return;
    }
    LOG_INFO << "MACHINE_FG_SHUTDOWN_END -> P2_SHUTDOWN_START";

    _shutdown_type = ShutdownType::P2_SHUTDOWN_START;

    _event_helper.SendEventTo<EventId::EventOsmState>(
        std::make_unique<evt::OsmStateMsg>(evt::OsmState::OSM_STATE_OS_SHUTDOWN));

    _event_helper.SendEventTo<EventId::EventFgmManager>(
        std::make_unique<evt::FgmSetFGState>(CreateFGRequestData({FunctionGroupMachineFG::NAME}, FunctionGroupMachineFGState::SHUTDOWNOS)));
}

void PowerManager::notifyPowerState(StateNotifyType state_notify_type)
{
    for (auto& observer : _observers) {
        observer->PowerStateNotify(state_notify_type);
    }
}

}  // namespace pm
}  // namespace stm
