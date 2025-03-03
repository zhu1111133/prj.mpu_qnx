#include <algorithm>

#include <cstring>
#include <list>
#include "lr/Launcher.hpp"

#include "log/Log.hpp"

#include "utils/AppInstStatus.hpp"
#include "utils/Time.hpp"

#include "apl/IPidTracer.hpp"
#include "IShutdownSender.hpp"

namespace prd
{
namespace lr
{

Launcher::Launcher(
    const std::string &name,
    IAppInstanceLauncher &app_launcher,
    node_parser::PrdCfgUtils &cfg_utils,
    sh::IShutdownSender &shutdown_sender,
    uint64_t crash_time_span) 
    : ILauncher()
    , IAppInstanceLauncherNotificator()
    , crash_time_span_(crash_time_span)
    , cfg_utils_(cfg_utils)
    , app_launcher_(app_launcher)
    , current_state_(LauncherState::OFF)
    , transition_sub_state_(TransitionSubState::NOT_IN_TRANSITION)
    , launch_worker_(name.c_str())
    , shutdown_sender_{shutdown_sender}
{
    auto& nodes = cfg_utils_.get_nodes();
    // initialize restart attempts
    for (auto& node : nodes) {    
        int32_t restarts_left = 0;
        const auto ignored = cfg_utils_.get_number_of_restart_attempts(node.app_id, restarts_left);
        static_cast<void>(ignored);
        ++restarts_left;
        restart_details_[node.app_id].restarts_left = restarts_left;
    }
}

Launcher::~Launcher() noexcept
{
    const uint32_t unused = 0;
    static_cast<void>(unused);
}

bool Launcher::start()
{
    const auto ignored = launch_worker_.start();
    static_cast<void>(ignored);
    return true;
}

bool Launcher::join()
{
    const auto ignored = launch_worker_.join();
    static_cast<void>(ignored);
    return true;
}

bool Launcher::cancel()
{
    launch_worker_.exit(1);
    return true;
}

void Launcher::start_transition()
{
    auto action = [this] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {     
        AppInstIds app_ids;
        cfg_utils_.get_list_of_to_be_start_appids(app_ids);
        set_state_internal({}, app_ids);
    };

    post_task(action);      
}

void Launcher::cancel_pending_apps(const AppInstIds &extra_appids)
{
    auto action = [this, extra_appids] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {
        in_shutdown_ = true;
        PRD_Log(Severity::INFO,"Launcher::cancel_pending_apps list:");
        AppInstIds old_appids;
        for (auto& expected_start : expected_start_appids_) {
            const AppInstId app_id = expected_start.app_id;
            if (AppInstId::INVALID == app_id) {
                continue; /*PRQA S 2880 ++ #RB_DEVIATION_PJ-W3_qacpp_2880*/
            }
            PRD_AppLog(Severity::INFO, app_id, "start - trans:%d", expected_start.transmitted);

            // if timeout, stop apps which are still pending
            // maybe happen when it's a to be reported app
            if (expected_start.transmitted) {
                old_appids.push_back(app_id);
            } else {
                // invalid the start operation which is still pending
                expected_start.app_id = AppInstId::INVALID;
            }
        }
        fulfill_invalid_start_actions();
        for (auto& extra_appid : extra_appids) {
            const auto iter = std::find(old_appids.begin(), old_appids.end(), extra_appid);
            if (iter == old_appids.end()) {
                old_appids.push_back(extra_appid);
            }
        }
        set_state_internal(old_appids, {});
    };

    post_task(action);
}

void Launcher::set_app_running_state_receiver(apl::IPidTracer *tracer)
{
    tracer_ = tracer;
}

void Launcher::restart_apps(AppInstId app_id)
{
    auto action = [this, app_id] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 2755 ++ #RB_DEVIATION_PJ-W3_qacpp_2755*/
    {
        if (in_shutdown_ == true) {
            PRD_AppLog(Severity::ERROR, app_id, "restart_apps - crashed in shutdown phase, ignored");
            return;
        }

        const auto index = static_cast<uint32_t>(app_id);
        if (index >= restart_details_.size()) {
            return;
        }

        decrease_available_restarts(app_id);
        if (not restart_is_available(app_id)) {
            PRD_AppLog(Severity::ERROR, app_id, "no restart times left");

            // crashed when in restart process, give it chance to continue
            if (is_in_expected_start_actions(app_id)) {
                PRD_AppLog(Severity::ERROR, app_id, "restart_apps - crashed before restart, continue to startup");
                return;
            }

            if (tracer_ != nullptr) { 
                tracer_->set_terminated(app_id);
            }
            app_launcher_.truly_terminate_with_error(app_id);            
        } else {
            AppInstIds alive_session_appids;

            // app already dead case: if attempts exhausted, means that app_id was ever run and is already terminated
            // which will be also filtered out
            // App never run case: A->B, and B crashed, then A is not ever in running
            // which also should be filtered out        
            collect_session_resovlers_recursively(app_id, alive_session_appids);

            for (auto& alive_session_appid : alive_session_appids) {
                PRD_AppLog(Severity::INFO, alive_session_appid, "in alive session");
            }

            AppInstIds new_appids{app_id};
            const auto ignored = new_appids.insert(new_appids.end(), alive_session_appids.begin(), alive_session_appids.end());
            static_cast<void>(ignored);

            set_state_internal(alive_session_appids, new_appids);
        }
    };

    post_task(action);
}

void Launcher::remove_from_launcher(AppInstId app_id)
{
    auto action = [this, app_id] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {    
        const auto index = static_cast<uint32_t>(app_id);
        if (index >= restart_details_.size()) {
            return;
        }

        // crashed when in restart process, give it chance to continue
        if (is_in_expected_start_actions(app_id)) {
            PRD_AppLog(Severity::ERROR, app_id, "remove_from_launcher - crashed before restart, continue to startup");
            return;
        }

        eliminate_available_restarts(app_id);          
    };

    post_task(action);
}

void Launcher::set_state_internal(
    const AppInstIds &old_appids,
    const AppInstIds &new_appids)
{
    PRD_Log(Severity::INFO,"Launcher::set_state_internal(), current_state_:%d", current_state_);

    // start a new launch
    // if started, update with the new app ids
    if (current_state_ == LauncherState::OFF) {
        current_state_ = LauncherState::IN_TRANSITION;
    } else if (current_state_ == LauncherState::IN_TRANSITION) {

    } else {
        PRD_Log(Severity::ERROR,"Launcher::set_state_internal() - in ERROR/unknown state");
        return;
    }

    PRD_Log(Severity::INFO,"TransitionSubState reset to STOP_APPIDS from %d", static_cast<int32_t>(transition_sub_state_));
    transition_sub_state_ = TransitionSubState::STOP_APPIDS;
    build_app_actions(old_appids, new_appids);
    const auto ignored = process_state_transtition();
    static_cast<void>(ignored);
}

void Launcher::app_status_changed(AppInstId app_id, AppInstStatus app_status)
{
    auto action = [this, app_id, app_status] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {
        // PRD_Log(Severity::INFO,"Launcher::app_status_changed(app=%d, status=%d)", static_cast<int32_t>(app_id), static_cast<int32_t>(app_status));

        if (true!= handle_app_status_change(app_id, app_status)) {
            PRD_Log(Severity::ERROR, "Launcher::app_status_changed() - handle_app_status_change failed");
        }
    };

    post_task(action);
}

bool Launcher::handle_app_status_change(AppInstId app_id, AppInstStatus app_status)
{
    bool rv = false;

    if (LauncherState::IN_TRANSITION != current_state_) {
        PRD_AppLog(Severity::WARN, app_id, "Launcher::handle_app_status_change - Not in transition --> Ignore");
        return true;
    }

    switch (app_status)
    {
    case AppInstStatus::RUNNING:
    {
        // INFO: check if it is an "old" running report
        // if app_id is in expected_stop_appids_ which means that the stop request is 
        // sent, at the same time, running state is back
        // if it is only a stop operation, then it won't be found in expected_start_appids_, although 
        // it's an exception.
        // but if it is a restart operation, then the "old" running will be taken as the new one, after stop
        // finished, the app_id won't have any change to start as it is already flaged as fulfilled.
        const auto count = std::count_if(expected_stop_appids_.begin(), expected_stop_appids_.end(), 
            [app_id] (AppLaunchState state) -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
            {
                return state.app_id == app_id;
            });

        if (count > 0) {
            PRD_AppLog(Severity::ERROR, app_id, "old running report received, ignored");
            rv = false;
            break;
        } else {
            fulfill_expected_action(app_id, expected_start_appids_);
            if (tracer_ != nullptr) {
                tracer_->set_running(app_id);
            }
            rv = true;            
        }
    }
    break;

    case AppInstStatus::TERMINATED:
    {
        const bool flagged_for_restart = is_flagged_for_restart(app_id);
        const bool restart_available = restart_is_available(app_id);

        if (flagged_for_restart && restart_available) {
            app_launcher_.start_app(app_id);
            rv = true;
        } else {
            fulfill_expected_action(app_id, expected_stop_appids_);

            if (tracer_ != nullptr) { 
                tracer_->set_terminated(app_id);
            }
            rv = true;
        }
    }
    break;
    case AppInstStatus::ERROR:
    {
        decrease_available_restarts(app_id);
        if (restart_is_available(app_id)) {
            int32_t restarts_left = 0;
            const auto ignored = get_app_restarts_left(app_id, restarts_left);
            static_cast<void>(ignored);
            
            PRD_Log(Severity::WARN, "Launcher::handle_app_status_change() - Restarts available %d", restarts_left);

            flag_for_restart(app_id);
            app_launcher_.stop_app(app_id);
            rv = true;
        } else {
            for (auto& expected_start : expected_start_appids_) {
                if (app_id == expected_start.app_id) {
                    expected_start.app_id = AppInstId::INVALID;
                    PRD_Log(Severity::WARN, "Launcher::handle_app_status_change() - app is now in error state");
                    app_launcher_.truly_terminate_with_error(app_id);
                    app_launcher_.stop_app(app_id);
                    // treat as OK
                    rv = true;
                    break;
                }
            }
            fulfill_expected_action(app_id, expected_start_appids_);
        }
    }
    break;

    case AppInstStatus::CANCELLED:
    {
        PRD_AppLog(Severity::INFO, app_id, "CANCELLED");

        fulfill_expected_action(app_id, expected_start_appids_);
        eliminate_available_restarts(app_id);
        // dependency not fulfilled, no more opportunity to run, set state to terminated
        if (tracer_ != nullptr) { 
            tracer_->set_terminated(app_id);
        }        
        rv = true;
    }
    break;

    default:
    {
        PRD_Log(Severity::WARN, "Launcher::handle_app_status_change() - Unknown AppInstStatus");
        rv = false;
    }
    break;
    }


    if (true != rv) {
        // Got a state change notification, but can't identify where it belongs to. Or it has a strange state.
        PRD_Log(Severity::WARN, "Launcher::handle_app_status_change() - Could not fulfill expected action");
    } else {
        rv = process_state_transtition();
        if (true != rv) {
            PRD_Log(Severity::WARN, "Launcher::handle_app_status_change() - process_state_transtition failed");
        }
    }
    return rv;
}

bool Launcher::is_flagged_for_restart(AppInstId app_id)
{
    const auto iter = restart_details_.find(app_id);
    if (iter == restart_details_.end()) {
        return false;
    }

    return iter->second.will_restart;
}

void Launcher::unflag_for_restart(AppInstId app_id)
{
    const auto iter = restart_details_.find(app_id);
    if (iter == restart_details_.end()) {
        return;
    }

    iter->second.will_restart = false;
}

void Launcher::flag_for_restart(AppInstId app_id)
{
    const auto iter = restart_details_.find(app_id);
    if (iter == restart_details_.end()) {
        return;
    }

    if (restart_is_available(app_id)) {
        iter->second.will_restart = true;
    }
}

void Launcher::decrease_available_restarts(AppInstId app_id)
{
    const auto iter = restart_details_.find(app_id);
    if (iter == restart_details_.end()) {
        return;
    }

    if (iter->second.restarts_left <= 0) {
        return;
    }

    --iter->second.restarts_left;
    reset_restart_attempts_if_timespan_exceeds_threshold(app_id);
}

void Launcher::eliminate_available_restarts(AppInstId app_id)
{
    const auto iter = restart_details_.find(app_id);
    if (iter == restart_details_.end()) {
        return;
    }

    iter->second.restarts_left = 0;
}

bool Launcher::restart_is_available(AppInstId app_id)
{
    int32_t restarts_left;
    const bool status = get_app_restarts_left(app_id, restarts_left);
    if (status != true) {
        return false;
    }
    return restarts_left > 0;
}

bool Launcher::get_app_restarts_left(AppInstId app_id, int32_t &restarts_left)
{
    const auto iter = restart_details_.find(app_id);
    if (iter == restart_details_.end()) {
        return false;
    }

    restarts_left = iter->second.restarts_left;
    return true;
}

void Launcher::finish_transition_if_possible()
{
    // transition is finished
    if (expected_start_appids_.empty() && expected_stop_appids_.empty()) {
        transition_sub_state_ = TransitionSubState::NOT_IN_TRANSITION;
        current_state_ = LauncherState::OFF;
        PRD_Log(Severity::INFO, "TransitionSubState changed to NOT_IN_TRANSITION");

        if (in_shutdown_ == true) {
            PRD_Log(Severity::ERROR, "finish_transition_if_possible - launch completion in shutdown phase");
            shutdown_sender_.wakeup_launch_completion();
        }
    }
}

bool Launcher::process_state_transtition()
{
    bool rv = true;
    bool abort_loop = false;

    while ((false == abort_loop) && (true == rv)) {
        switch (transition_sub_state_)
        {
        case TransitionSubState::STOP_APPIDS:
            for (auto& expected_action : expected_stop_appids_) {
                if (false == expected_action.transmitted) {
                    app_launcher_.stop_app(expected_action.app_id);
                    expected_action.transmitted = true;
                }
            }
            transition_sub_state_ = TransitionSubState::WAIT_STOP_APPIDS;
            PRD_Log(Severity::INFO, "TransitionSubState changed to WAIT_STOP_APPIDS");
            break;
        case TransitionSubState::START_APPIDS:
            for (auto& expected_action : expected_start_appids_) {
                if (false == expected_action.transmitted) {
                    app_launcher_.start_app(expected_action.app_id);
                    expected_action.transmitted = true;
                }
            }
            transition_sub_state_ = TransitionSubState::WAIT_START_APPIDS;
            PRD_Log(Severity::INFO,"TransitionSubState changed to WAIT_START_APPIDS");
            break;
        case TransitionSubState::WAIT_STOP_APPIDS:
            if (not expected_stop_appids_.empty()) {
                // waiting
                abort_loop = true;
            } else {
                transition_sub_state_ = TransitionSubState::START_APPIDS;
                PRD_Log(Severity::INFO,"TransitionSubState changed to START_APPIDS");
            }
            break;
        case TransitionSubState::WAIT_START_APPIDS:
            if (not expected_start_appids_.empty()) {
                // waiting
            } else {
                finish_transition_if_possible();
            }
            abort_loop = true;
            break;
        case TransitionSubState::NOT_IN_TRANSITION:
        default:
            PRD_Log(Severity::WARN, "Launcher::process_state_transtition() - Called while not IN_TRANSITION");
            rv = false;
            break;
        }
    }

    return rv;
}

void Launcher::build_app_actions(const AppInstIds &old_appids, const AppInstIds &new_appids)
{
    // INFO: first build stop to erase any "old" start action,
    // then if need restart, re-configure it in build start action
    build_stop_app_actions(old_appids);
    
    fulfill_invalid_start_actions();

    build_start_app_actions(new_appids);
}

void Launcher::build_stop_app_actions(const AppInstIds &old_appids)
{
    for (const auto app_id : old_appids) {
        if (app_id == AppInstId::INVALID) { /*PRQA S 2880 ++ #RB_DEVIATION_PJ-W3_qacpp_2880*/
            continue;
        }
        add_expected_stop_actions(app_id);
    }
}

void Launcher::build_start_app_actions(const AppInstIds &new_appids)
{
    for (const auto app_id : new_appids) {
        if (app_id == AppInstId::INVALID) { /*PRQA S 2880 ++ #RB_DEVIATION_PJ-W3_qacpp_2880*/
            continue;
        }        
        add_expected_start_actions(app_id);
    }
}

bool Launcher::is_in_expected_start_actions(AppInstId app_id) const
{
    const auto iter = std::find_if(expected_start_appids_.begin(), expected_start_appids_.end(), [app_id] (AppLaunchState state) -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        {
            return state.app_id == app_id;
        });
    if (iter == expected_start_appids_.end()) {
        return false;
    } else {
        return true;
    }
}

void Launcher::add_expected_start_actions(AppInstId app_id)
{
    const auto iter = std::find_if(expected_start_appids_.begin(), expected_start_appids_.end(), [app_id] (AppLaunchState state) -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        {
            return state.app_id == app_id;
        });
    if (iter == expected_start_appids_.end()) {
        expected_start_appids_.push_back({app_id, false});
    } else {
        PRD_AppLog(Severity::ERROR, app_id,
            "add_expected_start_actions already in start list, check why it is not a restart operation");
    }
}

void Launcher::add_expected_stop_actions(AppInstId app_id)
{
    // invalid app_id in start operation if exist
    // maybe called in expected_start_appids_ foreach loop, erase() is forbidden
    auto iter = std::find_if(expected_start_appids_.begin(), expected_start_appids_.end(), [app_id] (AppLaunchState state) -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        {
            return state.app_id == app_id;
        });    
    if (iter != expected_start_appids_.end()) {
        iter->app_id = AppInstId::INVALID;
    }

    iter = std::find_if(expected_stop_appids_.begin(), expected_stop_appids_.end(), [app_id] (AppLaunchState state) -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        {
            return state.app_id == app_id;
        });    
    if (iter == expected_stop_appids_.end()) {
        expected_stop_appids_.push_back({app_id, false});
    } else {
        PRD_AppLog(Severity::ERROR, app_id, "add_expected_stop_actions already in stop list");
    }
}

// static
void Launcher::fulfill_expected_action(AppInstId app_id, AppLaunchStateList &expected_actions)
{
    const auto iter = std::find_if(expected_actions.begin(), expected_actions.end(), [app_id] (AppLaunchState state) -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        {
            return state.app_id == app_id;
        });
    if (iter != expected_actions.end()) {
        const auto ignored = expected_actions.erase(iter); /*PRQA S 4297 ++ #RB_DEVIATION_PJ-W3_qacpp_4297*/
        static_cast<void>(ignored);
    }
}

void Launcher::fulfill_invalid_start_actions()
{
    for (auto iter = expected_start_appids_.begin(); iter != expected_start_appids_.end(); ++iter) { /*PRQA S 4297 ++ #RB_DEVIATION_PJ-W3_qacpp_4297*/
        if (iter->app_id == AppInstId::INVALID) { /*PRQA S 2880 ++ #RB_DEVIATION_PJ-W3_qacpp_2880*/
            iter = expected_start_appids_.erase(iter);
            --iter;
        }
    }
}

void Launcher::collect_session_resovlers_recursively(AppInstId root, AppInstIds &app_ids)
{
    PRD_Log(Severity::INFO, "collect_session_resovlers_recursively root:%d", root);
    std::list<AppInstId> remaining{root};
    
    while (!remaining.empty()) { /*PRQA S 2976 ++ #RB_DEVIATION_PJ-W3_qacpp_2976*/
        const AppInstId app_id = remaining.front();
        remaining.pop_front();
        
        const auto index = static_cast<uint32_t>(app_id);
        // check that out of bounds access
        if (index >= cfg_utils_.size()) {
            return;
        }

        node_parser::ResolverWithAppIds resolvers;
        auto& nodes = cfg_utils_.get_nodes();
        for (auto& resolver : nodes[index].session_resolvers) {
            resolvers.emplace_back(resolver.app_id_, resolver.type_);
        }

        for (auto& resolver : resolvers) {
            const auto iter = std::find_if(app_ids.begin(), app_ids.end(), [resolver](AppInstId app_id) -> bool { return app_id == resolver.app_id_; });
            if (iter != app_ids.end()) {
                continue;
            }

            // if already dead, then ignore the sub-chain from here
            if (restart_details_[resolver.app_id_].restarts_left <= 0) {
                PRD_AppLog(Severity::WARN, resolver.app_id_, "collect_resovlers_recursively has no attempts");
                continue;
            }

            // only record the new one
            app_ids.push_back(resolver.app_id_);

            remaining.push_back(resolver.app_id_);
        }
    }
}

void Launcher::reset_restart_attempts_if_timespan_exceeds_threshold(AppInstId app_id)
{
    utils::Time time_now;
    if (time_now.now() != true) {
        return;
    }

    const auto index = static_cast<uint32_t>(app_id);
    if (index >= restart_details_.size()) {
        return;
    }
    
    if (crash_app_infos_.count(app_id) == 0 || crash_app_infos_[app_id].in_use == false) {
        // initial attempts
        const int32_t restarts_left = restart_details_[app_id].restarts_left + 1;
        crash_app_infos_[app_id].attempts = restarts_left;
        crash_app_infos_[app_id].time_ms = time_now.get_ms();
        crash_app_infos_[app_id].in_use = true;
        PRD_AppLog(Severity::INFO, app_id, "add crashAppInfo, time_now:%lu", time_now.get_ms());
    } else {
        if (restart_details_[app_id].restarts_left != 0) {
            return;
        }

        crash_app_infos_[app_id].in_use = false;

        const bool is_timeout = time_now.get_ms() - crash_app_infos_[app_id].time_ms > crash_time_span_;
        // reset attempts if timespan exceeds setting value
        if (is_timeout) {
            restart_details_[app_id].restarts_left = crash_app_infos_[app_id].attempts;
            PRD_AppLog(Severity::ERROR, app_id, "reset the number of process restarts, attempts:%d, time_now:%lu",
                crash_app_infos_[app_id].attempts, time_now.get_ms());
        } else {
            PRD_AppLog(Severity::ERROR, app_id, "reset the number of process restarts failed as crashed too frequently");     
        }
    }
}

void Launcher::post_task(std::function<void()> &&task)
{
    const auto ignored = launch_worker_.sendAsync(new GenericJob(std::move(task)));
    static_cast<void>(ignored);
}

} /* namespace lr */
} /* namespace prd */
