#ifndef APPLICATIONLAUNCHER_HPP_
#define APPLICATIONLAUNCHER_HPP_
#include <vector>

#include "apl/IExecutor.hpp"

#include "apl/ApplicationInstance.hpp"
#include "apl/IAppInstanceLauncher.hpp"
#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "apl/IProcess.hpp"
#include "apl/IAppCrashedSetter.hpp"
#include "apl/ISelfAppStateManager.hpp"

#include "apl/Operation.hpp"

#include "node_parser/node.hpp"

#include "utils/PrdFdbus.h"

namespace prd
{

namespace apl
{

class ApplicationLauncher : public IAppInstanceLauncher
                          , public IProcess
                          , public utils::ITimeoutNotificator
                          , public IAppCrashedSetter
                          , public ISelfAppStateManager
{
public:
    ApplicationLauncher(CBaseWorker &em_worker, IExecutor &executor, utils::ITimeoutServer &timeout_server);
    ~ApplicationLauncher() noexcept override;

    ApplicationLauncher(const ApplicationLauncher&) = delete;
    ApplicationLauncher& operator=(const ApplicationLauncher&) = delete;
 
    bool init(const node_parser::Nodes &root_nodes, IAppInstanceLauncherNotificator &notificator);

    /// @brief called at initialization phase
    void remove_dependencies_on_oneshot_apps();

    bool set_app_crashed_notificator(AppInstId app_id, IAppInstanceLauncherNotificator *app_crashed_notificator) override;

    // --------------- will run in launch thread -------------------
    void truly_terminate_with_error(AppInstId app_id) override;
    void start_app(AppInstId app_id) override;
    void stop_app(AppInstId app_id) override;
    ApplicationInstance* get_instance(AppInstId app_id) override;
    Operation* get_operation(AppInstId app_id) override;

    IExecutor& get_executor() const override { return executor_; } /*PRQA S 4623 ++ #RB_DEVIATION_PJ-W3_qacpp_4623*/
    utils::ITimeoutServer& get_tm_server() const override { return timeout_server_; } /*PRQA S 4623 ++ #RB_DEVIATION_PJ-W3_qacpp_4623*/
    // --------------- will run in launch thread end ---------------
    
    void set_pid_2_execinfo(AppInstId app_id, pid_t pid) override;
    void report_self_running(AppInstId app_id, pid_t pid) override;

    void set_state_initializing_for_self_node(AppInstId app_id);

private:
    // --------------- will run in launch thread -------------------
    void timeout_notification(void* const user_data) override;
    void running(AppInstId app_id) override;
    void terminating(AppInstId app_id) override;
    void terminated(AppInstId app_id, const AppTermState term_status) override;
    // --------------- will run in launch thread end ---------------

    void do_report_state(AppInstId app_id, const ApplicationInstance::State reported_state, const AppTermState term_status);
    void do_set_pid_2_execinfo(AppInstId app_id, pid_t pid);

    void post_task(std::function<void()> &&task);

    std::vector<ApplicationInstance*> instances_{};
    std::vector<Operation*> operations_{};
    IExecutor &executor_;
    utils::ITimeoutServer &timeout_server_;
    CBaseWorker &em_worker_;
};
}
}

#endif // APPLICATIONLAUNCHER_HPP_
