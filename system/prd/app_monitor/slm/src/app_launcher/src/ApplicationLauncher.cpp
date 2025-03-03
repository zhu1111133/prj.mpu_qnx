#include "apl/ApplicationLauncher.hpp"

#include "apl/IPidTracer.hpp"

#include "utils/Try.hpp"

#include "apl/ApplicationInstanceFactory.hpp"

namespace prd
{
namespace apl
{

ApplicationLauncher::ApplicationLauncher(
    CBaseWorker &em_worker,
    IExecutor &executor,
    utils::ITimeoutServer &timeout_server)
    : IAppInstanceLauncher()
    , IProcess()
    , ITimeoutNotificator()
    , IAppCrashedSetter()
    , ISelfAppStateManager()
    , executor_(executor)
    , timeout_server_(timeout_server)
    , em_worker_(em_worker)
{

}

ApplicationLauncher::~ApplicationLauncher() noexcept
{
    for (auto& operation : operations_) {
        delete operation;
    }
    operations_.clear();

    for (auto& instance : instances_) {
        delete instance;
    }
    instances_.clear();
}

bool ApplicationLauncher::init(const node_parser::Nodes &root_nodes, IAppInstanceLauncherNotificator &notificator)
{
    for (auto& node : root_nodes) {
        auto app = ApplicationInstanceFactory::CreateAppInst(node.app_id, *this, *this, node);
        if (app == nullptr) {
            PRD_Log(Severity::ERROR, "new ApplicationInstance failed, no space and quit");
            return false;
        }
        instances_.push_back(app);

        auto op = ApplicationInstanceFactory::CreateOp(notificator);
        if (op == nullptr) {
            PRD_Log(Severity::ERROR, "new Operation failed, no space and quit");
            return false;
        }
        operations_.push_back(op);
    }

    // operations_ must be initialized before appinst init
    for (auto& app : instances_) {
        TRY_APP_MSG(app->init(), app->get_appid(), "AppInst init() failed");
    }

    return true;
}

void ApplicationLauncher::start_app(AppInstId app_id)
{
    auto action = [this, app_id] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    { 
        const uint32_t index = static_cast<uint32_t>(app_id);
        // check that out of bounds access
        if (index >= instances_.size()) {
            return;
        }

        // PRD_AppLog(Severity::DEBUG, app_id, "%s", "initiate a start request");

        IApplicationInstance* app = instances_[index];
        Operation *op = operations_[index];

        const bool ret = app->initiate_start(*op);
        if (ret != true) {
            PRD_AppLog(Severity::WARN, app_id, "start_app() - Not possible to initiate the start of the application instance");
            return;
        }
    };
    post_task(action);    
}

void ApplicationLauncher::stop_app(AppInstId app_id)
{
    auto action = [this, app_id] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {     
        const uint32_t index = static_cast<uint32_t>(app_id);

        // check that out of bounds access
        if (index >= instances_.size()) {
            return;
        } else {
        }

        PRD_AppLog(Severity::DEBUG, app_id, "%s", "initiate a stop request for");

        IApplicationInstance* app = instances_[index];
        Operation *op = operations_[index];

        const bool ret = app->initiate_stop(*op);
        if (ret != true) {
            PRD_AppLog(Severity::WARN, app_id, "Not possible to initiate the stop of the application instance");
            return;
        }
    };
    post_task(action);      
}

void ApplicationLauncher::do_report_state(
    AppInstId app_id,
    const ApplicationInstance::State reported_state,
    const AppTermState term_status)
{
    const uint32_t index = static_cast<uint32_t>(app_id);

    // check that out of bounds access
    if (index >= instances_.size()) {
        return;
    }

    ApplicationInstance* app = instances_[index];
    Operation *op = operations_[index];

    if (app->do_change_state(reported_state, term_status, *op) != true) {
        PRD_AppLog(Severity::DEBUG, app_id, "Error while changing to state %s for", ApplicationInstance::state_to_string(reported_state));
    }
}

void ApplicationLauncher::truly_terminate_with_error(AppInstId app_id)
{
    auto action = [this, app_id] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {
        const uint32_t index = static_cast<uint32_t>(app_id);

        // check that out of bounds access
        if (index >= instances_.size()) {
            return;
        }

        ApplicationInstance* app = instances_[index];
        app->do_truly_terminate_with_error();
    };
    post_task(action);
}

void ApplicationLauncher::running(AppInstId app_id)
{
    auto action = [this, app_id] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    { 
        do_report_state(app_id, ApplicationInstance::State::RUNNING, AppTermState::TERM_IGNORED);
    };
    post_task(action);
}

void ApplicationLauncher::terminating(AppInstId app_id)
{
    auto action = [this, app_id] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    { 
        do_report_state(app_id, ApplicationInstance::State::TERMINATING, AppTermState::TERM_SUCCESS);
    };
    post_task(action);    
}

void ApplicationLauncher::terminated(AppInstId app_id, const AppTermState term_status)
{
    auto action = [this, app_id, term_status] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    { 
        do_report_state(app_id, ApplicationInstance::State::IDLE, term_status);
    };
    post_task(action);
}

void ApplicationLauncher::set_pid_2_execinfo(AppInstId app_id, pid_t pid)
{
    auto action = [this, app_id, pid] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    { 
        do_set_pid_2_execinfo(app_id, pid);
    };
    post_task(action);
}

void ApplicationLauncher::do_set_pid_2_execinfo(AppInstId app_id, pid_t pid)
{
    const int32_t index = static_cast<int32_t>(app_id);

    // check that out of bounds access
    if (index < 0 || static_cast<uint32_t>(index) >= instances_.size()) {
        return;
    }

    const auto ignored = executor_.register_pid_for_self_app(app_id, pid);
    static_cast<void>(ignored);
}

void ApplicationLauncher::report_self_running(AppInstId app_id, pid_t pid)
{
    auto action = [this, app_id, pid] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    { 
        do_set_pid_2_execinfo(app_id, pid);
        set_state_initializing_for_self_node(app_id);
        do_report_state(app_id, ApplicationInstance::State::RUNNING, AppTermState::TERM_IGNORED);
    };
    post_task(action);
}

void ApplicationLauncher::set_state_initializing_for_self_node(AppInstId app_id)
{
    const uint32_t index = static_cast<uint32_t>(app_id);

    // check that out of bounds access
    if (index >= instances_.size()) {
        return;
    }
    ApplicationInstance* app = instances_[index];

    app->set_state_initializing_for_self_node();
}

void ApplicationLauncher::timeout_notification(void* const user_data)
{
    auto action = [this, user_data] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    { 
        if (nullptr == user_data) {
            PRD_Log(Severity::ERROR, "timeout_notification() - invalid parameter");
            return;
        }

        ApplicationInstance* const app = reinterpret_cast<ApplicationInstance*>(user_data); /*PRQA S 3103 ++ #RB_DEVIATION_PJ-W3_qacpp_3103*/
        const AppInstId app_id = app->get_appid();
        const uint32_t index = static_cast<uint32_t>(app_id);

        // check that out of bounds access
        if (index >= instances_.size()) {
            return;
        }

        Operation *op = operations_[index];

        app->timeout_notification(*op);
    };
    post_task(action);       
}

void ApplicationLauncher::remove_dependencies_on_oneshot_apps()
{
    for (auto instance : instances_) {
        instance->remove_dependencies_on_oneshot_apps();
    }
}

bool ApplicationLauncher::set_app_crashed_notificator(AppInstId app_id, IAppInstanceLauncherNotificator *app_crashed_notificator)
{
    const uint32_t index = static_cast<uint32_t>(app_id);

    // check that out of bounds access
    if (index >= instances_.size()) {
        return false;
    }
    ApplicationInstance* app = instances_[index];

    app->set_app_crashed_notificator(app_crashed_notificator);

    return true;
}

ApplicationInstance* ApplicationLauncher::get_instance(AppInstId app_id)
{
    const uint32_t index = static_cast<uint32_t>(app_id);

    // check that out of bounds access
    if (index >= instances_.size()) {
        return nullptr;
    }

    return instances_[index];
}

Operation* ApplicationLauncher::get_operation(AppInstId app_id)
{
    const uint32_t index = static_cast<uint32_t>(app_id);

    // check that out of bounds access
    if (index >= operations_.size()) {
        return nullptr;
    }

    return operations_[index];
}

void ApplicationLauncher::post_task(std::function<void()> &&task)
{
    const auto ignored = em_worker_.sendAsync(new GenericJob(std::move(task)));
    static_cast<void>(ignored);
}

} // namespace apl
} // namespace prd
