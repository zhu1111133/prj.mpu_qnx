#ifndef SYSMON_PIDTRACER_HPP_INCLUDED
#define SYSMON_PIDTRACER_HPP_INCLUDED

#include <memory>
#include <string>
#include <deque>
#include <vector>
#include <functional>

#include "apl/IAppInstanceLauncherNotificator.hpp"

#include "utils/AppInstStatus.hpp"
#include "utils/AppInstId.hpp"
#include "utils/PrimaryConfig.hpp"
#include "utils/PrdFdbus.h"

#include "sm/Component.hpp"
#include "sm/ISelfTerminatedHandler.hpp"
#include "sm/PidCollector.hpp"
#include "node_parser/PrdCfgUtils.hpp"

#include "sm/IPidCollectProgressor.hpp"
#include "get_pid/IPidCollector.hpp"
#include "get_pid/FileOperationHelper.hpp"

namespace prd
{
namespace lcm { class ILcmSocReset; }
class ISelfAppStateManager;
class IAppCrashedSetter;
class ILauncher;

namespace sm
{
class PidTracer;

class CrashedNotificator : public IAppInstanceLauncherNotificator
{
public:
    /// @CrashedNotificator No Default Constructor.
    CrashedNotificator() = delete;
    /// @brief No Copy Constructor
    CrashedNotificator(const CrashedNotificator&) = delete;
    CrashedNotificator(const CrashedNotificator&&) = delete;
    /// @brief No Copy Assignment
    CrashedNotificator& operator=(const CrashedNotificator&) = delete;  
    /// @brief No Move Assignment
    CrashedNotificator& operator=(CrashedNotificator&&) = delete;

    /// @brief Constructor
    explicit CrashedNotificator(PidTracer &tracer)
    : IAppInstanceLauncherNotificator()
    , tracer_(tracer)
    {

    }

    ~CrashedNotificator() noexcept override
    {
        const uint32_t unused = 0;
        static_cast<void>(unused);
    }
    /// @brief used to receive exm app termination nitification at monitor stage
    /// @param app_id 
    /// @param status 
    void app_status_changed(AppInstId app_id, AppInstStatus status) override;

private:
    PidTracer &tracer_;
};

class CheckProcessStatesTimer;

/// @brief trace process state
class PidTracer : public IPidCollectProgressor, public IPidCollectNotificator
{
public:
    PidTracer(const PidTracer&) = delete;
    PidTracer& operator=(const PidTracer&) = delete;  

    PidTracer(
        node_parser::PrdCfgUtils &cfg_utils,
        ILauncher &launcher,
        prd::ISelfTerminatedHandler &handler,
        CBaseWorker& worker,
        ISelfAppStateManager &self_app_state_mgr,
        fds::IProcessFd &iprocfd);

    ~PidTracer() noexcept override;

    void set_iresetsoc(lcm::ILcmSocReset *soc_reset);

    void init();

    /// @brief enable / disable monitoring here
    void start_monitoring();
    void stop_monitoring();

    /// @brief startup phase: enable default notificator after start/stop app process finished
    void set_notifier(IAppCrashedSetter &app_crashed_setter);

    /// @brief startup phase: monitor processes in the restart process chain

    /// @brief implicitly monitor processes in the restart process chain
    ///        which are not specified to be monitored by user
    ///        for launched by em and no reset level one, add to em list
    ///        for launched by others and no reset level one, add to self list
    void monitor_potential_processes();

    /// @brief record prcocess state
    /// @param app_id 
    bool do_set_running(AppInstId app_id);
    bool do_set_terminated(AppInstId app_id);

    /// @brief handle exm app crash case
    /// @param app_id 
    bool do_handle_exm_app_crash(AppInstId app_id);

    void collect_data(AppInstId app_id, pid_t pid) override;
    void first_collect_done() override;
    void collect_done() override;

    void hand_over_exm_nodes();
    void add_crash_flag_for_self_nodes();

    /// @brief process crashed which is monitored by exm as a child process
    /// @param app_id 
    void handle_exm_app_crash(AppInstId app_id);

    void do_shutdown();

    void do_suspending();
    void do_resuming();
    
    void handle_implicated_process_crashed(AppInstId app_id);

private:
    static bool is_ready_to_be_monitored(prd::ResetLevel reset_level, bool oneshot);

    static bool is_session_node(const node_parser::Node &node);

    void add_crash_flag_for_node(AppInstId app_id);

    /// @brief suspend monitoring as spawn() call competes with file descriptor
    ///        related interfaces like close(fd)
    void suspend_monitoring();
    void resume_monitoring();

    /// @brief check the state of processes get from /proc periodically
    /// @param timer 
    void do_check_process_states(CMethodLoopTimer<PidTracer> *timer);

    /// @brief check whether process alive
    /// @param component 
    bool do_check_pid_valid(const SelfComponent &component);

    /// @brief used to manage apps which are killed by prd in shutdown phase
    ///        in idc, not used as kill action is executed by lcm
    ///        in w3, used to manage 3rd-party apps which are launched and monitored by us
    ///
    ///        enabled by populating the <shutdown_type>KILL</shutdown_type> tag, 
    ///        default value is app SELF managed
    /// @param app_ids 
    void do_get_killing_nodes(AppInstIds &app_ids);

    enum class HandleResult : int8_t
    {
        OK,
        SHUTDOWN_PREPARE,
        ERROR,
    };

    /// @brief handle process crash case
    /// @param component 
    HandleResult do_handle_process_crashed(Component &component);

    /// @brief trigger soc reset request to LCM
    /// @param name 
    void do_socreset(const std::string &name);

    bool do_prehandle_crashed_process(AppInstId app_id);

    /// @brief helper function to handle apps in self container
    /// @param component 
    static bool already_transferred(const SelfComponent &component);

    /// @brief set app state which is in exm container
    /// @param app_id 
    /// @param state 
    bool set_state(AppInstId app_id, Component::State state);

    /// @brief start launch process in restart worker
    /// @param app_id 
    void do_start_app(AppInstId app_id);

    /// @brief report to prd that monitored sibling process crashed
    /// @param app_id 
    void do_report_exm_app_terminated(AppInstId app_id);

    /// @brief Used to start up monitoring function
    void do_start_monitoring();
    void do_stop_monitoring();

    void do_pick_next_crashed_apps();

    /// @brief trigger the crashed app handling process if interrupted before,
    ///        if already in process, then do nothing
    void do_trigger_process_crashed_app();
    
    bool is_in_any_container(AppInstId app_id);

    /// @brief print process info
    void print_self_nodes();
    void print_exm_nodes();

    /// @brief used to trigger resetlevel action for monitor-timeout app
    /// @param component 
    static void pretend_crash_for_app(SelfComponent &component);

    void post_task(std::function<void()> &&task);

    node_parser::PrdCfgUtils &cfg_utils_;
    ILauncher &launcher_;
    ExmComponents exm_container_;
    SelfComponents self_container_;
    CrashedNotificator app_crashed_notificator_;
    prd::ISelfTerminatedHandler &handler_;
    CBaseWorker &worker_;
    std::shared_ptr<CheckProcessStatesTimer> timer_{};

    enum class CrashedHandleState : int8_t
    {
        NOT_WORK, // init phase or shutdown phase
        READY
    };
    CrashedHandleState crashed_handle_state_{CrashedHandleState::NOT_WORK};
    std::deque<AppInstId> crashed_processes_;

    enum class StatePowerMode : int8_t
    {
        SHUTING_DOWN = 0,
        SUSPENDED,
        RESUMED
    };

    StatePowerMode power_mode_{StatePowerMode::RESUMED};
    lcm::ILcmSocReset *soc_reset_{nullptr};
    ISelfAppStateManager &self_app_state_mgr_;
    fileop::FileOperationHelper file_op_helper_;
    PidCollector collector_;
    bool exm_done_{false};
    fds::IProcessFd &iprocfd_;
    
    friend Component; /*PRQA S 2107 ++ #RB_DEVIATION_PJ-W3_qacpp_2107*/
    friend ExmComponent; /*PRQA S 2107 ++ #RB_DEVIATION_PJ-W3_qacpp_2107*/
    friend SelfComponent; /*PRQA S 2107 ++ #RB_DEVIATION_PJ-W3_qacpp_2107*/
};

}  // namespace sm
}  // namespace prd

#endif // SYSMON_PIDTRACER_HPP_INCLUDED
