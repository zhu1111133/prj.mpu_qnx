#include <unistd.h>
#include <grp.h>

#include <string>
#include <array>

#include "prd_node.hpp"

#include "prd/qnx/ProcessManager.hpp"
#include "utils/SchedulingParameters.hpp"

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
    if (nullptr == getcwd(&exm_dir_[0], MAX_DIR_SIZE)) {
        PRD_Log(Severity::ERROR, "ProcessManager() - getting cwd of exm failed");
        exm_dir_[0] = '\0';
    }
}

bool ProcessManager::init(const node_parser::Nodes &root_nodes)
{
    return iexecinfo_.init(root_nodes);
}

bool ProcessManager::set_spawn_attributes_security(posix_spawnattr_t &spawn_attributes, const utils::ExecInstanceAttr &inst_attributes)
{
    uint32_t flags = 0U;
    const std::string &sec_pol_name = inst_attributes.get_qnx_secpol_type_name();
    if (0 != posix_spawnattr_getxflags(&spawn_attributes, &flags)) {
        return false;
    }
    flags |= static_cast<uint32_t>(POSIX_SPAWN_EXPLICIT_CPU);
    flags |= static_cast<uint32_t>(POSIX_SPAWN_SETCRED);
    if (!sec_pol_name.empty()) {
        flags |= static_cast<uint32_t>(POSIX_SPAWN_SETTYPEID);
    }
    if (0 != posix_spawnattr_setxflags(&spawn_attributes, flags)) {
        return false;
    }

    if (0 != posix_spawnattr_setrunmask(&spawn_attributes, inst_attributes.get_cpumask())) {
        return false;
    }

    if (0 != posix_spawnattr_setcred(&spawn_attributes, inst_attributes.get_uid(), inst_attributes.get_gid())) {
        return false;
    }

    if (sec_pol_name.empty()) {
        // no error, no secpol configured for this process
        return true;
    }

    if (nullptr == secpol_) {
        PRD_Log(Severity::ERROR, "set_spawn_attributes_security - secpol_ is null");
        return false;
    }

    uint32_t type_id = 0U;
    if (true != secpol_->get_qnx_secpol(sec_pol_name.c_str(), type_id)) {

        PRD_Log(Severity::ERROR, "set_spawn_attributes_security - get_qnx_secpol() failed for sec_pol_name='%s'", sec_pol_name.c_str());
        // treat it as OK to continue to spawn process
        return true;
    }

    if (0 != posix_spawnattr_settypeid(&spawn_attributes, type_id)) {
        PRD_Log(Severity::ERROR, "set_spawn_attributes_security - posix_spawnattr_settypeid() failed");
        // treat it as OK to continue to spawn process
        return true;
    }
    return true;
}

bool ProcessManager::set_spawn_attributes(posix_spawnattr_t &spawn_attributes, const utils::ExecInstanceAttr &inst_attributes)
{
    if (0 != posix_spawnattr_init(&spawn_attributes)) {
        return false;
    }

    // Get the scheduling parameter and policy

    utils::SchedulingParameters schedulingParam;
    inst_attributes.get_scheduling_parameters(schedulingParam);
    if (true != schedulingParam.is_scheduling_configured()) {
        // No scheduling parameters configured for this process, use the default parameters
        schedulingParam = exm_sched_param_;
    }

    if (0 != posix_spawnattr_setschedparam(&spawn_attributes, schedulingParam.get_scheduling_priority())) {
        return false;
    }

    if (0 != posix_spawnattr_setschedpolicy(&spawn_attributes, schedulingParam.get_scheduling_policy())) {
        return false;
    }

    // set the pgid same as child pid
    if (0 != posix_spawnattr_setpgroup(&spawn_attributes, 0)) {
        return false;
    }

    // set the spawn attribute flags
    uint32_t flags = 0U;
    if (0 != posix_spawnattr_getxflags(&spawn_attributes, &flags)) {
        return false;
    }
    flags |= (static_cast<uint32_t>(POSIX_SPAWN_SETSCHEDULER)
             | static_cast<uint32_t>(POSIX_SPAWN_SETPGROUP)
             | static_cast<uint32_t>(POSIX_SPAWN_HOLD));

    if (0 != posix_spawnattr_setxflags(&spawn_attributes, flags)) {
        return false;
    }

    if (true != set_spawn_attributes_security(spawn_attributes, inst_attributes)) {
        return false;
    }

    return true;
}

bool ProcessManager::spawn_process_atomically(
    spawn_param &spawn_parameters,
    posix_spawnattr_t &attr,
    posix_spawn_file_actions_t &fa)
{
    // argv[0] is the executable name which won't be empty at any case
    if (spawn_parameters.arguments.empty()) {
        PRD_Log(Severity::ERROR, "spawn_process_atomically - argv[0] is NULL");
        return false;
    }

    int32_t result = chdir(spawn_parameters.current_working_dir.c_str());
    if (result != 0) {
        PRD_Log(Severity::ERROR, "spawn_process_atomically() - changing working directory '%s' failed with errno='%d'",
            spawn_parameters.current_working_dir.c_str(),
            errno); /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
        return false;
    }
    
    pid_t childpid = 0;
    std::string exe_path{"./"};
    exe_path += spawn_parameters.argv[0];

    auto lambda = [this, &childpid, &exe_path, &fa, &attr, &spawn_parameters] () -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {
        return scoped_set_groups(spawn_parameters, [this, &childpid, &exe_path, &fa, &attr, &spawn_parameters] () -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 3722 ++ #RB_DEVIATION_PJ-W3_qacpp_3722*/
            {
                // INFO: if posix_spawn() fails because of a "bad file descriptor" (EBADF), we retry to
                // call it up to 20 times. This may happen if an operation is made on a file
                // descriptor that is not under the controll of the prd, e.g. from another library.
                // This approach is recommended by QNX, see also:
                // http://www.qnx.com/developers/docs/7.0.0/#com.qnx.doc.neutrino.lib_ref/topic/p/posix_spawn.html
                constexpr uint32_t TRIALS = 20U;

                auto spawn_error = robust_call(TRIALS, [&childpid, &exe_path, &fa, &attr, &spawn_parameters] () -> SpawnState /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 3722 ++ #RB_DEVIATION_PJ-W3_qacpp_3722*/
                    {
                        auto spawn_rv = posix_spawn(&childpid, exe_path.c_str(), &fa, &attr,  /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
                            const_cast<char**>(spawn_parameters.argv), /*PRQA S 3066 ++ #RB_DEVIATION_PJ-W3_qacpp_3066*/
                            const_cast<char**>(spawn_parameters.environ)); /*PRQA S 3066 ++ #RB_DEVIATION_PJ-W3_qacpp_3066*/

                        if (0 != spawn_rv) {
                            if(errno == EBADF) { /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
                                PRD_Log(prd::Severity::ERROR, "spawn_process_atomically() - posix_spawn() call BUSY");
                                return SpawnState::BUSY;
                            }
                            return SpawnState::FAIL;
                        }
                        return SpawnState::OK;
                    });

                if (spawn_error != SpawnState::OK) {
                    PRD_Log(prd::Severity::ERROR,
                        "spawn_process_atomically() - posix_spawn() for app_id = %d and path = %s failed with errno='%d'",
                        static_cast<int32_t>(spawn_parameters.app_id),
                        exe_path.c_str(),
                        errno); /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
                    return false;
                }

                return true;
            });
    };
    
    TRY(scoped_set_process_limits(spawn_parameters.instattr.get_process_limits(), lambda));

    // restore
    if (0 != chdir(&exm_dir_[0])) {
        PRD_Log(Severity::ERROR, "spawn_process_atomically() - changing working directory '%s' failed with errno='%d'",
            &exm_dir_[0],
            errno); /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
        return false;
    }

    if (true != iexecinfo_.set_pid(spawn_parameters.app_id, childpid)) {
        PRD_Log(Severity::ERROR, "spawn_process_atomically() - set_pid(%d, %d) failed",
            static_cast<int32_t>(spawn_parameters.app_id),
            childpid);
        return false;
    }

    return true;
}

bool ProcessManager::handlefile_and_spawn(spawn_param &spawn_parameters, posix_spawnattr_t &attr, bool is_report)
{
    posix_spawn_file_actions_t fa;
    if (posix_spawn_file_actions_init(&fa) != 0) {
        PRD_Log(Severity::ERROR, "handlefile_and_spawn() - posix_spawn_file_actions_init() failed");
        return false;
    }
    
    TRY(spawn_process_atomically(spawn_parameters, attr, fa));

    TRY(postspawn_config_and_continue(spawn_parameters.app_id));

    if (!is_report) {
        state_reporter_.report_state_running(spawn_parameters.app_id);
    }

    if (0 != posix_spawn_file_actions_destroy(&fa)) {
        static_cast<void>(fa);

        PRD_Log(Severity::ERROR, "handlefile_and_spawn() - posix_spawn_file_actions_destroy() failed");
        return false;
    }
    return true;
}

bool ProcessManager::spawn(AppInstId app_id, bool is_report)
{
    if (app_id == AppInstId::INVALID) {
        return false; /*PRQA S 2880 ++ #RB_DEVIATION_PJ-W3_qacpp_2880*/
    }
    
    // arg[0] + arguments[0..N] + nullptr
    std::array<const char*, prd::MAX_ARGUMENTS + 2U> argv{};
    std::array<const char*, prd::MAX_EFFECTIVE_ENV_VARIABLES + 1U> envp{};

    spawn_param spawn_parameters{};
    spawn_parameters.app_id = app_id;
    spawn_parameters.argv = argv.data();
    spawn_parameters.environ = envp.data();
    
    if (true != fill_parameters(spawn_parameters)) {
        PRD_Log(Severity::ERROR, "fill_parameters failed");
        return false;
    }

    if(spawn_parameters.argv[0] != nullptr) { /*PRQA S 2839 ++ #RB_DEVIATION_PJ-W3_qacpp_2839*/
        // support argv in name or absolute path mode
        char* lastSlash = std::strrchr(spawn_parameters.argv[0], '/'); /*PRQA S 5029 ++ #RB_DEVIATION_PJ-W3_certcppcm_5029*/
        if (nullptr == lastSlash) {
            PRD_Log(Severity::ERROR, "cant fetch name from executable path!");
        } else {
            spawn_parameters.argv[0] = (&lastSlash[1]);
        }
    }

    posix_spawnattr_t attr;
    if (true != set_spawn_attributes(attr, spawn_parameters.instattr)) {
        return false;
    }

    // lock fds AMAP to relieve conflicts when spawning.
    if (true != iprocfd_.lock_fds()) {
        return false;
    }

    bool ret = handlefile_and_spawn(spawn_parameters, attr, is_report);
    // static_cast<void>(spawn_parameters);
    static_cast<void>(attr);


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
    pid_t process_id = iexecinfo_.get_pid(app_id);
    if (process_id == -1) {
        return false;
    }

    TRY(send_signal(app_id, SIGCONT));

    return true;
}

bool ProcessManager::register_pid_for_self_app(AppInstId app_id, pid_t pid)
{
    if (true != iexecinfo_.set_pid(app_id, pid)) {
        PRD_Log(Severity::ERROR, "register_pid_for_self_app() - set_pid(%d, %d) failed", static_cast<int32_t>(app_id), pid);
        return false;
    }

    return true;
}

bool ProcessManager::scoped_set_process_limits(const utils::ProcessLimits &plimits, const std::function<bool()> &func)
{
    ProcessLimitDriver limitDriver;
    utils::ProcessLimits elimits;

    TRY_MSG(limitDriver.get_process_limits(elimits),
        "scoped_set_process_limits() - Failed to get exm process limits");

    TRY_MSG(limitDriver.set_process_limits(plimits),
        "scoped_set_process_limits() - Failed to set process limits");

    bool result = func();

    TRY_MSG(limitDriver.set_process_limits(elimits),
        "scoped_set_process_limits() - Failed to restore exm process limits");

    return result;
}

bool ProcessManager::scoped_set_groups(spawn_param &spawn_parameters, const std::function<bool()> &func)
{
    bool result = false;

    utils::Credentials::Groups &groups = spawn_parameters.instattr.get_glist();
    
    if (groups.size() != 0) {
        auto size = static_cast<int32_t>(groups.size());
        if (0 != setgroups(size, groups.data())) {
            int32_t local_errno = errno;  /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
            PRD_AppLog(Severity::ERROR, spawn_parameters.app_id, "setgroups() failed with errno='%d'", local_errno);
            result = false;
        } else {
            result = func();
        }

        static_cast<void>(result);

        // switch groups back for prd
        size = static_cast<int32_t>(exm_credentials_.get_glist().size());
        if (0 != setgroups(size, exm_credentials_.get_glist().data())) {
            int32_t local_errno = errno;  /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
            PRD_AppLog(Severity::ERROR, spawn_parameters.app_id, "setgroups() failed with errno='%d'", local_errno);
            result = false;
        }
    } else {
        result = func();
    }

    return result;
}

// static
ProcessManager::SpawnState ProcessManager::robust_call(const uint32_t max_trials, const std::function<SpawnState()> &func)
{
    auto result = SpawnState::FAIL;
    uint32_t trials = 0U;

    while (trials < max_trials) {
        result = func();
        if (SpawnState::BUSY != result) {
            break;
        }

        ++trials;
        auto ignored = delay(200);
        static_cast<void>(ignored);
    }

    return result;
}

} // namespace pm
} // namespace prd
