#include <string>
#include "utils/Try.hpp"

#include "factory/PowerModeReceiver.hpp"
#include "lcm_client/LcmClientCb.hpp"

#include "em/ExecutionManager.hpp"
#ifdef __QNX__
#include <secpol/secpol.h>
#endif

namespace prd
{

namespace em
{ 
ExecutionManager::ExecutionManager(node_parser::PrdCfgUtils &cfg_utils, utils::ITimeoutServer *timeout_server)
    : ISecurityPolicy()
    , cfg_utils_(cfg_utils)
    , em_worker_("exec_mgr")
    , toutserver(*timeout_server)
    , procfd_{}
    , execinfo_{}
    , process_manager_(cfg_utils, em_worker_, execinfo_, procfd_)
    , app_launcher_(em_worker_, process_manager_, toutserver)
    , shutdown_handler_{}
    , launcher_("launcher", app_launcher_, cfg_utils, shutdown_handler_)
    , slm_(cfg_utils, process_manager_, app_launcher_, procfd_, launcher_, shutdown_handler_)
    , pm_client_(lcm::PowerModeReceiver::Create())
    , lcm_client_(*pm_client_, new lcm::LcmClientCb(slm_))
{
    slm_.set_iresetsoc(&lcm_client_);

    launcher_.set_app_running_state_receiver(&slm_);
}

ExecutionManager::~ExecutionManager() noexcept
{
    const uint32_t unused = 0;
    static_cast<void>(unused);
}

bool ExecutionManager::init()
{
    bool r = false;
    r = app_launcher_.init(cfg_utils_.get_nodes(), launcher_);
    if (r == false) {
        PRD_Log(Severity::ERROR, "App Launcher init() failed");
        return r;
    }

    r = process_manager_.init(cfg_utils_.get_nodes());
    if (r == false) {
        PRD_Log(Severity::ERROR, "process driver init() failed");
        return r;
    }

    return true;
}

bool ExecutionManager::start()
{
    auto ignored = em_worker_.start();
    static_cast<void>(ignored);

    if (toutserver.start() != true)
    {
        PRD_Log(Severity::ERROR, "timeout server start failed");
        return false;
    }
    
    // INFO: if in monitor mode, as no child right now, waitid() will inmediately return -1
    // with errno set to ECHILD, and the default sleep time is 10ms which is too frequently
    // in monitor mode, set to 1s here to relieve the CPU
    if (cfg_utils_.is_first_time() == false) {
        process_manager_.set_sleep_time_when_no_spawn(1000);
    }
    
    if (process_manager_.start(app_launcher_, this) != true)
    {
        PRD_Log(Severity::ERROR, "prd start failed");
        return false;
    }

    ignored = launcher_.start();
    static_cast<void>(ignored);

    if (start_services() != true)
    {
        PRD_Log(Severity::ERROR, "EM user specialization start failed.");
        return false;
    }

    PRD_Log(Severity::INFO, "Ready to enter into monitor phase");
    if (slm_.start() != true)
    {
        PRD_Log(Severity::ERROR, "sysmon start failed");
        return false;
    }
    
    return true;
}

bool ExecutionManager::start_services()
{
    const auto ignored = slm_.init();
    static_cast<void>(ignored);

    slm_.monitor_potential_processes();

    // set default notifier to receive child process state after set_state completed.
    slm_.set_notifier(app_launcher_);

    slm_.add_crash_flag_for_self_nodes();

    // check which mode should enter
    PRD_Log(Severity::WARN, "start_services() first time running:%d", cfg_utils_.is_first_time());
    
#ifdef WORK_MODE_MONITOR_ONLY_ENABLED
    PRD_Log(Severity::WARN, "Force to enter into [monitor-only] mode");
#endif

    if (cfg_utils_.is_first_time()) {
        launcher_.start_transition();
        
    } else {
        // in monitor mode, remove all termination dependencies which are unable to distinguish whether app is terminated or never launched
        app_launcher_.remove_dependencies_on_oneshot_apps();

        // in monitor mode, all exm-nodes first be self-nodes managed as sibling processes
        slm_.hand_over_exm_nodes();
    }

    return true;
}

void ExecutionManager::cancel()
{
    if (is_cancelled_) {
        return;
    }
    PRD_Log(Severity::INFO, "ExecutionManager::cancel()");
    is_cancelled_ = true;
    em_worker_.exit(1);

    lcm_client_.cancel();

    TRY_MSG_AND_CONTINUE(slm_.cancel(), "slm cancel failed");

    TRY_MSG_AND_CONTINUE(launcher_.cancel(), "launcher cancel failed");

    TRY_MSG_AND_CONTINUE(process_manager_.cancel(), "process manager cancel failed");

    TRY_MSG_AND_CONTINUE(toutserver.cancel(), "toutserver cancel failed");
}

void ExecutionManager::wait_to_quit()
{
    PRD_Log(Severity::INFO, "ExecutionManager::wait_to_quit() before lcm client");
    lcm_client_.start();

    PRD_Log(Severity::INFO, "ExecutionManager::wait_to_quit() before shutdown handler");
    shutdown_handler_.wait_completion_notify();

    cancel();
}

void ExecutionManager::join()
{
    if (is_joined_) {
        return;
    }    
    PRD_Log(Severity::INFO, "ExecutionManager::join()");
    is_joined_ = true;

    const auto ignored = em_worker_.join();
    static_cast<void>(ignored);

    lcm_client_.join();

    PRD_Log(Severity::INFO, "ExecutionManager::join() before slm");

    if (slm_.join() != true)
    {
        PRD_Log(Severity::ERROR, "sysmon join failed");
    }

    PRD_Log(Severity::INFO, "ExecutionManager::join() before process manager");

    TRY_MSG_AND_CONTINUE(launcher_.join(), "launcher join failed");

    process_manager_.join();
    
    PRD_Log(Severity::INFO, "ExecutionManager::join() before toutserver");

    if (toutserver.join() != true)
    {
        PRD_Log(Severity::ERROR, "toutserver join failed");
    }
}

bool ExecutionManager::get_qnx_secpol(const char *secpolname, uint32_t &type_id)
{
    bool ret = true;
    // INFO: It is important to always open/read/close under the fd_guard,
    // so that the libsecpol internal file descriptor doesn't collide with
    // exm handling of file descriptors.
    if (true != procfd_.lock_fds()) {
        return false;
    }

#ifdef __QNX__
    do {
        secpol_file_t *fp = secpol_open(nullptr, 0);
        if (nullptr == fp) {
            ret = false;
            break;
        }
        type_id = secpol_get_type_id(fp, secpolname); /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
        if (SECPOL_INVALID_TYPE == type_id) { /*PRQA S 3604 ++ #RB_DEVIATION_PJ-W3_qacpp_3604*/
            ret = false;
            break;
        }
        if (nullptr != fp) {
            secpol_close(fp); /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
        }
    } while (false);
#endif

    if (true != procfd_.unlock_fds()) {
        return false;
    }

    return ret;
}

} // namespace em
} // namespace prd
