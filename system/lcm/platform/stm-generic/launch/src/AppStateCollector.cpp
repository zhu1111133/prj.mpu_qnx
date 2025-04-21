#include <algorithm>

#define STM_LOG_CONTEXT PM
#include "logging.hpp"

#include "AppStateCollector.hpp"
#include "pm/IAppInitDoneNotifier.hpp"
#include "pm/IShutdownStateReceiver.hpp"
namespace stm
{
namespace launch
{

static const std::map<ecu::SysModeType, uint32_t> g_reportCaseMap
{
    {ecu::SysModeType::On,          IN_NORMAL  },
    {ecu::SysModeType::HOL,         IN_HOL     },
    {ecu::SysModeType::HIL,         IN_HIL     },
    {ecu::SysModeType::SWUpdate,    IN_SWUPDATE},
    {ecu::SysModeType::DV,          IN_DV      },
    {ecu::SysModeType::CF,          IN_CF      },
    {ecu::SysModeType::EOL,         IN_EOL     },
    {ecu::SysModeType::RCM,         IN_RCM     },
};

AppStateCollector::AppStateCollector(
    pm::IAppInitDoneNotifier &init_done_notifier,
    pm::IAppShutdownStateReceiver &app_shutdown_state_receiver,
    launch::IAppMStateBroadcaster &broadcaster)
: pm::IPowerStateObserver()
, ISysModeObserver()
, IAswLaunchResultObserver()
, _sys_mode{ecu::SysModeType::Reserved}
, _init_done_notifier{init_done_notifier}
, _collection_state(CollectionState::IDLE)
, _event_loop{"app_state_collector"}
, _app_shutdown_state_receiver{app_shutdown_state_receiver}
, _broadcaster{broadcaster}
{
    LOG_DEBUG;
    buildReportList();
}

void AppStateCollector::buildReportList()
{
    _app_not_report_list.clear();

    constexpr uint32_t mask{256u};
    for(auto& pair : g_appAvailableSocModesMap)
    {
        const bool is_in_mode = pair.second & mask;
        // in startup phase, sys mode is unknown, then put all reporters in the list
        //     * when sys mode received, remove reporters which are not launched in this mode
        //     * when reporters reporting, remove them from list also
        if (_sys_mode == ecu::SysModeType::Reserved || is_in_mode) {
            _app_not_report_list.push_back(pair.first);
            LOG_INFO << "["<< AppName_Enum_To_String(pair.first) <<"]" << " in current FG!";
        }
    }

    // trick: if no reporter, use SELF to trigger report ready notification
    _app_not_report_list.push_back(AppName::SELF);
}

void AppStateCollector::Init()
{
    _init_done_collect_timer = std::make_unique<OneshotTimer>(kInitDoneTimeoutVal, *this, &AppStateCollector::initDoneCollectTimeout);
}

void AppStateCollector::Run()
{
    _event_loop.Start();
    _event_loop.AttachTimer(*_init_done_collect_timer);

    const auto task = [this] () -> void
    {
        LOG_INFO << "IDLE -> INIT_DONE";
        _collection_state = CollectionState::INIT_DONE;
        _condition_met_helper->Run();

        _broadcaster.Broadcast(ara::sm::AppMStateType::APPM_INIT_DONE);
    };
    _event_loop.PostTask(task);
}

void AppStateCollector::Stop()
{
    _event_loop.DeattachTimer(*_init_done_collect_timer);
    _event_loop.Stop();
}

void AppStateCollector::initDoneCollectTimeout()
{
    if (_collection_state != CollectionState::INIT_DONE) {
        LOG_ERROR << "expect state: INIT_DONE, but actual: " << CollectionState_Enum_To_String(_collection_state) << ", pls check";
        return;
    }
    LOG_INFO << CollectionState_Enum_To_String(_collection_state) << " -> INIT_DONE_COLLECTION_TIMEOUT";
    _collection_state = CollectionState::INIT_DONE_COLLECTION_TIMEOUT;

    printNonReportClient();
    _app_not_report_list.clear();
}

void AppStateCollector::NotifySyncResult(bool result, ecu::SysModeType sys_mode)
{
    std::ignore = result;
    std::ignore = sys_mode;
}

void AppStateCollector::NotifySysModeChanged(ecu::SysModeType sys_mode)
{
    const auto task = [this, sys_mode] () -> void
    {
        LOG_DEBUG << ecu::SysModeType_Enum_To_String(_sys_mode)
            << " -> "  << ecu::SysModeType_Enum_To_String(sys_mode);
        if (_sys_mode == ecu::SysModeType::Reserved) {
            removeReportersNotIn(sys_mode);

            AppStateReported("Self", AppReportType::INIT_DONE);
        }
        _sys_mode = sys_mode;
        if (_sys_mode == ecu::SysModeType::On) {
            _condition_met_helper->Meet(AppStateCollectionCondition::SYS_MODE_IS_ON);
        }
    };

    _event_loop.PostTask(task);
}

void AppStateCollector::removeReportersNotIn(ecu::SysModeType sys_mode)
{
    const auto iter = g_reportCaseMap.find(sys_mode);
    if (iter == g_reportCaseMap.end()) {
        LOG_WARN << ecu::SysModeType_Enum_To_String(sys_mode) << " has no reporter list";
        return;
    }

    const uint32_t mask = iter->second;

    for (auto report_list_iter = _app_not_report_list.begin(); report_list_iter != _app_not_report_list.end(); ) {
        const AppName app_name = *report_list_iter;
        // self is virtual app defined by lcm self
        if (app_name == AppName::SELF) {
            ++report_list_iter;
            continue;
        }

        const auto available_iter = g_appAvailableSocModesMap.find(app_name);

        // invalid reporter in list, not possible in real case
        if (available_iter == g_appAvailableSocModesMap.end()) {
            report_list_iter = _app_not_report_list.erase(report_list_iter);
            continue;
        }

        const uint32_t available_sys_modes = available_iter->second;

        // not in current sys mode, remove it from list
        if ((mask & available_sys_modes) == 0) {
            report_list_iter = _app_not_report_list.erase(report_list_iter);
            continue;
        }

        ++report_list_iter;
    }
}

void AppStateCollector::PowerStateNotify(pm::StateNotifyType state_notify_type)
{
    const auto task = [this, state_notify_type] () -> void
    {
        if (state_notify_type == pm::StateNotifyType::APP_SHUTDOWN_START) {
            if (_collection_state == CollectionState::DEINIT_DONE_START) {
                LOG_ERROR << "deinit phase already started, pls check";
                return;
            }
            LOG_INFO << CollectionState_Enum_To_String(_collection_state) << " -> DEINIT_DONE_START";
            _collection_state = CollectionState::DEINIT_DONE_START;
            buildReportList();
            AppStateReported("Self", AppReportType::DEINIT_DONE);

            _broadcaster.Broadcast(ara::sm::AppMStateType::APPM_DEINIT_PREPARE);
        } else if (state_notify_type == pm::StateNotifyType::APP_SHUTDOWN_TIMEOUT) {
            if (_collection_state != CollectionState::DEINIT_DONE_START) {
                LOG_ERROR << "expect state: DEINIT_DONE_START, but actual: " 
                    << CollectionState_Enum_To_String(_collection_state) << ", pls check";
                // continue to handle remaining things from any state
            }
            LOG_ERROR << CollectionState_Enum_To_String(_collection_state) << " -> DEINIT_DONE_END(timeout)";
            _collection_state = CollectionState::DEINIT_DONE_END;
            printNonReportClient();
            _app_not_report_list.clear();
        } else {
        }
    };
    _event_loop.PostTask(task);
}

void AppStateCollector::AswLaunchResult(bool is_ready_launch)
{
    LOG_DEBUG;
    std::ignore = is_ready_launch;

    const auto task = [this] () -> void
    {
        // if still in init_done collection process, then enable the timer
        if (_collection_state == CollectionState::INIT_DONE) {
            _condition_met_helper->Meet(AppStateCollectionCondition::ASW_LAUNCH_DECISION_MADE);
        } else {
            _condition_met_helper->SetFailed();
        }
    };
    _event_loop.PostTask(task);
}

void AppStateCollector::ConditionSatifiedNotify() const
{
    LOG_INFO << "timer enabled, begin to collect asw app report: " << CollectionState_Enum_To_String(_collection_state);
    if (_collection_state == CollectionState::INIT_DONE) {
        std::ignore = _init_done_collect_timer->Enable();
    }
}

void AppStateCollector::printNonReportClient()
{
    LOG_INFO << "current sys mode: " << ecu::SysModeType_Enum_To_String(_sys_mode);
    for (auto& app_name : _app_not_report_list) {
        LOG_INFO << "App: " << "["<< AppName_Enum_To_String(app_name) <<"]" << " not report state after timeout!";
    }
}

void AppStateCollector::AppStateReported(const std::string &client_name, AppReportType type)
{
    const auto iter = g_appName2EnumMap.find(client_name);
    if (iter == g_appName2EnumMap.end()) {
        LOG_ERROR << client_name << " unknow";
        return;
    }

    const AppName enum_app_name = iter->second;
    const auto task = [this, enum_app_name, type] () -> void
    {
        bool valid{false};
        if ((_collection_state == CollectionState::INIT_DONE
           && type == AppReportType::INIT_DONE)) {
            valid = true;
        }

        if ((_collection_state == CollectionState::DEINIT_DONE_START
           && type == AppReportType::DEINIT_DONE)) {
            valid = true;
        }

        if (not valid) {
            LOG_ERROR << "current collection state: " << CollectionState_Enum_To_String(_collection_state)
                << ", current report type: " << static_cast<int32_t>(type) << ", which is error composition, pls check";

            return;
        }

        const auto iter = std::find(_app_not_report_list.begin(), _app_not_report_list.end(), enum_app_name);
        if (iter != _app_not_report_list.end()) {
            std::ignore = _app_not_report_list.erase(iter);
        }

        if (not _app_not_report_list.empty()) {
            return;
        }

        // collection process finished

        if (type == AppReportType::INIT_DONE) {
            LOG_INFO << "INIT_DONE -> INIT_DONE_COLLECTION_OK";
            _collection_state = CollectionState::INIT_DONE_COLLECTION_OK;
            std::ignore = _init_done_collect_timer->Disable();
            _init_done_notifier.AppInitPhaseFinished(_sys_mode);

        } else {
            LOG_INFO << "DEINIT_DONE_START -> DEINIT_DONE_END";
            _collection_state = CollectionState::DEINIT_DONE_END;
            _app_shutdown_state_receiver.AppShutdownPhaseFinished();
        }
    };
    _event_loop.PostTask(task);
}

}  // namespace launch
}  // namespace stm

