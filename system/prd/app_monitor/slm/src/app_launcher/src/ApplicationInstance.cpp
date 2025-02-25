#include <list>
#include <algorithm>
#include <map>
#include <string>

#include "apl/IAppInstanceLauncher.hpp"
#include "apl/ApplicationInstance.hpp"
#include "apl/Operation.hpp"
#include "apl/IExecutor.hpp"

#include "log/Log.hpp"
#include "utils/Try.hpp"

namespace prd
{
namespace apl
{

ApplicationInstance::ApplicationInstance(
    AppInstId app_id,
    IAppInstanceLauncher &apl,
    utils::ITimeoutNotificator &timeout_notificator,
    const node_parser::Node &node)
    : IApplicationInstance()
    , app_id_(app_id)
    , apl_(apl)
    , timeout_notificator_(timeout_notificator)
    , node_(node)
    , state_(State::IDLE)
    , is_self_terminated_(false)
    , currently_being_restarted_(false)
{
}

bool ApplicationInstance::init()
{
    Operation *op = apl_.get_operation(app_id_);
    if (op == nullptr) {
        return false;
    }

    // TODO: whether report depends on the existence of any <waitfor> flag
    op->set_report_flag(false);

    for (auto& dependency : node_.dependencies) {
        ApplicationInstance *app = apl_.get_instance(dependency.app_id_);
        if (app == nullptr) {
            continue;
        }

        dependency_with_insts_.emplace_back(app, dependency.type_);        
    }

    for (auto& resolver : node_.resolvers) {
        ApplicationInstance *app = apl_.get_instance(resolver.app_id_);
        if (app == nullptr) {
            continue;
        }

        resolver_with_insts_.emplace_back(app, resolver.type_);
    }

    for (auto& session_resolver : node_.session_resolvers) {
        ApplicationInstance *app = apl_.get_instance(session_resolver.app_id_);
        if (app == nullptr) {
            continue;
        }

        session_resolver_with_insts_.emplace_back(app, session_resolver.type_);
    }
    
    return true;
}

ApplicationInstance::State ApplicationInstance::get_state() const 
{ 
    return state_;
}

bool ApplicationInstance::initiate_start(IOperation& operation)
{
    const bool ret = operation.initialize(apl_.get_tm_server());
    if (ret != true) {
        return false;
    }

    TRY(initiate_start_operation(operation));
    
    return true;
}

bool ApplicationInstance::initiate_start_operation(IOperation& operation)
{
    const IOperation::Type previous_operation_type = operation.get();

    // only allow that STOPPING override STARTING, to make a new restart or stop pending start operation
    // in the design, no sequence to trigger that when stopping in process, starting operation is coming.
    if (previous_operation_type == IOperation::Type::STOPPING) {
        PRD_AppLog(Severity::ERROR, app_id_,
            "initiate_start_operation() - in stopping process, check why start operation triggered, ignored");       
        return false;
    } 
    // else if (previous_operation_type == IOperation::Type::STARTING) {
    //     PRD_AppLog(Severity::ERROR, app_id_, "initiate_start_operation() - check why start operation triggered twice");       
    //     return true;        
    // }
    
    operation.initiate(IOperation::Type::STARTING);
    
    return initiate_start_internal(operation);
}

bool ApplicationInstance::initialize_if_possible_internal(IOperation& operation)
{
    const DoActionType ret_val = set_state_initializing_if_possible();

    if (DoActionType::READY == ret_val) {
        bool ret = operation.start_timeout(static_cast<uint32_t>(node_.enter), timeout_notificator_, this);
        if (ret != true) {
            // start_timeout() failed not treated as error
            operation.complete(app_id_, AppInstStatus::ERROR);
            PRD_AppLog(Severity::ERROR, app_id_, "initialize_if_possible_internal() - Not able to start timeout");

            // In error case, go back to IDLE
            state_ = State::IDLE;
            return ret;
        }
        
        // if (is_report) {
        //     // TODO: support <waitfor> tag
        // }
        // node_.report
        ret = apl_.get_executor().spawn(app_id_, false);
        if (ret != true) {
            // spawn() failed not treated as error
            operation.complete(app_id_, AppInstStatus::ERROR);

            PRD_AppLog(Severity::WARN, app_id_, "initialize_if_possible_internal() - Not able to spawn app");

            // In error case, go back to IDLE
            state_ = State::IDLE;
            return ret;
        }
    } else if (DoActionType::NEVER == ret_val) {
        state_ = State::ERROR;
        operation.complete(app_id_, AppInstStatus::CANCELLED);
     
        cancel_pending_resolvers();
        return false;
    } else {
        PRD_Log(Severity::DEBUG,
            "initialize_if_possible_internal() - Not yet possible to spawn app with app_id=%d", static_cast<int32_t>(app_id_));
    }

    return true;
}

bool ApplicationInstance::initiate_start_internal(IOperation& operation)
{
    bool ret = true;

    switch (state_)
    {
    case State::IDLE:
    {
        set_state_starting_if_possible();

        ret = initialize_if_possible_internal(operation);
    }
    break;

    case State::STARTING:
    {
        // already have a start operation ongoing
        PRD_AppLog(Severity::ERROR, app_id_, "initiate_start_internal() - already in STARTING, check why");
    }
    break;

    case State::INITIALIZING:
    {
        // already have a start operation ongoing
        PRD_AppLog(Severity::ERROR, app_id_, "initiate_start_internal() - already in INITIALIZING, check why");
    }
    break;

    case State::TERMINATING:
    {
        PRD_AppLog(Severity::ERROR, app_id_, "initiate_start_internal() - in State::TERMINATING, check why");
        // treat as error in this state
        ret = false;
    }
    break;

    case State::RUNNING:
    {
        operation.complete(app_id_, AppInstStatus::RUNNING);
    }
    break;

    case State::ERROR:
    {
        PRD_AppLog(Severity::ERROR, app_id_, "initiate_start_internal() - in State::ERROR, check why");
        operation.complete(app_id_, AppInstStatus::CANCELLED);
        
        cancel_pending_resolvers();        
        // treat as error in this state
        ret = false;
    }
    break;
    }

    return ret;
}

bool ApplicationInstance::initiate_stop(IOperation& operation)
{
    bool ret = operation.initialize(apl_.get_tm_server());
    if (ret != true) {
        PRD_AppLog(Severity::ERROR, app_id_, "ApplicationInstance::initiate_stop() - operation initialize() failed");
        return false;
    }

    const IOperation::Type previous_operation_type = operation.get();

    // always cancel the last operation, even if no operation was on-going.
    ret = operation.cancel_timeout_if_needed();
    if (ret != true) {
        PRD_AppLog(Severity::ERROR, app_id_, "ApplicationInstance::initiate_stop() - operation cancel() failed");
        return false;
    }
    
    operation.initiate(IOperation::Type::STOPPING);
    
    ret = initiate_stop_internal(previous_operation_type, operation);
    
    return ret;
}

bool ApplicationInstance::initiate_stop_internal(
    const IOperation::Type previous_operation_type,
    IOperation& operation)
{
    bool ret = true;
    PRD_AppLog(Severity::DEBUG, app_id_, "ApplicationInstance::initiate_stop_internal() - state: %d", state_);

    is_self_terminated_ = false;

    switch (state_)
    {
    // the app is already stopped
    case State::IDLE:
    {
        PRD_AppLog(Severity::ERROR, app_id_, "initiate_stop_internal() - already stopped, nothing to do!");
        
        // We complete without timeout cancellation, as we didn't start it.
        operation.complete(app_id_, AppInstStatus::TERMINATED);
    }
    break;

    case State::INITIALIZING:
    case State::RUNNING:
    case State::TERMINATING:
    {
        // In all of these cases, the application is currently alive.
        ret = terminate_if_possible(operation, previous_operation_type);
    }
    break;

    case State::STARTING:
    {
        PRD_AppLog(Severity::DEBUG, app_id_, "initiate_stop_internal() - already STARTING, go back to IDLE!");
         
        operation.complete(app_id_, AppInstStatus::TERMINATED);

        state_ = State::IDLE;
    }
    break;

    case State::ERROR:
    {
        PRD_AppLog(Severity::ERROR, app_id_, "initiate_stop_internal() - in ERROR state");

        operation.complete(app_id_, AppInstStatus::CANCELLED);

    }
    break;
    }

    return ret;
}

void ApplicationInstance::cancel_pending_launch_process(IOperation& operation)
{
    if (state_ == State::STARTING) {
        PRD_AppLog(Severity::ERROR, app_id_, "cancel_pending_launch_process()");
        state_ = State::ERROR;
        operation.complete(app_id_, AppInstStatus::CANCELLED);
    }
}

void ApplicationInstance::get_all_resolvers_recursively(std::set<ApplicationInstance*> &all_resolvers) const
{
    std::list<ApplicationInstance const*> remaining;
    remaining.push_back(this);
    while (!remaining.empty()) { /*PRQA S 2976 ++ #RB_DEVIATION_PJ-W3_qacpp_2976*/
        const auto instance = remaining.front();
        remaining.pop_front();
        for (auto& resolver : instance->resolver_with_insts_) {

            // no meaning to collect ERROR app
            if (resolver.app_->get_state() == State::ERROR) {
                continue;
            }

            const auto iter = std::find(all_resolvers.begin(), all_resolvers.end(), resolver.app_);
            if (iter == all_resolvers.end()) {
                remaining.push_back(resolver.app_);
                const auto ignored = all_resolvers.insert(resolver.app_);
                static_cast<void>(ignored);
            }
        }
    }
}

bool ApplicationInstance::do_change_state( /*PRQA S 2755 ++ #RB_DEVIATION_PJ-W3_qacpp_2755*/
    const State reported_state,
    const IProcess::AppTermState term_status,
    IOperation& operation)
{
    bool handled = true;

    // PRD_AppLog(Severity::INFO, app_id_, "ApplicationInstance::do_change_state reported_state:%d", reported_state);

    switch (reported_state)
    {
    case State::RUNNING:
    {
        handled = change_state_to_running(operation);
    }
    break;
    case State::TERMINATING:
    {
        handled = change_state_to_terminating(operation);
    }
    break;
    case State::IDLE:
    {
        handled = change_state_to_idle_or_error(term_status, operation);
    }
    break;
    default:
    {
        handled = false;
    }
    break;
    }
    
    // turn to start dependency resolution when a process translates to RUNNING or IDLE
    // 1. RUNNING / IDLE
    // 2. handled must be true to indicate the reported_state is in normal
    if (((reported_state == State::RUNNING) || (reported_state == State::IDLE))
        && (handled == true)) {
        // normal case, trigger point to launch other apps which depend on the current app
        // crashed-restart case, trigger AMAP not just session resolvers, or stateless ones
        // will get no chance to startup when the current App crashed immediately and restart.
        for (auto& resolver : resolver_with_insts_) {
            const auto other_app_id = resolver.app_->get_appid();
            Operation *op = apl_.get_operation(other_app_id);
            if (op == nullptr) {
                continue;
            }
            handled = resolver.app_->initialize_if_possible_internal(*op);
        }
    }

    // Don't try to stop dependencies if we are only restarting the application
    if (!currently_being_restarted_) {
        // turn to stop dependency resolution when a process translates to IDLE
        if (reported_state == State::IDLE) {
            for (auto& dependency : dependency_with_insts_) {
                const auto other_app_id = dependency.app_->get_appid();
                Operation *op = apl_.get_operation(other_app_id);
                if (op == nullptr) {
                    continue;
                }

                // the previous operation is not relevant in case terminate_if_possible is called from 
                // a different application. Therefore, we pass NO_OPERATION.
                handled = dependency.app_->terminate_if_possible(*op, IOperation::Type::NO_OPERATION);

            }
        }
    }

    return handled;
}

void ApplicationInstance::cancel_pending_resolvers()
{
    std::set<ApplicationInstance*> all_resolvers;
    get_all_resolvers_recursively(all_resolvers);
    for (auto& resolver : all_resolvers) {
        const auto other_app_id = resolver->get_appid();
        Operation *op = apl_.get_operation(other_app_id);
        if (op == nullptr) {
            continue;
        }
        resolver->cancel_pending_launch_process(*op);
    }
}

void ApplicationInstance::do_truly_terminate_with_error()
{
    state_ = State::ERROR;

    currently_being_restarted_ = false;
    cancel_pending_resolvers();

    for (auto& dependency : dependency_with_insts_) {
        const auto other_app_id = dependency.app_->get_appid();
        Operation *op = apl_.get_operation(other_app_id);
        if (op == nullptr) {
            continue;
        }

        // the previous operation is not relevant in case terminate_if_possible is called from 
        // a different application. Therefore, we pass NO_OPERATION.
        auto ignored = dependency.app_->terminate_if_possible(*op, IOperation::Type::NO_OPERATION);
        static_cast<void>(ignored);
    }

}

// static
bool ApplicationInstance::one_shot_process_is_terminated(const bool oneshot, const bool is_self_terminated, const State state)
{
    return (oneshot) && (is_self_terminated) && (state == State::IDLE);
}

void ApplicationInstance::set_state_initializing_for_self_node()
{
    if (state_ == State::IDLE) {
        state_ = State::INITIALIZING;
    }

    if (state_ != State::INITIALIZING) {
        PRD_AppLog(Severity::ERROR, app_id_,
            "set_state_initializing_for_self_node - not satisfied state:%d, check why", state_);
    }
}

void ApplicationInstance::set_state_starting_if_possible()
{
    if (state_ == State::IDLE) {
        state_ = State::STARTING;
    }
}

ApplicationInstance::DoActionType ApplicationInstance::set_state_initializing_if_possible()
{
    DoActionType action_type = DoActionType::READY;
 
    if (State::STARTING != state_) {
        return DoActionType::NOT_YET_READY;
    }

    for (auto& dependency : dependency_with_insts_) {
        const auto dep_state = dependency.app_->get_state();
        if (Dependency::Type::RUNNING == dependency.type_) {
            if (State::RUNNING != dep_state) {
                // 1. checking for running dependency on one shot process that is already terminated
                // 2. dependent app is in ERROR, has no oppotunity to be RUNNING anymore
                // 3. not all dendent apps are RUNNING but also not in ERROR state
                if (one_shot_process_is_terminated(dependency.app_->node_.oneshot, dependency.app_->is_self_terminated_, dep_state)) {
                    // dependency already met
                } else if (State::ERROR == dep_state) {
                    action_type = DoActionType::NEVER;
                    PRD_AppLog(Severity::ERROR, app_id_,
                        "unable to run as dependent app [%d]%s in ERROR state", dependency.app_->get_appid(), dependency.app_->get_appname().c_str());                    
                    break;
                } else {
                    action_type = DoActionType::NOT_YET_READY;
                    break;
                }
            }
        } else if (Dependency::Type::TERMINATED == dependency.type_) {
            // 1. IDLE and terminatated normally
            // 2. same above
            // 3. same above
            if ((dep_state == State::IDLE) && (dependency.app_->is_self_terminated_)) {
                // dependency already met
            } else if (State::ERROR == dep_state) {
                action_type = DoActionType::NEVER;
                PRD_AppLog(Severity::ERROR, app_id_,
                    "unable to running as expected terminated app_id(%d) in ERROR state", dependency.app_->get_appid());                   
                break;
            } else {
                action_type = DoActionType::NOT_YET_READY;
                break;
            }
        } else {
            
        }
    }

    if (DoActionType::READY == action_type) {
        state_ = State::INITIALIZING;
    }

    return action_type;
}

ApplicationInstance::DoActionType ApplicationInstance::can_terminate(const IOperation& operation)
{
    DoActionType action_type = DoActionType::READY;

    // the primary prerequisite for a termination is a STOP request.
    // as this function is also called from other apps (when they translate to IDLE) in order to 
    // resolve pending stop dependencies, first check whether a STOP request is actually ongoing.
    if (operation.get() != IOperation::Type::STOPPING) {
        return DoActionType::NOT_YET_READY;
    }

    // if the current app is not running yet, the dependent apps are not started and therefore no STOPPING dependency can exist
    if ((state_ == State::RUNNING) || (state_ == State::TERMINATING)) {
        // when handle with stop request, only consider the session apps, or it's impossible to do the process-chain restart
        // for a tiny group of processes as always has the stateless dependencies.
        for (auto& session_resolver : session_resolver_with_insts_) {
            // if one session dependent app is running, we cannot terminate
            if (not ((session_resolver.app_->get_state() == State::IDLE)
                    || (session_resolver.app_->get_state() == State::STARTING)
                    || (session_resolver.app_->get_state() == State::ERROR))) {
                action_type = DoActionType::NOT_YET_READY;
                break;
            }
        }
    }

    return action_type;
}

bool ApplicationInstance::change_state_to_running(IOperation &operation)
{
    bool ret = true;

    if (state_ == State::INITIALIZING) {
        PRD_AppLog(Severity::DEBUG, app_id_, "successful transition INITIALIZING->RUNNING");

        state_ = State::RUNNING;

        if (operation.get() == IOperation::Type::STARTING) {
            operation.complete(app_id_, AppInstStatus::RUNNING);
        }
    } else {
        PRD_AppLog(Severity::ERROR, app_id_, "change_state_to_running - failed, state:%d, check why", state_);
        ret = false;
    }

    currently_being_restarted_ = false;

    return ret;
}

bool ApplicationInstance::change_state_to_terminating(const IOperation &operation)
{
    const IOperation::Type operation_type = operation.get();
    const State previous_state = state_;
    bool ret = true;

    const bool is_spawned = (previous_state == State::RUNNING) || (previous_state == State::INITIALIZING);

    // 1. spawned app is going to be stopped by STOPPING OperationType
    // 2. oneshot app coming from RUNNING is going to be terminated itself
    //
    // 3. spawned app is suddenly terminated (always caused by crash)
    // 
    // 4. other case will stay in previous_state
    if (((IOperation::Type::STOPPING == operation_type) && is_spawned)
        || ((previous_state == State::RUNNING) && node_.oneshot)) {

        PRD_AppLog(Severity::DEBUG, app_id_, "successful transition ->TERMINATING");
        state_ = State::TERMINATING;
        ret = true;
    } else if (is_spawned) {
        PRD_AppLog(Severity::DEBUG, app_id_, "successful transition ->TERMINATING, but no operation ongoing");
        state_ = State::TERMINATING;
        ret = false;
    } else {
        PRD_AppLog(Severity::ERROR, app_id_, "change_state_to_terminating - check why keep in state:%d, operation_type:%d?", previous_state, operation_type);
        ret = false;
    }

    return ret;
}

bool ApplicationInstance::change_state_to_idle_or_error(
    const IProcess::AppTermState term_status,
    IOperation& operation)
{
    const IOperation::Type operation_type = operation.get();
    bool ret = true;

    // Check if this state change is legal
    switch (operation_type)
    {
    case IOperation::Type::STARTING:
    {
        PRD_AppLog(Severity::ERROR, app_id_, 
            "transition to ->IDLE while starting, not ok (current state %d)", static_cast<int32_t>(state_));
        
        ret = false;
    }
    break;

    case IOperation::Type::NO_OPERATION:
    {
        // not oneshot process terminated
        if (!node_.oneshot) {
            PRD_AppLog(Severity::WARN, app_id_, "transition to ->IDLE without a stop request "
                "not successful (this process is not one shot, current state %d)", static_cast<int32_t>(state_));

            if (app_crashed_notificator_ != nullptr) {
                // meaning that monitored-app crashed suddenly
                app_crashed_notificator_->app_status_changed(app_id_, AppInstStatus::TERMINATED);
            } else {
                // meaning that unmonitored-app crashed which also imply that the reset_level of this app is not set
                // if resolvers who depend on this app running are still pending, then these resolvers will have no 
                // chance to run anymore
                state_ = State::ERROR;
                cancel_pending_resolvers();
            }
            ret = false;
        } else {
            if (State::TERMINATING == state_) {
                PRD_AppLog(Severity::DEBUG, app_id_, "one shot app successful transition to ->IDLE");

                // terminated legally by itself
                if (IProcess::AppTermState::TERM_SUCCESS == term_status) {
                    is_self_terminated_ = true;
                } else if (IProcess::AppTermState::TERM_FAILURE == term_status) {
                    PRD_AppLog(Severity::ERROR, app_id_, "one shot app transition to ->IDLE abnormally");

                    // INFO: At this point, resolvers have no chance to run anymore as the current one is terminated abnormally.
                    // send AppInstStatus::CANCELLED back
                    state_ = State::ERROR;
                    cancel_pending_resolvers();
                    ret = false;
                } else {
                    // do nothing
                }
            } else {
                PRD_AppLog(Severity::ERROR, app_id_, "transition to ->IDLE without a stop request "
                    "not successful (wrong state, current state %d)", static_cast<int32_t>(state_));
                ret = false;
            }
        }
    }
    break;

    case IOperation::Type::STOPPING:
    {
        if (State::TERMINATING == state_) {
            PRD_AppLog(Severity::DEBUG, app_id_, "successful transition to ->IDLE");
        } else {
            PRD_AppLog(Severity::ERROR, app_id_, "transition to ->IDLE with a stop request "
                "not successful (current state %d)", static_cast<int32_t>(state_));
        }
        // STOPPING only in 2 scenario
        // 1. restart
        // 2. shutdown phase to stop pending app
        // IDLE state won't be used for resolvers in both cases
        ret = false;
    }
    break;
    }

    if (state_ != State::ERROR) {
        state_ = State::IDLE;
    }

    AppInstStatus notif_status = AppInstStatus::TERMINATED;

    if (IOperation::Type::STARTING == operation_type) {
        // If the operation is not stopping, then it is an error!
        // This can happen if the app crashes during initialization.
        notif_status = AppInstStatus::ERROR;
        currently_being_restarted_ = true;
    }

    // no need to consider IOperation::Type::NO_OPERATION case, as no callback in that scenario
    // which will be handled by app_crashed_notificator_
    operation.complete(app_id_, notif_status);

    return ret;
}

void ApplicationInstance::timeout_notification(IOperation& operation)
{
    operation.timeout_expired();

    const auto type = operation.get();

    if (type == IOperation::Type::STOPPING) {
        PRD_AppLog(Severity::WARN, app_id_, "ApplicationInstance::timeout_notification() - Stop timeout just fired!");
        const auto ignored = apl_.get_executor().terminate_forced(app_id_);
        static_cast<void>(ignored);
        //After terminate_forced (SIGKILL) Operation will be completed.

    } else if (type == IOperation::Type::STARTING) {
        PRD_AppLog(Severity::WARN, app_id_, "ApplicationInstance::timeout_notification() - Start timeout just fired!");
        operation.complete(app_id_, AppInstStatus::ERROR);
        
        // always set to true, if attempts exhausted, will be reset
        // when app finally is terminated.
        currently_being_restarted_ = true;

    } else {
        PRD_AppLog(Severity::ERROR, app_id_,
            "ApplicationInstance::timeout_notification() - Timeout notification without operation!");
    }
}

AppInstId ApplicationInstance::get_appid() const
{
    return app_id_;
}

std::string ApplicationInstance::get_appname() const
{
    return node_.component;
}

bool ApplicationInstance::terminate_if_possible(IOperation& operation, const IOperation::Type previous_operation_type)
{
    bool ret = true;

    const DoActionType ret_val = can_terminate(operation);

    if (DoActionType::READY == ret_val) {
        ret = operation.start_timeout(static_cast<uint32_t>(node_.exit), timeout_notificator_, this);
        if (ret != true) {
            // We won't cancel here. Cancellation would happen only if kill() also fails.
            PRD_AppLog(Severity::WARN, app_id_, "terminate_if_possible() - Not able to terminate");
            return false;
        }

        if (IOperation::Type::STOPPING != previous_operation_type) {
            ret = apl_.get_executor().terminate(app_id_);
            if (ret != true) {
                PRD_AppLog(Severity::WARN, app_id_, "terminate_if_possible() - Not able to terminate");
                return false;
            }
        }
    } else {
        PRD_AppLog(Severity::DEBUG, app_id_, "terminate_if_possible() - Not yet possible to terminate app");
    }

    return ret;
}

// if crashed, dependencies info lost so that the restart won't be
// satisfied, treat all its terimination dependencies in OK state
// 
// also, treat running dependencies + oneshot in OK state
void ApplicationInstance::remove_dependencies_on_oneshot_apps()
{
    // set to NOT_INIT to let it do nothing
    for (auto& dependency : dependency_with_insts_) {
        if (dependency.type_ == Dependency::Type::TERMINATED) {
            dependency.type_ = Dependency::Type::NOT_INIT;
        } else if (dependency.type_ == Dependency::Type::RUNNING && dependency.app_->node_.oneshot) {
            dependency.type_ = Dependency::Type::NOT_INIT;
        } else {

        }
    }
}

void ApplicationInstance::set_app_crashed_notificator(IAppInstanceLauncherNotificator *app_crashed_notificator)
{
    app_crashed_notificator_ = app_crashed_notificator;
}

// static
const char* ApplicationInstance::state_to_string(const State state)
{
    const char* ret = nullptr;
    switch (state)
    {
        case State::IDLE:
        {
            ret = "IDLE";
        }
        break;
        case State::STARTING:
        {
            ret = "STARTING";
        }
        break;
        case State::INITIALIZING:
        {
            ret = "INITIALIZING";
        }
        break;
        case State::RUNNING:
        {
            ret = "RUNNING";
        }
        break;
        case State::TERMINATING:
        {
            ret = "TERMINATING";
        }
        break;
        case State::ERROR:
        {
            ret = "ERROR";
        }
        break;        
        default:
        {
            ret = "unknwown state";
        }
        break;
    }

    return ret;
}

}
}
