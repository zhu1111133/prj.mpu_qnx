#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <algorithm>

#include <chrono>
#include <thread>
#include <cstring>
#include <memory>
#include <array>

#include "ILcmSocReset.hpp"

#include "sm/PidTracer.hpp"

#include "log/Log.hpp"
#include "get_pid/get_process_id.hpp"

#include "apl/ISelfAppStateManager.hpp"
#include "apl/IAppCrashedSetter.hpp"
#include "lr/ILauncher.hpp"

#include <sys/stat.h>

namespace prd
{
namespace sm
{

// monitor process states periodically
class CheckProcessStatesTimer : public CMethodLoopTimer<PidTracer>
{
public:
    typedef void (PidTracer::*M)(CMethodLoopTimer<PidTracer> *timer);
    CheckProcessStatesTimer(PidTracer *monitor, M method)
    : CMethodLoopTimer<PidTracer>(500, true, monitor, method)
    {

    }

    ~CheckProcessStatesTimer() override = default;

    CheckProcessStatesTimer(CheckProcessStatesTimer&) = delete;
    CheckProcessStatesTimer& operator=(const CheckProcessStatesTimer&) = delete;    
};



PidTracer::PidTracer(
    node_parser::PrdCfgUtils &cfg_utils,
    ILauncher &launcher,
    prd::ISelfTerminatedHandler &handler,
    CBaseWorker& worker,
    ISelfAppStateManager &self_app_state_mgr,
    fds::IProcessFd &iprocfd)
    : IPidCollectProgressor()
    , IPidCollectNotificator()
    , cfg_utils_(cfg_utils)
    , launcher_(launcher)
    , exm_container_{}
    , self_container_{}
    , app_crashed_notificator_(*this)
    , handler_(handler)
    , worker_(worker)
    , crashed_processes_{}
    , self_app_state_mgr_(self_app_state_mgr)
    , file_op_helper_{}
    , collector_(file_op_helper_, cfg_utils, *this, *this, iprocfd)
    , iprocfd_(iprocfd)
{

}

void PidTracer::set_iresetsoc(lcm::ILcmSocReset *soc_reset)
{
    soc_reset_ = soc_reset;
}

// static
bool PidTracer::is_ready_to_be_monitored(prd::ResetLevel reset_level, bool oneshot)
{
    if (oneshot) {
        return false;
    }

    if (reset_level == prd::ResetLevel::NO_RST) {
        return false;
    }

    return true;
}

void PidTracer::init()
{
    auto& nodes = cfg_utils_.get_nodes();

    for (auto& node : nodes) {
        const AppInstId app_id = node.app_id;

        // INFO: if reset-level is set, then initialize state to getting-pid
        // 1. system startup phase, getting-pid will be set to running if OK
        // 2. exm restart phase, getting-pid will be used to trigger the search of /proc
        if (node.launched_by == prd::LaunchedBy::EM
            && is_ready_to_be_monitored(node.reset_level, node.oneshot)) {
            ExmComponent *component =
                create<ExmComponent>(
                    node.component,
                    app_id,
                    Component::State::GETTING_PID,
                    node.reset_level,
                    node.monitor_timeout,
                    node.monitor_timeout_action);
            component->crashed_flag_ = false;
            exm_container_.push_back(component);
        } else if (node.launched_by == prd::LaunchedBy::Others
            && is_ready_to_be_monitored(node.reset_level, node.oneshot)) {
            SelfComponent *component =
                create<SelfComponent>(
                    node.component,
                    app_id,
                    Component::State::GETTING_PID,
                    node.reset_level,
                    node.monitor_timeout,
                    node.monitor_timeout_action);

            self_container_.push_back(component);
        } else {

        }

    }

    timer_.reset(new CheckProcessStatesTimer(this, &PidTracer::do_check_process_states));
    const auto ignored = timer_->attach(&worker_, false);
    static_cast<void>(ignored);
}

void PidTracer::post_task(std::function<void()> &&task)
{
    const auto ignored = worker_.sendAsync(new GenericJob(std::move(task)));
    static_cast<void>(ignored);
}

void PidTracer::start_monitoring()
{
    PRD_Log(Severity::INFO, "PidTracer::start_monitoring");

    auto action = [this] () { do_start_monitoring(); }; /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    post_task(action);    
}

void PidTracer::stop_monitoring()
{
    PRD_Log(Severity::INFO, "PidTracer::stop_monitoring");

    auto action = [this] () { do_stop_monitoring(); }; /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    post_task(action);    
}

void PidTracer::suspend_monitoring()
{
    if(timer_) {
        const auto ignored = timer_->disable();
        static_cast<void>(ignored);
    }
    
    collector_.suspend();
}

void PidTracer::resume_monitoring()
{
    if (power_mode_ != StatePowerMode::RESUMED) {
        PRD_Log(Severity::WARN, "PidTracer resume_monitoring failed, power mode not in RESUMED: %d", power_mode_);
        return;
    }
    
    if(timer_) {
        const auto ignored = timer_->enable();
        static_cast<void>(ignored);
    }

    collector_.resume();
}

void PidTracer::set_notifier(IAppCrashedSetter &app_crashed_setter)
{
    PRD_Log(Severity::INFO, "PidTracer::set_notifier");

    // set all monitored processes with default notifier to 
    // monitor/handle the termination of the process.

    for (auto& component : exm_container_) {
        const auto ignored = app_crashed_setter.set_app_crashed_notificator(component->app_id(), &app_crashed_notificator_);
        static_cast<void>(ignored);
    }
    for (auto& component : self_container_) {      
        const auto ignored = app_crashed_setter.set_app_crashed_notificator(component->app_id(), &app_crashed_notificator_);
        static_cast<void>(ignored);
    }
}

bool PidTracer::is_in_any_container(AppInstId app_id)
{
    {
        const auto iter = std::find_if(exm_container_.begin(), exm_container_.end(),
            [this, app_id] (const ExmComponent *component) -> bool { return component->app_id() == app_id; }); /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        
        if (iter != exm_container_.end()) {
            return true;
        }
    }

    {
        const auto iter = std::find_if(self_container_.begin(), self_container_.end(),
            [this, app_id] (const SelfComponent *component) -> bool { return component->app_id() == app_id; }); /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        
        if (iter != self_container_.end()) {
            return true;
        }
    }

    return false;
}

// static
bool PidTracer::is_session_node(const node_parser::Node &node)
{
    for (auto& depencies : node.dependencies) {
        if (depencies.state_ == Dependency::State::SESSION) {
            return true;
        }
    }
    return false;
}

void PidTracer::monitor_potential_processes()
{
    auto& nodes = cfg_utils_.get_nodes();
    for (auto& node : nodes) {
        // is a session node but not configured to be monitored by user, should also be added to
        // the individual monitor list 
        if (is_session_node(node) && (node.reset_level == prd::ResetLevel::NO_RST)) {
            PRD_Log(Severity::INFO, "monitor_potential_processes app_id:%u", node.app_id);
            // app is self-terminated
            if (node.oneshot) {
                PRD_Log(Severity::ERROR, "check why session node is oneshot:%d?", node.app_id);
                continue;
            }

            // already put in container
            if (is_in_any_container(node.app_id)) {
                PRD_Log(Severity::ERROR, "check why potential node already in monitor list:%d?", node.app_id);
                continue;
            }

            if (node.launched_by == prd::LaunchedBy::EM) {
                ExmComponent *component =
                    create<ExmComponent>(
                        node.component,
                        node.app_id,
                        Component::State::GETTING_PID,
                        node.reset_level,
                        node.monitor_timeout,
                        node.monitor_timeout_action);
                component->crashed_flag_ = false;        
                exm_container_.push_back(component);                            
            } else {
                SelfComponent *component =
                    create<SelfComponent>(
                        node.component,
                        node.app_id,
                        Component::State::GETTING_PID,
                        node.reset_level,
                        node.monitor_timeout,
                        node.monitor_timeout_action);
                self_container_.push_back(component);
            }
            PRD_Log(Severity::WARN, "PotentialProcesses process(%s) in chain", node.component.c_str());
        }
    }
}

void PidTracer::print_self_nodes()
{
    PRD_Log(Severity::WARN, "Processes self monitored[Done]:");

    for (auto& component : self_container_) {
        if (component->level() != prd::ResetLevel::NO_RST) {
            PRD_Log(Severity::INFO, "%-30s[%02d] - [%d]",
                component->name().c_str(),
                component->app_id(),
                component->pid());
        }
    }

    // with tail * means that it's monitored because that in the process restart chain
    for (auto& component : self_container_) {
        if (component->level() == prd::ResetLevel::NO_RST) {
            PRD_Log(Severity::INFO, "%-30s[%02d] - [%d]*",
                component->name().c_str(),
                component->app_id(),
                component->pid());
        }
    }     
}

void PidTracer::print_exm_nodes()
{
    PRD_Log(Severity::WARN, "Processes exm monitored[Done]:");

    for (auto& component : exm_container_) {
        if (component->level() != prd::ResetLevel::NO_RST) {
            PRD_Log(Severity::INFO, "%-30s[%02d] - [%s]",
                component->name().c_str(),
                component->app_id(),
                component->state_str().c_str());
        }
    }

    // with tail * means that it's monitored because that in the process restart chain
    for (auto& component : exm_container_) {
        if (component->level() == prd::ResetLevel::NO_RST) {
            PRD_Log(Severity::INFO, "%-30s[%02d] - [%s]*",
                component->name().c_str(),
                component->app_id(),
                component->state_str().c_str());
        }
    }
}

PidTracer::~PidTracer() noexcept
{
    const uint32_t unused = 0;
    static_cast<void>(unused);
}

bool PidTracer::set_state(AppInstId app_id, Component::State state)
{
    const auto iter = std::find_if(exm_container_.begin(), exm_container_.end(),
        [app_id](const Component *component) -> bool { return component->app_id() == app_id; }); /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    if (iter == exm_container_.end()) {
        PRD_Log(Severity::DEBUG, "Unmonitored - app_id:%u, state:%d", app_id, state);
        return true;
    }

    (*iter)->set_state(state);

    PRD_Log(Severity::INFO, "%-30s[%02d] - [%s]", 
        (*iter)->name().c_str(),
        (*iter)->app_id(),
        (*iter)->state_str().c_str());

    
    if (not exm_done_) {
        const auto iter = std::find_if(exm_container_.begin(), exm_container_.end(),
            [](const Component *component) -> bool { return component->state() == Component::State::GETTING_PID; }); /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        if (iter == exm_container_.end()) {
            exm_done_ = true;
            print_exm_nodes();
        }
    }

    return true;
}

bool PidTracer::do_set_running(AppInstId app_id)
{
    return set_state(app_id, Component::State::RUNNING);
}

bool PidTracer::do_set_terminated(AppInstId app_id)
{
    return set_state(app_id, Component::State::TERMINATED);
}

void PidTracer::add_crash_flag_for_self_nodes()
{
    for (auto& component : self_container_) {
        add_crash_flag_for_node(component->app_id());
    }
}

void PidTracer::add_crash_flag_for_node(AppInstId app_id)
{
    cfg_utils_.add_crash_flag(app_id);
}

void PidTracer::hand_over_exm_nodes()
{
    // transfer all the processes to self_container_ which implies that exmd crashed
    // and restart, no children processes by now
    for (auto iter = exm_container_.begin(); iter != exm_container_.end(); ++iter) { /*PRQA S 4297 ++ #RB_DEVIATION_PJ-W3_qacpp_4297*/
        if ((*iter)->state() == Component::State::GETTING_PID) {
            const auto self_iter = std::find_if(self_container_.begin(), self_container_.end(), 
                [iter](const Component *component) -> bool { return (*iter)->app_id() == component->app_id(); }); /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
            if (self_iter != self_container_.end()) {
                PRD_Log(Severity::ERROR, "hand_over_exm_nodes(), app_id:%u already in self container.", (*self_iter)->app_id());   
            } else {
                SelfComponent *component =
                    create<SelfComponent>(
                        (*iter)->name(),
                        (*iter)->app_id(),
                        (*iter)->state(),
                        (*iter)->level(),
                        (*iter)->monitor_timeout(),
                        (*iter)->monitor_timeout_action());
                self_container_.push_back(component);

                delete *iter;
                iter = exm_container_.erase(iter);
                
                --iter;
            }
        }
    }
    // as in monitor mode, not need to print exm node
    exm_done_ = true;
}

void PidTracer::collect_data(AppInstId app_id, pid_t pid)
{
    auto action = [this, app_id, pid] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {
        const auto iter = std::find_if(self_container_.begin(), self_container_.end(),
            [app_id] (const SelfComponent *component) -> bool { return component->app_id() == app_id; }); /*PRQA S 3722 ++ #RB_DEVIATION_PJ-W3_qacpp_3722*/

        if (iter == self_container_.end()) {
            PRD_Log(Severity::ERROR, "collect_data failed app_id:%d, pid:%d", app_id, pid);
            return;
        }
        const auto component = *iter;
        component->set_state(Component::State::RUNNING);
        component->set_pid(pid);

        self_app_state_mgr_.report_self_running(component->app_id(), component->pid());

        PRD_Log(Severity::INFO, "%-30s[%02d] - [%d]", 
            component->name().c_str(), 
            component->app_id(),
            component->pid());
    };
    post_task(action);
}

void PidTracer::first_collect_done()
{
    auto action = [this] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {    
        for (auto& component : self_container_) {
            if (component->state() == Component::State::GETTING_PID) {
                if (component->monitor_timeout() == prd::MonitorTimeout::COLLECT_ONCE) {
                    if (component->monitor_timeout_action() == prd::MonitorTimeoutAction::FOLLOW_RESET_LEVEL) {
                        pretend_crash_for_app(*component);
                        PRD_Log(Severity::ERROR, "first_collect_done sibling process:%s not found, do reset level action", component->name().c_str());
                    } else {
                        component->set_state(Component::State::NO_OPERATION);
                        PRD_Log(Severity::ERROR, "first_collect_done sibling process:%s not found, monitor failed", component->name().c_str());
                    }
                }
            }
        }
    };
    post_task(action);
}

void PidTracer::collect_done()
{
    auto action = [this] () 
    {    
        for (auto& component : self_container_) {
            if (component->state() == Component::State::GETTING_PID) {
                if (component->monitor_timeout() == prd::MonitorTimeout::MONITOR_PROCESS_DONE) {
                    if (component->monitor_timeout_action() == prd::MonitorTimeoutAction::FOLLOW_RESET_LEVEL) {
                        pretend_crash_for_app(*component);
                        PRD_Log(Severity::ERROR, "sibling process:%s not found, do reset level action", component->name().c_str());
                    } else {
                        component->set_state(Component::State::NO_OPERATION);
                        PRD_Log(Severity::ERROR, "sibling process:%s not found, monitor failed", component->name().c_str());
                    }
                }
            }
        }

        print_self_nodes();
    };
    post_task(action);
}

void PidTracer::pretend_crash_for_app(SelfComponent &component)
{
    // create the map between app_id and pid(even -1), or the crash-restart mechanism won't work
    // TODO: check why
    // self_app_state_mgr_.set_pid_2_execinfo(component.app_id(), component.pid());                
    component.set_state(Component::State::RUNNING);
}

bool PidTracer::do_check_pid_valid(const SelfComponent &component) 
{
    if (Component::State::NO_OPERATION == component.state()) {
        return false;
    } else if (already_transferred(component)) {
        PRD_Log(Severity::ERROR, "PidTracer::do_check_pid_valid - detect pid(-1) with STARTING, name:%s", component.name().c_str());
        return true;
    } else if (component.pid() <= 0) {
        if (Component::State::RUNNING == component.state()) {
            PRD_Log(Severity::ERROR, "PidTracer::do_check_pid_valid - detect pid(-1) with RUNNING");
        }
        return false;
    } else {
    }

    std::array<char, PROCESS_INFO_MAX_LENGTH> path{};
    {
        const auto ignored = snprintf(path.data(), path.size(), "/proc/%d/cmdline", component.pid()); /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
        static_cast<void>(ignored);
        path[PROCESS_INFO_MAX_LENGTH-1] = '\0';
    }


    auto ignored = iprocfd_.lock_fds();
    static_cast<void>(ignored);
    
    struct stat buffer;
    const bool valid = (stat(path.data(), &buffer) == 0);
    static_cast<void>(buffer);

    ignored = iprocfd_.unlock_fds();
    static_cast<void>(ignored);
    
    return valid; 
}

void PidTracer::do_start_monitoring()
{
    PRD_Log(Severity::INFO, "PidTracer::do_start_monitoring state:%d", crashed_handle_state_);

    CollectItems collect_items;
    for (auto& component : self_container_) {
        if (component->state() == Component::State::GETTING_PID) {
            bool once = false;
            // the item will be removed from collect list if not found when first time collect process done
            // 1. the action will be triggered by prd through monitor timeout action
            // 2. or no action at all which is also allowed
            if (component->monitor_timeout() == MonitorTimeout::COLLECT_ONCE) {
                once = true;
            }
            const CollectItem collect_item{component->app_id(), once};
            collect_items.push_back(collect_item);
        }
    }
    collector_.start(collect_items);

    resume_monitoring();

    crashed_handle_state_ = CrashedHandleState::READY;
    do_trigger_process_crashed_app();
}

void PidTracer::do_stop_monitoring()
{
    collector_.stop();
    if(timer_) {
        const auto ignored = timer_->attach(nullptr, false);
        static_cast<void>(ignored);
    }
}

void PidTracer::do_trigger_process_crashed_app()
{
    // total 4 scenarios:
    // 1. queue is empty and monitor not started
    // 2. queue is empty and monitor started 
    // 3. queue is not empty and monitor not started
    // 4. queue is not empty and monitor process started (true case)
    const bool result = not crashed_processes_.empty() && crashed_handle_state_ == CrashedHandleState::READY;

    PRD_Log(Severity::INFO, "PidTracer::do_trigger_process_crashed_app result:%d", result);

    if (result) {
        do_pick_next_crashed_apps();
    }
}

void PidTracer::do_pick_next_crashed_apps()
{
    PRD_Log(Severity::INFO, "PidTracer::do_pick_next_crashed_apps state:%d", crashed_handle_state_);

    if (crashed_handle_state_ != CrashedHandleState::READY) {
        return;
    }

    if (power_mode_ != StatePowerMode::RESUMED) {
        PRD_Log(Severity::WARN, "power mode not RESUMED: %d", power_mode_);
        return;
    }

    while (not crashed_processes_.empty()) {
        const AppInstId app_id = crashed_processes_.front();
        crashed_processes_.pop_front();
        const auto iter = std::find_if(exm_container_.begin(), exm_container_.end(), 
            [app_id](const Component *component) -> bool { return component->app_id() == app_id; }); /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/

        if (iter == exm_container_.end()) {
            PRD_Log(Severity::ERROR, "app_id:%u not in exm container", app_id);
            continue;
        }

        const auto component = *iter;
        PRD_AppLog(Severity::WARN, app_id, "restarting", component->app_id());

        if (ResetLevel::SERVICE_ONLY == component->level()) {
            component->do_service_restart(*this);
        } else {
            PRD_Log(Severity::ERROR, "NOT support yet for reset level:%d", component->level()); 
        }
    }
}

bool PidTracer::do_prehandle_crashed_process(AppInstId app_id)
{
    PRD_Log(Severity::INFO, "PidTracer::do_prehandle_crashed_process app_id:%u", app_id);

    bool handled = false;
    crashed_processes_.push_back(app_id);

    switch (crashed_handle_state_)
    {
    case CrashedHandleState::NOT_WORK:
        handled = true;
        break;
    case CrashedHandleState::READY:
        break;
    default:
        PRD_Log(Severity::ERROR, "PidTracer::do_prehandle_crashed_process,  un-reachable state");
        return true;
    }

    if (power_mode_ == StatePowerMode::SHUTING_DOWN) {
        PRD_Log(Severity::WARN, "SHUTING_DOWN phase - treat as handled");
        crashed_handle_state_ = CrashedHandleState::NOT_WORK;
        return true;
    } else if (power_mode_ == StatePowerMode::SUSPENDED) {
        PRD_Log(Severity::WARN, "SUSPENDED phase - treat as handled");
        return true;    
    } else {

    }

    return handled;
}

PidTracer::HandleResult PidTracer::do_handle_process_crashed(Component &component)
{
    HandleResult r = HandleResult::OK;

    switch (power_mode_)
    {
    case StatePowerMode::SHUTING_DOWN:
        // in shutdown process, no need to handle "restart app" / "reset soc" actions,
        // just set app to Terminated and wait for death         
        component.set_state(Component::State::TERMINATED);
        return HandleResult::OK;

    case StatePowerMode::SUSPENDED:
    {
        if (component.is_self()) {
            PRD_Log(Severity::ERROR, "when suspended, timer is not work, why received self component crash notification?"); 
            return HandleResult::ERROR;
        }
    }
    break;
    case StatePowerMode::RESUMED:
    { 
    }
    break;
    default:
    {
        PRD_Log(Severity::ERROR, "NOT support yet for power mode:%d", power_mode_); 
    }
    break;
    }

    switch (component.level())
    {
    case prd::ResetLevel::SERVICE_ONLY:
    {
        component.do_handle_crashed(*this);       
    }
    break;
    case prd::ResetLevel::SOC:
    {
        component.mark_unmonitored();
        do_socreset(component.name());
        r = HandleResult::SHUTDOWN_PREPARE;
    }
    break;
    case prd::ResetLevel::NO_RST:
    {
        PRD_Log(Severity::WARN, "monitored && NO_RST terminated app_id:%u\n", component.app_id());
        const auto ignored = component.handle_implicated_process_crashed(*this);
        static_cast<void>(ignored);
        r = HandleResult::OK;
    }
    break;
    default:
    {
        PRD_Log(Severity::ERROR, "NOT support yet for reset level:%d", component.level());
        r = HandleResult::ERROR;
    }
    break;
    }

    return r;
}

void PidTracer::handle_implicated_process_crashed(AppInstId app_id)
{
    launcher_.remove_from_launcher(app_id);
}

void PidTracer::do_check_process_states(CMethodLoopTimer<PidTracer> *timer) /*PRQA S 2755 ++ #RB_DEVIATION_PJ-W3_qacpp_2755*/
{
    static_cast<void>(timer);
    for (auto& component : self_container_) {
        const bool valid = do_check_pid_valid(*component);
        if (!valid) {
            switch (component->state())
            {
            case Component::State::RUNNING:
            {
                PRD_Log(Severity::ERROR, "Detect [%s.%d] is terminated unexpectedly", component->name().c_str(), component->pid());
                const auto handle_result = do_handle_process_crashed(*component);
                if (handle_result == HandleResult::SHUTDOWN_PREPARE) {
                    return;
                }

                break;
            }

            case Component::State::STARTING:
            {
                // do nothing
                break;
            }

            case Component::State::NO_OPERATION:
            {
                // then it means the component is
                //     1. never startup
                //     2. startup beyond the max attempt times
                PRD_Log(Severity::ERROR, "Detect [%s] is in idle state, find the reason why it's not running",
                    component->name().c_str());
                // change the state to TERMINATED to remove out from the container
                component->mark_unmonitored();
                break;
            }

            default:
            {
                break;
            }
            }
        }
    }

    // erase processes which were in self container and tranferred to exm container
    for (auto iter = self_container_.begin(); iter != self_container_.end(); ++iter) { /*PRQA S 4297 ++ #RB_DEVIATION_PJ-W3_qacpp_4297*/
        if (already_transferred(**iter)) {
            delete *iter;
            iter = self_container_.erase(iter);

            --iter;
        }
    }
}

bool PidTracer::already_transferred(const SelfComponent &component)
{
    return (component.pid() == -1 && component.state() == Component::State::STARTING)
        || component.state() == Component::State::TERMINATED;
}

void PidTracer::do_socreset(const std::string& name)
{
    if (soc_reset_ != nullptr) {
        soc_reset_->do_socreset(name);
    }
    do_shutdown();
}

void PidTracer::do_shutdown()
{
    if (StatePowerMode::SHUTING_DOWN == power_mode_) {
        return;
    }
    
    PRD_Log(Severity::INFO, "PRD - do_shutdown");
    suspend_monitoring();

    power_mode_ = StatePowerMode::SHUTING_DOWN;

    AppInstIds extra_appids{};
    do_get_killing_nodes(extra_appids);
    // launch process may be still in pending, should cancel
    launcher_.cancel_pending_apps(extra_appids);    
}

void PidTracer::do_suspending()
{
    PRD_Log(Severity::INFO, "do_suspending");
    power_mode_ = StatePowerMode::SUSPENDED;

    suspend_monitoring();
}

void PidTracer::do_resuming()
{
    PRD_Log(Severity::INFO, "do_resuming");
    power_mode_ = StatePowerMode::RESUMED;

    resume_monitoring();

    // app(s) crashed during suspend and try to restart before 
    // do_resuming() call, the restart process won't be started
    // as we still in suspend state.
    // if that sequence comes, trigger it here
    // if not, trigger will do nothing
    do_trigger_process_crashed_app();
}

void PidTracer::do_get_killing_nodes(AppInstIds &app_ids)
{
    PRD_Log(Severity::INFO, "PidTracer::do_get_killing_nodes()");
    for (auto& node : cfg_utils_.get_nodes()) {
        const auto app_id = node.app_id;


        // TODO: limited use by now, exclude self_container_
        const auto iter = std::find_if(exm_container_.begin(), exm_container_.end(), 
            [app_id] (const Component *component) -> bool { return component->app_id() == app_id; }); /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        if (iter == exm_container_.end()) {
            continue;
        }        


        if (node.shutdown_type == ShutdownType::KILL) {
            app_ids.push_back(app_id);
        }
    }
    
    for (auto& app_id : app_ids) {
        PRD_AppLog(Severity::WARN, app_id, "to be killed");
    }
}

bool PidTracer::do_handle_exm_app_crash(AppInstId app_id)
{
    PRD_Log(Severity::INFO, "PidTracer::do_handle_exm_app_crash() AppInstId:%d", app_id);

    const auto iter = std::find_if(exm_container_.begin(), exm_container_.end(), 
        [app_id](const Component *component) -> bool { return component->app_id() == app_id; }); /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    if (iter == exm_container_.end()) {
        PRD_Log(Severity::ERROR, "PidTracer::do_handle_exm_app_crash app_id:%u not in exm container", app_id);
        return false;
    }
    if ((*iter)->state() != Component::State::RUNNING) {
        PRD_Log(Severity::ERROR, "PidTracer::do_handle_exm_app_crash app in wrong state:%d", (*iter)->state());
        return false;       
    }

    if (not (*iter)->crashed_flag_) {
        (*iter)->crashed_flag_ = true;
        add_crash_flag_for_node((*iter)->app_id());
    }

    const auto ignored = do_handle_process_crashed(**iter);
    static_cast<void>(ignored);

    return true;
}

void PidTracer::do_start_app(AppInstId app_id)
{
    PRD_AppLog(Severity::INFO, app_id, "PidTracer::do_start_app");
    launcher_.restart_apps(app_id);
}

void PidTracer::do_report_exm_app_terminated(AppInstId app_id)
{
    handler_.handle_self_termination(app_id);
}

void PidTracer::handle_exm_app_crash(AppInstId app_id)
{
    auto action = [this, app_id] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    { 
        const auto ignored = do_handle_exm_app_crash(app_id);
        static_cast<void>(ignored);
    }; 
    post_task(action);
}

void CrashedNotificator::app_status_changed(AppInstId app_id, AppInstStatus status)
{
    if (status == AppInstStatus::TERMINATED) {
        tracer_.handle_exm_app_crash(app_id);
    } else {
        PRD_Log(Severity::ERROR, "CrashedNotificator::app_status_changed() - check why status(%d) triggered", status);
    }
}

}  // namespace sm
}  // namespace prd
