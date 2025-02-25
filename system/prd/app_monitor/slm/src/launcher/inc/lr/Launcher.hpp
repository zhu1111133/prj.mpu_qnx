#ifndef LAUNCHER_HPP_INCLUDED
#define LAUNCHER_HPP_INCLUDED
#include <map>

#include "apl/IAppInstanceLauncher.hpp"
#include "apl/IAppInstanceLauncherNotificator.hpp"

#include "utils/AppInstStatus.hpp"

#include "lr/ILauncher.hpp"
#include "node_parser/PrdCfgUtils.hpp"

#include "utils/PrdFdbus.h"

namespace prd
{
enum class LauncherState : int8_t
{
    OFF,
    IN_TRANSITION,
    ERROR
};

namespace apl { class IPidTracer; }
namespace sh { class IShutdownSender; }

namespace lr
{
static constexpr uint64_t CRASH_TIME_SPAN = 1000 * 60 * 60U;

class Launcher : public ILauncher, public IAppInstanceLauncherNotificator
{
public:
    Launcher(
        const std::string &name,
        IAppInstanceLauncher &app_launcher,
        node_parser::PrdCfgUtils &cfg_utils,
        sh::IShutdownSender &shutdown_sender,
        uint64_t crash_time_span = CRASH_TIME_SPAN);
    ~Launcher() noexcept override;

    Launcher(const Launcher &other) = delete;
    Launcher& operator=(const Launcher& other) = delete;

    bool start();
    bool join();
    bool cancel();

    void start_transition();
    void restart_apps(AppInstId app_id) override;
    void remove_from_launcher(AppInstId app_id) override;

    void set_app_running_state_receiver(apl::IPidTracer *tracer);

    void cancel_pending_apps(const AppInstIds &extra_appids) override;

private:
    void app_status_changed(AppInstId app_id, AppInstStatus app_status) override;
    void set_state_internal(
        const AppInstIds &old_appids,
        const AppInstIds &new_appids);

    struct AppLaunchState
    {
        AppInstId app_id;
        bool transmitted;
    };
    using AppLaunchStateList = std::vector<AppLaunchState>;

    enum class TransitionSubState : uint8_t
    {
        NOT_IN_TRANSITION = 0,
        STOP_APPIDS = 1,
        WAIT_STOP_APPIDS = 2,
        START_APPIDS = 3,
        WAIT_START_APPIDS = 4
    };

    struct AppInstanceRestartDetails
    {
        int32_t restarts_left;
        bool will_restart;
        explicit AppInstanceRestartDetails(int32_t left = 0, bool restart = false)
            : restarts_left(left)
            , will_restart(restart) {}        
    };

    void build_app_actions(const AppInstIds &old_appids, const AppInstIds &new_appids);

    bool process_state_transtition();

    void build_stop_app_actions(const AppInstIds &old_appids);
    void build_start_app_actions(const AppInstIds &new_appids);

    void add_expected_start_actions(AppInstId app_id);
    void add_expected_stop_actions(AppInstId app_id);

    bool is_in_expected_start_actions(AppInstId app_id) const;


    // WARN: don't call in foreach loop, or expected_actions will work abnormally
    static void fulfill_expected_action(AppInstId app_id, AppLaunchStateList &expected_actions);
    void fulfill_invalid_start_actions();

    void finish_transition_if_possible();

    bool handle_app_status_change(AppInstId app_id, AppInstStatus app_status);
  
    bool get_app_restarts_left(AppInstId app_id, int32_t &restarts_left);

    bool restart_is_available(AppInstId app_id);

    void decrease_available_restarts(AppInstId app_id);

    /// @brief used to flag cancelled apps whose dependencies can never be satisfied
    ///        or app without restart policy but in restart process chain crashed
    /// @param app_id 
    void eliminate_available_restarts(AppInstId app_id);

    bool is_flagged_for_restart(AppInstId app_id);

    void flag_for_restart(AppInstId app_id);

    void unflag_for_restart(AppInstId app_id);

    void post_task(std::function<void()> &&task);

    /// @brief resolvers are divided into 2 parts, stateless or session, A->B
    ///        if B crashed, for stateless case, A still running
    ///        for session one, A will be stopped before B restart, A will be started after
    ///        B successfully start up. 
    ///        only collect those resolvers which are not stateless and are still alive
    ///        to generate the restart chain
    /// @param root used to define where all the resolvers are collected from
    /// @param[out] app_ids
    void collect_session_resovlers_recursively(AppInstId root, AppInstIds &app_ids);

    void reset_restart_attempts_if_timespan_exceeds_threshold(AppInstId app_id);
    struct CrashAppInfo
    {
        int32_t attempts{0};
        uint64_t time_ms{0};
        bool in_use{false};
    };
    typedef std::map<AppInstId, CrashAppInfo> CrashAppInfos;
    CrashAppInfos crash_app_infos_{};
    uint64_t crash_time_span_;

    node_parser::PrdCfgUtils &cfg_utils_;
    IAppInstanceLauncher &app_launcher_;
    apl::IPidTracer *tracer_{nullptr};
    LauncherState current_state_;
    AppLaunchStateList expected_start_appids_{};
    AppLaunchStateList expected_stop_appids_{};
    TransitionSubState transition_sub_state_;
    
    std::map<AppInstId, AppInstanceRestartDetails> restart_details_{};
    CBaseWorker launch_worker_;
    bool in_shutdown_{false};
    sh::IShutdownSender &shutdown_sender_;
};

} // namespace lr
} // namespace prd

#endif
