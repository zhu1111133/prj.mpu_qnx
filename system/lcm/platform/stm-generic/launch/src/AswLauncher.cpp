#include <algorithm>

#define STM_LOG_CONTEXT LCH

#include "logging.hpp"
#include "global_config.hpp"

#include "AswLauncher.hpp"
#include "fgutils.hpp"
#include "evt/message_fgm.hpp"

namespace stm
{
namespace launch
{

AswLauncher::AswLauncher(
    msg_loop::EventHelper &event_helper,
    bool in_clone_state,
    const std::vector<ecu::SysModeType> &allowed_sys_modes)
: IStartupPhaseNotifier{}
, pm::IPowerStateObserver{}
, _event_helper{event_helper}
, _sys_mode{ecu::SysModeType::Reserved}
, _in_clone_state{in_clone_state}
, _parameter_timer{nullptr}
, _ecu_mode_sync_timer{nullptr}
, _allowed_sys_modes{allowed_sys_modes}
{

}

void AswLauncher::Init()
{
    if (_in_clone_state) {
        conditionFailed();
    }

    if (_parameter_timer != nullptr) {
        _event_helper.AttachTimer(*_parameter_timer);
        std::ignore = _parameter_timer->Enable();
    }
 
    if (_ecu_mode_sync_timer != nullptr) {
        _event_helper.AttachTimer(*_ecu_mode_sync_timer);
        std::ignore = _ecu_mode_sync_timer->Enable();
    }
}

void AswLauncher::InitDone()
{
    LOG_DEBUG;

    const auto task = [this] () -> void
    {
        conditionSatisfied(AswLaunchCondition::MACHINE_INIT_DONE);
    };

    _event_helper.PostTask(task);
}

void AswLauncher::Run()
{
    LOG_DEBUG;

    // trigger a checkpoint in case no condition configured
    const auto task = [this] () -> void
    {
        _condition_met_helper->Run();
    };

    _event_helper.PostTask(task);
}


void AswLauncher::PowerStateNotify(pm::StateNotifyType state_notify_type)
{
    const auto task = [this, state_notify_type] () -> void
    {
        if (state_notify_type == pm::StateNotifyType::APP_SHUTDOWN_START) {
            conditionFailed();
        }
    };

    _event_helper.PostTask(task);
}

void AswLauncher::ecuModeSyncResultTimeout()
{
    LOG_INFO << "Ecu mode sync result timeout";
    conditionFailed();
}

void AswLauncher::sysModeStartResult(bool result)
{
    const auto task = [this, result] () -> void
    {
        if (true == result) {
            conditionSatisfied(AswLaunchCondition::SYSMODE_FG_STARTUP);
        } else {
            conditionFailed();
        }
    };

    _event_helper.PostTask(task);
}

void AswLauncher::updateParameterTimeout()
{
    LOG_INFO << "Parameter update timeout, but take it as OK.";
    conditionSatisfied(AswLaunchCondition::PARAMETER_UPDATE_OK);
}

void AswLauncher::ParameterUpdated()
{
    const auto task = [this] () -> void
    {
        if (_parameter_timer != nullptr) {
            std::ignore = _parameter_timer->Disable();
        }
        conditionSatisfied(AswLaunchCondition::PARAMETER_UPDATE_OK);
    };

    _event_helper.PostTask(task);
}

void AswLauncher::conditionFailed()
{
    const bool result = _condition_met_helper->SetFailed();
    if (not result) {
        return;
    }
    LOG_INFO << "CheckState::CHECKING -> CheckState::CHECK_FAILED";

    for (auto& observer : _observers) {
        observer->AswLaunchResult(false);
    }
}

void AswLauncher::startAswIf() const
{
    const std::string str_soc_mode = SysModeType_Enum_To_String(_sys_mode);

    const auto iter = std::find(_allowed_sys_modes.begin(), _allowed_sys_modes.end(), _sys_mode);
    if (iter == _allowed_sys_modes.end()) {
        LOG_WARN << "ASW fg will NOT start in " << str_soc_mode << " mode";
        return;
    }

    _is_asw_fg_launched = true;
    LOG_INFO << "startup ASW fg in " << str_soc_mode << " mode";
    setFGState(FunctionGroupHlAppFG::NAME, str_soc_mode);

    for (auto& observer : _observers) {
        observer->AswLaunchResult(true);
    }
}

void AswLauncher::stopAsw() const
{
    if (_is_asw_fg_launched) {
        setFGState(FunctionGroupHlAppFG::NAME, FunctionGroupCommon::OFF);
    }
}

void AswLauncher::ConditionSatifiedNotify() const
{
    LOG_INFO << "CheckState::CHECKING -> CheckState::CHECK_OK";
    startAswIf();
}

void AswLauncher::HandleSocModeSyncResult(bool result)
{
    const auto task = [this, result] () -> void
    {
        if (_ecu_mode_sync_timer != nullptr) {
            std::ignore = _ecu_mode_sync_timer->Disable();
        }

        if (not result) {
            conditionFailed();
            return;
        }

        conditionSatisfied(AswLaunchCondition::ECU_MODE_MODE_CHECK_PASS);
	};
    _event_helper.PostTask(task);
}

void AswLauncher::HandleSettingNewState(ecu::SysModeType sys_mode)
{
    switch (_condition_met_helper->GetState())
    {
    case CheckState::CHECK_FAILED:
    {
        LOG_INFO << "asw NOT start, no need set new state";
    }
    break;
    case CheckState::CHECKING:
    {
        LOG_INFO << "still in checking, update sys_mode only";
        _sys_mode = sys_mode;
    }
    break;
    case CheckState::CHECK_OK:
    {
        const std::string str_soc_mode = ecu::SysModeType_Enum_To_String(sys_mode);
        LOG_INFO << "asw conditions already met, try changing state(" << str_soc_mode << ")";
        _sys_mode = sys_mode;
        startAswIf();
    }
    break;
    default:
    {
         break;
    }
    }
}

void AswLauncher::conditionSatisfied(AswLaunchCondition condition)
{
    const bool result = _condition_met_helper->Meet(condition);
    // maybe condition not exist
    if (not result) {
        return;
    }
    LOG_INFO << "Condition [" << AswLaunchCondition_Enum_To_String(condition) << "] satisfied";
} 

void AswLauncher::HandleTerminate()
{
    switch (_condition_met_helper->GetState())
    {
    case CheckState::CHECK_FAILED:
    {
        LOG_INFO << "asw NOT start, no need stop";
    }
    break;
    case CheckState::CHECKING:
    {
        conditionFailed();
    }
    break;
    case CheckState::CHECK_OK:
    {
        LOG_INFO << "Stop ASW";
        stopAsw();
    }
    break;
    default:
    {
         break;
    }
    }
}

void AswLauncher::setFGState(const std::string &name, const std::string &state) const
{
    std::string command = CreateFGRequestData({name}, state);
    LOG_DEBUG << "setState: " << command;
    _event_helper.SendEventTo<EventId::EventFgmManager>(std::make_unique<evt::FgmSetFGState>(command));
}

}  // namespace launch
}  // namespace stm
