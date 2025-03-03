#ifndef PROCESSDRIVER_HPP_INCLUDED
#define PROCESSDRIVER_HPP_INCLUDED

#include <unistd.h>
#include <spawn.h>

#include <functional>

#include "fds/IProcessFd.hpp"
#include "prd/ProcessLimitDriver.hpp"
#include "pm_base/ProcessManagerBase.hpp"
#include "utils/Try.hpp"
#include "apl/IPidTracer.hpp"

namespace prd
{
namespace pm
{

class ProcessManager : public ProcessManagerBase
{
public:
    enum class SpawnState : int8_t
    {
        OK,
        FAIL,
        BUSY
    };

    ProcessManager(
        node_parser::PrdCfgUtils &cfg_utils,
        CBaseWorker &em_worker,
        IExecInfo &iexecinfo,
        fds::IProcessFd& proc_fd);

    ~ProcessManager() noexcept override
    {
        uint32_t unused = 0;
        static_cast<void>(unused);
    }


    ProcessManager(const ProcessManager&) = delete;
    ProcessManager& operator=(const ProcessManager&) = delete;

    bool spawn(AppInstId app_id, bool is_report) override;

    bool terminate(AppInstId app_id) override;
    bool terminate_forced(AppInstId app_id) override;
    
    bool register_pid_for_self_app(AppInstId app_id, pid_t pid) override;
    
    bool init(const node_parser::Nodes &root_nodes);
private:
    
    bool set_spawn_attributes(posix_spawnattr_t& spawn_attributes, const utils::ExecInstanceAttr& inst_attributes);
    bool set_spawn_attributes_security(posix_spawnattr_t& spawn_attributes, const utils::ExecInstanceAttr& inst_attributes);

    bool spawn_process_atomically(spawn_param &spawn_parameters, posix_spawnattr_t &attr, posix_spawn_file_actions_t &fa);
    bool handlefile_and_spawn(spawn_param &spawn_parameters, posix_spawnattr_t &attr, bool is_report);

    bool scoped_set_groups(spawn_param &spawn_parameters, const std::function<bool()> &func);
    static SpawnState robust_call(const uint32_t max_trials, const std::function<SpawnState()> &func);
    static bool scoped_set_process_limits(const utils::ProcessLimits &plimits, const std::function<bool()> &func);

    bool postspawn_config_and_continue(AppInstId app_id);
private:
    static constexpr uint32_t MAX_DIR_SIZE{100U};
    char exm_dir_[MAX_DIR_SIZE];
};
}
}

#endif
