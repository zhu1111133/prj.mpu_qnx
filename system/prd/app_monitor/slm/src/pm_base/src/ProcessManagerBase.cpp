#include <unistd.h>
#include <spawn.h>
#include <sys/wait.h>

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <algorithm>
#include <sstream>
#include <string>
#include <array>

#include "pm_base/IExecInfo.hpp"
#include "pm_base/ProcessManagerBase.hpp"
#include "utils/Try.hpp"

namespace prd
{
namespace pm
{
ProcessManagerBase::ProcessManagerBase(
    node_parser::PrdCfgUtils &cfg_utils,
    CBaseWorker &em_worker,
    IExecInfo &execinfo,
    fds::IProcessFd &iprocfd)
    : IExecutor()
    , IThread()
    , ISelfTerminatedHandler()
    , cfg_utils_(cfg_utils)
    , em_worker_(em_worker)
    , iexecinfo_(execinfo)
    , state_reporter_()
    , iprocfd_(iprocfd)
{
}

bool ProcessManagerBase::fill_parameters(spawn_param &spawn_parameters)
{
    auto& root_nodes = cfg_utils_.get_nodes();

    const uint32_t index = static_cast<uint32_t>(spawn_parameters.app_id);
    // check that out of bounds access
    if (index >= root_nodes.size()) {
        return false;
    }

    spawn_parameters.command = root_nodes[index].command;
    const auto pos = root_nodes[index].command.rfind('/');
    if (pos == std::string::npos) {
        PRD_Log(Severity::ERROR, "fill_parameters() - no absolute path[%s]", root_nodes[index].command.c_str());
        return false;
    }
    // pos+1 means string number here
    // -  0  : "/"
    // - !0  : "/bin/"
    spawn_parameters.current_working_dir = root_nodes[index].command.substr(0, pos+1);

    // INFO: command to be arg[0]
    spawn_parameters.arguments.push_back(root_nodes[index].command);
    for (auto& argument : root_nodes[index].arguments) {
        spawn_parameters.arguments.push_back(argument);
    }

    uint32_t i = 0;
    for (auto& argument : spawn_parameters.arguments) {
        spawn_parameters.argv[i] = argument.c_str();
        ++i;
    }
    spawn_parameters.argv[i] = nullptr;

    spawn_parameters.env_vars = root_nodes[index].env_vars;
    
    i = 0;
    for (auto& env_var : spawn_parameters.env_vars) {
        spawn_parameters.environ[i] = env_var.c_str();
        ++i;
    }
    spawn_parameters.environ[i] = nullptr;

    const auto ignored = cfg_utils_.get_exec_attrs(spawn_parameters.app_id, spawn_parameters.instattr);
    static_cast<void>(ignored);

    return true;
}

bool ProcessManagerBase::set_scheduling_params()
{
    const int32_t scheduling_policy = sched_getscheduler(0);
    if (-1 == scheduling_policy) {
        return false;
    }

    sched_param sched_prio;
    if (0 != sched_getparam(0, &sched_prio)) {
        return false;
    }

    return exm_sched_param_.set_scheduling_parameters(scheduling_policy, sched_prio.sched_priority);
}

bool ProcessManagerBase::start(apl::IProcess &iprocess, utils::ISecurityPolicy *secpol)
{
    constexpr uint32_t MAX_SUPPLEMENTARY_GROUPS = 384U;
    if (sysconf(_SC_NGROUPS_MAX) < static_cast<int64_t>(MAX_SUPPLEMENTARY_GROUPS)) {
        return false;
    }

    std::array<gid_t, MAX_SUPPLEMENTARY_GROUPS> glist;
    const int32_t ngroups = getgroups(static_cast<int32_t>(glist.size()), glist.data()); /*PRQA S 3000 ++ #RB_DEVIATION_PJ-W3_qacpp_3000*/
    if (ngroups < 0) {
        return false;
    }

    exm_credentials_.set_credentials(getuid(), getgid(), ngroups, glist.data());

    const auto result = set_scheduling_params();
    if (result != true) {
        return false;
    }
    
    secpol_ = secpol;

    char const* const name = "term_tracker";
    if (termination_tracker_.create(*this, name) != true) {
        return false;
    }

    state_reporter_.start(iprocess);

    return true;
}

void ProcessManagerBase::join()
{
    const auto ignored = termination_tracker_.join();
    static_cast<void>(ignored);

    is_quit_ = false;

    state_reporter_.join();

}

bool ProcessManagerBase::cancel()
{
    bool ret = true;

    if (is_quit_ == false) {
        is_quit_ = true;
        // waitid() will block the join() if any child exists
        // enable cancellation point function
        const auto ignored = termination_tracker_.cancel();
        static_cast<void>(ignored);
    } else {
        ret = false;
    }

    state_reporter_.cancel();

    return ret;
}

void ProcessManagerBase::set_sleep_time_when_no_spawn(uint32_t ms_time)
{
    const auto ignored = no_child_sleep_time_.set(ms_time);
    static_cast<void>(ignored);
}

void ProcessManagerBase::routine()
{
    siginfo_t info;

    do {
        if (waitid(P_ALL, 0, &info, WEXITED) == -1) {
            // WARN: DO NOT use Log here as errno may be changed which is used in `if (ECHILD == errno)`,
            // which will finally quit the thread unexpectly.
            // PRD_Log(Severity::ERROR, "ProcessManagerBase::routine() - waitid, errno:%d", errno);

            // check if any PRD started instance is currently running.
            if (ECHILD == errno) { /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
                if (true != no_child_sleep_time_.relative_sleep()) {
                    PRD_Log(Severity::ERROR, "child termination track - error while sleeping");
                    if (errno != EINTR)
                    {
                        return;
                    }
                }
            } else {
                const int32_t local_errno = errno; /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
                PRD_Log(Severity::ERROR, "child termination track - waitid error:%d", local_errno);                          
                return;
            }

            continue;
        }
        
        // signal number must be SIGCHLD
        if (SIGCHLD != info.si_signo) {
            PRD_Log(Severity::ERROR, "child termination track - (SIGCHLD != info.si_signo): %d", info.si_signo);
            continue;
        }

        // si_code must be related to termination
        if ((CLD_STOPPED == info.si_code) || (CLD_CONTINUED == info.si_code)) {
            PRD_Log(Severity::ERROR, "child termination track - (CLD_STOPPED || CLD_CONTINUED)");
            continue;
        }

        // child died and need to handle
        handle_termination(info);
    } while (!is_quit_);
}

void ProcessManagerBase::handle_termination(const siginfo_t &info)
{
    auto action = [this, info] ()  /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {
        const AppInstId app_id = iexecinfo_.get_appid(info.si_pid);
        if (app_id == AppInstId::INVALID) {
            PRD_Log(Severity::ERROR, "handle_termination() - invalid app_id"); /*PRQA S 2880 ++ #RB_DEVIATION_PJ-W3_qacpp_2880*/
            return;
        }

        state_reporter_.report_state_terminating(app_id);

        apl::IProcess::AppTermState term_state = apl::IProcess::AppTermState::TERM_FAILURE; 

        if (EXIT_SUCCESS == info.si_status) {
            term_state = apl::IProcess::AppTermState::TERM_SUCCESS;
        } else if (SIGTERM == info.si_status) {
            term_state = apl::IProcess::AppTermState::TERM_SUCCESS;
        } else {
            term_state = apl::IProcess::AppTermState::TERM_FAILURE;
        }

        TRY_MSG_AND_CONTINUE(iexecinfo_.reset_pid(app_id), "handle_termination() - reset_pid() failed");

        state_reporter_.report_state_terminated(app_id, term_state);
        
        print_child_termination_info(app_id, info);
    };

    const auto ignored = em_worker_.sendAsync(new GenericJob(std::move(action)));
    static_cast<void>(ignored);
}

void ProcessManagerBase::handle_self_termination(AppInstId app_id)
{
    auto action = [this, app_id] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {    
        if (app_id == AppInstId::INVALID) {
            PRD_Log(Severity::ERROR, "handle_self_termination() - invalid app_id"); /*PRQA S 2880 ++ #RB_DEVIATION_PJ-W3_qacpp_2880*/
            return;
        }

        state_reporter_.report_state_terminating(app_id);  

        TRY_MSG_AND_CONTINUE(iexecinfo_.reset_pid(app_id), "handle_self_termination() - reset_pid() failed");

        state_reporter_.report_state_terminated(app_id, apl::IProcess::AppTermState::TERM_FAILURE);
    };

    const auto ignored = em_worker_.sendAsync(new GenericJob(std::move(action)));    
    static_cast<void>(ignored);
}

bool ProcessManagerBase::send_signal(AppInstId app_id, int32_t signo)
{
    if (app_id == AppInstId::INVALID) {
        PRD_Log(Severity::ERROR, "send_signal() - Invalid parameters for app_id=%u", static_cast<uint32_t>(app_id)); /*PRQA S 2880 ++ #RB_DEVIATION_PJ-W3_qacpp_2880*/
        return false;
    }

    const pid_t pid = iexecinfo_.get_pid(app_id);
    if (pid == -1) {
        return false;
    }

    if (0 != kill(pid, signo)) {
        // INFO: when kill() is made to an application which is already terminated, no error
        // should be reported. The direct way to know this is by getting the current state. But the
        // decision was to not let the get_state() interface spread to many sub-components. so a
        // workaround is to use ESRCH.
        // errno ESRCH is checked for validating the case when kill() is made to an app which is already terminated.           
        if (errno != ESRCH) { /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
            PRD_AppLog(prd::Severity::ERROR, app_id, "send_signal() - not able to retrieve pid, errno=%d", errno); /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
            return false;
        }
    }

    return true;
}

static const std::map<int32_t, std::string> codes
{
    {CLD_EXITED,        "CLD_EXITED - Child has exited"},
    {CLD_KILLED,        "CLD_KILLED - Child has terminated abnormally and did not create a core file"},
    {CLD_DUMPED,        "CLD_DUMPED - Child has terminated abnormally and created a core file"},
    {CLD_TRAPPED,       "CLD_TRAPPED - Traced child has trapped"},
    {CLD_STOPPED,       "CLD_STOPPED - Child has stopped"},
    {CLD_CONTINUED,     "CLD_CONTINUED - Stopped child has continued"},
};
void ProcessManagerBase::print_child_termination_info(AppInstId app_id, const siginfo_t &sig_info)
{
    // INFO: print KEY info here to indicate that why process crashed
    // if sibling process crashed, si_signo will be -1, only EM child process has error info
    if (sig_info.si_signo != SIGCHLD) {
        return;
    }

    // if exit(0), consider it as normal and not print out
    if (sig_info.si_code == CLD_EXITED && sig_info.si_status == EXIT_SUCCESS) {
        return;
    }
      
    const auto iter = std::find_if(codes.begin(), codes.end(), 
        [&sig_info](const std::pair<int32_t, std::string> &pair) -> bool { return pair.first == sig_info.si_code; }); /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/

    std::ostringstream format;
    std::string code;
    if (iter == codes.end()) {
        format << sig_info.si_code << ": unknown code";
        code = format.str();
    } else {
        code = iter->second;
    }

    format.clear();
    // INFO: treat exit 0 / signal SIGTERM as normal exit, log severity changes from ERROR to INFO
    // to support process chain restart, or the terminated information from the chain will distract
    // us when log is tagged in ERROR
    bool normal_exit = true;
    if (sig_info.si_code == CLD_EXITED) {
        format << "exit status:" << sig_info.si_status;
    } else {
        format << "received signo:" << sig_info.si_status;
        if (sig_info.si_status != SIGTERM) {
            normal_exit = false;
        }        
    }
    const std::string status = format.str(); /*PRQA S 2976 ++ #RB_DEVIATION_PJ-W3_qacpp_2976*/

    const Severity log_severity = (normal_exit == true) ? Severity::INFO : Severity::ERROR;
    PRD_AppLog(log_severity, app_id, "SUMMARY: pid:%d terminated, reason: %s, errno:%d, %s", 
        sig_info.si_pid, 
        code.c_str(),
        sig_info.si_errno,
        status.c_str());
}


}
} // namespaces
