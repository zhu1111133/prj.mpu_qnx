#include <unistd.h>
#include <functional>

#include "prd_node.hpp"

#include "log/Log.hpp"

#include "node_parser/PrdCfgUtils.hpp"

#include "apl/ISelfAppStateManager.hpp"

#include "IShutdownSender.hpp"

#include "sm/SysMonitor.hpp"

namespace prd
{
namespace sm
{

SysMonitor::SysMonitor(
    node_parser::PrdCfgUtils &cfg_utils,
    prd::ISelfTerminatedHandler &handler,
    ISelfAppStateManager &self_app_state_mgr,
    fds::IProcessFd &proc_fd,
    ILauncher &launcher,
    sh::IShutdownSender &shutdown_sender)
    : apl::IPidTracer()
    , lcm::ILcmStateReceiver()
    , main_worker_("slm")
    , tracer_(cfg_utils, launcher, handler, main_worker_, self_app_state_mgr, proc_fd)
    , shutdown_sender_(shutdown_sender)
{
    const auto ignored = main_worker_.start();
    static_cast<void>(ignored);
}

SysMonitor::~SysMonitor() noexcept
{
    const uint32_t unused = 0;
    static_cast<void>(unused);
}

bool SysMonitor::join()
{
    if (quit_) {
        return true;
    }

    PRD_Log(Severity::INFO, "SysMonitor::join() main_worker_ join");
    const auto ignored = main_worker_.join();
    static_cast<void>(ignored);

    quit_ = true;
    return true;
}

void SysMonitor::post_task(std::function<void()> &&task)
{
    const auto ignored = main_worker_.sendAsync(new GenericJob(std::move(task)));
    static_cast<void>(ignored);
}

void SysMonitor::set_iresetsoc(lcm::ILcmSocReset *soc_reset)
{
    tracer_.set_iresetsoc(soc_reset);
}

bool SysMonitor::init()
{
    tracer_.init();

    return true; 
}

void SysMonitor::monitor_potential_processes()
{
    tracer_.monitor_potential_processes();
}

void SysMonitor::set_notifier(IAppCrashedSetter &app_crashed_setter)
{
    tracer_.set_notifier(app_crashed_setter);
}

void SysMonitor::add_crash_flag_for_self_nodes()
{
    PRD_Log(Severity::INFO, "SysMonitor::add_crash_flag_for_self_nodes");

    tracer_.add_crash_flag_for_self_nodes();
}

void SysMonitor::hand_over_exm_nodes()
{
    PRD_Log(Severity::INFO, "SysMonitor::hand_over_exm_nodes");

    tracer_.hand_over_exm_nodes();
}

bool SysMonitor::start()
{
    tracer_.start_monitoring();

    return true;
}

bool SysMonitor::cancel()
{
    tracer_.stop_monitoring();

    main_worker_.exit(1);

    return true;
}

void SysMonitor::shutdown_prepare()
{
    auto action = [this] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {
        tracer_.do_shutdown();
    };
    post_task(action);
}

void SysMonitor::shutdown()
{    
    auto action = [this] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {
        shutdown_sender_.wakeup_shutdown_wait();
    };
    post_task(action);  
}

void SysMonitor::suspending()
{
    auto action = [this] () { tracer_.do_suspending(); }; /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    post_task(action);    
}

void SysMonitor::resuming()
{
    auto action = [this] () { tracer_.do_resuming(); }; /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    post_task(action);
}

void SysMonitor::set_terminated(AppInstId app_id)
{
    auto action = [this, app_id] () { const auto ignored = tracer_.do_set_terminated(app_id); static_cast<void>(ignored); };
    post_task(action);
}

void SysMonitor::set_running(AppInstId app_id)
{
    auto action = [this, app_id] () { const auto ignored = tracer_.do_set_running(app_id); static_cast<void>(ignored); }; /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    post_task(action);    
}

}  // namespace sm
}  // namespace prd
