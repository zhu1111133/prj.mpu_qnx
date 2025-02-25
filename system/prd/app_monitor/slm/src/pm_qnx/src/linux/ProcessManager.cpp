#include <unistd.h>
#include <grp.h>

#include <string>

#include "prd_node.hpp"

#include "prd/linux/ProcessManager.hpp"
#include "utils/SchedulingParameters.hpp"
#include <sched.h>

namespace prd
{
namespace pm
{
ProcessManager::ProcessManager(
    node_parser::PrdCfgUtils &cfg_utils,
    CBaseWorker &em_worker,
    IExecInfo &iexecinfo,
    fds::IProcessFd& proc_fd)
    : ProcessManagerBase::ProcessManagerBase(cfg_utils, em_worker, iexecinfo, proc_fd)
{
    if (nullptr == getcwd(&slm_dir_[0], MAX_DIR_SIZE)) {
        PRD_Log(Severity::ERROR, "ProcessManager() - getting cwd of slm failed");
        slm_dir_[0] = '\0';
    }
}

bool ProcessManager::init(const node_parser::Nodes &root_nodes)
{
    return iexecinfo_.init(root_nodes);
}

bool ProcessManager::handlefile_and_fork(spawn_param &spawn_parameters, bool is_report)
{
    bool ret = true;
    const pid_t childpid = fork();
    if (childpid < 0)
    {
        // fork failed
        PRD_Log(Severity::ERROR,"handlefile_and_fork, fork failed with error: %s, errno='%d'", strerror(errno), errno);
        ret = false;
    }
    else if (childpid == 0)
    {
        // Note: start to init child process,like gid, pid
        init_child_and_exec(spawn_parameters);
    }
    else
    {
        // switch groups back for prd
        const auto size = static_cast<int32_t>(exm_credentials_.get_glist().size());
        if (0 != setgroups(size, exm_credentials_.get_glist().data())) {
            const int32_t local_errno = errno;  /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
            PRD_AppLog(Severity::ERROR, spawn_parameters.app_id, "setgroups() failed with errno='%d'", local_errno);
            return false;
        }

        // father:  spawn success
        PRD_Log(Severity::DEBUG, "spawn() successful for appId %d", spawn_parameters.app_id);
        // restore
        if (0 != chdir(&slm_dir_[0])) {
            PRD_Log(Severity::ERROR, "handlefile_and_fork() - changing working directory '%s' failed with errno='%d'",
                &slm_dir_[0],
                errno); /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
            return false;
        }

        if (true != iexecinfo_.set_pid(spawn_parameters.app_id, childpid)) {
            PRD_Log(Severity::ERROR, "handlefile_and_fork() - set_pid(%d, %d) failed",
                static_cast<int32_t>(spawn_parameters.app_id),
                childpid);
            return false;
        }
        if (!is_report) {
            state_reporter_.report_state_running(spawn_parameters.app_id);
        }
    }

    return ret;
}

void ProcessManager::init_child_and_exec(spawn_param &spawn_parameters)
{

    // Set GID
    if (0 != setgid(spawn_parameters.instattr.get_gid()))
    {
        // ERROR! Could not set gid
        PRD_Log(Severity::ERROR, "spawn() - Could not set gid for the child process");
        exit(EXIT_FAILURE);
    }

    // Set UID
    if (0 != setuid(spawn_parameters.instattr.get_uid()))
    {
        // ERROR! Could not set uid
        PRD_Log(Severity::ERROR, "spawn() - Could not set uid for the child process");
        exit(EXIT_FAILURE);
    }

    // Set the child's PGID to be equal to its PID
    if (0 != setpgid(0, getpid()))
    {
        PRD_Log(Severity::ERROR, "spawn() - failed to set PGID of child process");
        exit(EXIT_FAILURE);
    }

    // Set CPU affinity
    {
        // cpu_set_t: Its a bitset where each bit represents a CPU.
        cpu_set_t cpuset;
        // CPU_ZERO: This macro initializes the CPU set to the empty set.
        /* RULECHECKER_comment(2, 1, check_plain_char_usage, "Since external libraries implicitly cast type char to type int.", true) */
        /* RULECHECKER_comment(1, 1, check_function_return_unused, "Cannot get the return value from external library", true) */
        CPU_ZERO(&cpuset);

        const uint32_t newCPUMaskU32 = spawn_parameters.instattr.get_cpumask();
        const uint32_t maxbit = static_cast<uint32_t>(sizeof(uint32_t) * 8UL);
        for (uint32_t bit = 0U; bit < maxbit; bit++)
        {
            if (newCPUMaskU32 & static_cast<uint32_t>(1UL << bit))
            {
                /* RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "This is the definition provided by the OS and therefore deviates.", true) */
                /* RULECHECKER_comment(1, 1, check_c_style_cast, "This is the definition provided by the OS and does a C-style cast.", true) */
                CPU_SET(bit, &cpuset);
            }
        }

        if (0 != sched_setaffinity(0, sizeof(cpuset), &cpuset))
        {
            // ERROR! Could not set affinity
            PRD_Log(Severity::ERROR, "spawn() - failed to set CPUMASK");
            exit(EXIT_FAILURE);
        }
    }
    // Set current working directory for child
    if (0 != chdir(spawn_parameters.current_working_dir.c_str()))
    {
        PRD_Log(Severity::ERROR, "spawn() - chdir() failed");
        exit(EXIT_FAILURE);
    }

    if (!scoped_set_groups(spawn_parameters))
    {
        PRD_Log(Severity::ERROR, "scoped_set_groups() -  set groups failed"); 
        exit(EXIT_FAILURE);
    }

    std::string exe_path{"./"};
    exe_path += spawn_parameters.argv[0];

    const auto lambda = [this, &exe_path, &spawn_parameters] () -> void /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {

        // INFO: if posix_spawn() fails because of a "bad file descriptor" (EBADF), we retry to
        // call it up to 20 times. This may happen if an operation is made on a file
        // descriptor that is not under the controll of the prd, e.g. from another library.
        // This approach is recommended by QNX, see also:
        // http://www.qnx.com/developers/docs/7.0.0/#com.qnx.doc.neutrino.lib_ref/topic/p/posix_spawn.html
        constexpr uint32_t TRIALS = 20U;
        uint32_t trials = 0U;

        while (trials < TRIALS) {
            execve(exe_path.c_str(), const_cast<char**>(spawn_parameters.argv), const_cast<char**>(spawn_parameters.environ));
            PRD_Log(Severity::ERROR, "spawn() - execve() failed, errno: %d, err message is %s", errno,  strerror(errno));
            ++trials;
            usleep(200000);
        }
        exit(EXIT_FAILURE);
    };

    scoped_set_process_limits(spawn_parameters.instattr.get_process_limits());

    lambda();
    
}

bool ProcessManager::spawn(AppInstId app_id, bool is_report)
{
    if (app_id == AppInstId::INVALID) {
        return false; /*PRQA S 2880 ++ #RB_DEVIATION_PJ-W3_qacpp_2880*/
    }
    
    // arg[0] + arguments[0..N] + nullptr
    const char* argv[prd::MAX_ARGUMENTS + 2U]; /*PRQA S 2410 ++ #RB_DEVIATION_PJ-W3_qacpp_2410*/
    auto ignored = std::memset(argv, 0, sizeof(argv)); /*PRQA S 3840 ++ #RB_DEVIATION_PJ-W3_qacpp_3840*/ /*PRQA S 5017 ++ #RB_DEVIATION_PJ-W3_certcppcm_5017*/
    static_cast<void>(ignored);

    const char* envp[prd::MAX_EFFECTIVE_ENV_VARIABLES + 1U];
    ignored = std::memset(envp, 0, sizeof(envp)); /*PRQA S 3840 ++ #RB_DEVIATION_PJ-W3_qacpp_3840*/ /*PRQA S 5017 ++ #RB_DEVIATION_PJ-W3_certcppcm_5017*/
    static_cast<void>(ignored);

    spawn_param spawn_parameters{};
    spawn_parameters.app_id = app_id;
    spawn_parameters.argv = argv;
    spawn_parameters.environ = envp;
    
    if (true != fill_parameters(spawn_parameters)) {
        PRD_Log(Severity::ERROR, "fill_parameters failed");
        return false;
    }

    if(spawn_parameters.argv[0] != nullptr) { /*PRQA S 2839 ++ #RB_DEVIATION_PJ-W3_qacpp_2839*/
        // support argv in name or absolute path mode
        const char* exec_name = const_cast<char*>(spawn_parameters.argv[0]);
        const char* lastSlash = std::strrchr(exec_name, '/'); /*PRQA S 5029 ++ #RB_DEVIATION_PJ-W3_certcppcm_5029*/
        if (nullptr == lastSlash) {
            PRD_Log(Severity::ERROR, "cant fetch name from executable path!");
        } else {
            spawn_parameters.argv[0] = (&lastSlash[1]);
        }
    }

    // lock fds AMAP to relieve conflicts when spawning.
    if (true != iprocfd_.lock_fds()) {
        return false;
    }

    const bool ret = handlefile_and_fork(spawn_parameters, is_report);

    // unlock FDS
    if (true != iprocfd_.unlock_fds()) {
        return false;
    }
    return ret;
}

bool ProcessManager::terminate(AppInstId app_id)
{
    return send_signal(app_id, SIGTERM);
}

bool ProcessManager::terminate_forced(AppInstId app_id)
{
    return send_signal(app_id, SIGKILL);
}

bool ProcessManager::postspawn_config_and_continue(AppInstId app_id)
{
    const pid_t process_id = iexecinfo_.get_pid(app_id);
    if (process_id == -1) {
        return false;
    }

    TRY(send_signal(app_id, SIGCONT));

    return true;
}

bool ProcessManager::register_pid_for_self_app(AppInstId app_id, pid_t pid)
{
    if (true != iexecinfo_.set_pid(app_id, pid)) {
        PRD_Log(Severity::ERROR, "register_pid_for_other_app() - set_pid(%d, %d) failed", static_cast<int32_t>(app_id), pid);
        return false;
    }

    return true;
}

void ProcessManager::scoped_set_process_limits(const utils::ProcessLimits &plimits)
{
    const ProcessLimitDriver limitDriver;
    utils::ProcessLimits elimits;

    if(!limitDriver.get_process_limits(elimits))
    {
        PRD_Log(Severity::ERROR, "scoped_set_process_limits() - Failed to get slm process limits");
    }

    if(!limitDriver.set_process_limits(plimits))
    {
        PRD_Log(Severity::ERROR, "scoped_set_process_limits() - Failed to set process limits");
    }

    if(limitDriver.set_process_limits(elimits))
    {
        PRD_Log(Severity::ERROR, "scoped_set_process_limits() - Failed to restore slm process limits");
    }
}

bool ProcessManager::scoped_set_groups(spawn_param &spawn_parameters)
{
    bool result = true;

    utils::Credentials::Groups &groups = spawn_parameters.instattr.get_glist();
    
    if (groups.size() != 0) {
        const auto size = static_cast<int32_t>(groups.size());
        if (0 != setgroups(size, groups.data())) {
            const int32_t local_errno = errno;  /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
            PRD_AppLog(Severity::ERROR, spawn_parameters.app_id, "setgroups() failed with errno='%d'", local_errno);
            result = false;
        }
    }
    return result;
}

} // namespace pm
} // namespace prd
