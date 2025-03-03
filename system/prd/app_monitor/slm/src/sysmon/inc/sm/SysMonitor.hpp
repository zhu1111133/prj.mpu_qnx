#ifndef SYSMON_SYSMONITOR_HPP_INCLUDED
#define SYSMON_SYSMONITOR_HPP_INCLUDED

#include "apl/IPidTracer.hpp"
#include "ILcmStateReceiver.hpp"

#include "sm/PidTracer.hpp"
#include "sm/ISelfTerminatedHandler.hpp"

#include "utils/PrdFdbus.h"

#include "fds/IProcessFd.hpp"

#include <string>
#include <functional>

namespace prd
{

namespace sh { class IShutdownSender; }
namespace lcm { class ILcmSocReset; }
class ISelfAppStateManager;

class ILauncher;

namespace sm
{
/// @brief helper class to monitor pids of servers.
class SysMonitor : public apl::IPidTracer, public lcm::ILcmStateReceiver
{
public:
    SysMonitor(
        node_parser::PrdCfgUtils &cfg_utils,
        prd::ISelfTerminatedHandler &handler,
        ISelfAppStateManager &self_app_state_mgr,
        fds::IProcessFd &proc_fd,
        ILauncher &launcher,
        sh::IShutdownSender &shutdown_sender);

    ~SysMonitor() noexcept override;

    SysMonitor(const SysMonitor& other) = delete;
    SysMonitor& operator=(const SysMonitor& other) = delete;

    void set_iresetsoc(lcm::ILcmSocReset *soc_reset);
    
    /// @brief create run flag
    /// @return 
    bool init();

    ///@brief start/cancel to monitor servers.
    bool start();
    bool cancel();
    bool join();

    /// @brief record prcocess state
    /// @param app_id 
    void set_running(AppInstId app_id) override;
    void set_terminated(AppInstId app_id) override;

    void monitor_potential_processes();

    /// @brief startup phase: enable default notificator after start/stop app process finished
    void set_notifier(IAppCrashedSetter &app_crashed_setter);

    /// @brief startup phase: in monitor mode, hand over all exm nodes to self node container managed 
    ///        as sibling processes
    void hand_over_exm_nodes();

    void add_crash_flag_for_self_nodes();

    /// @brief stop monitoring when requests
    void shutdown_prepare() override;
    void shutdown() override;

    void suspending() override;
    void resuming() override;

private:

    void post_task(std::function<void()> &&task);

    CBaseWorker main_worker_;
    
    PidTracer tracer_;
    sh::IShutdownSender &shutdown_sender_;
    bool quit_{false};
};

}  // namespace sm
}  // namespace prd

#endif // SYSMON_SYSMONITOR_HPP_INCLUDED
