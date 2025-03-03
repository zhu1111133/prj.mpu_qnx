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
#include <cstring>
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

    ~ProcessManager() noexcept override = default;

    ProcessManager(const ProcessManager&) = delete;
    ProcessManager& operator=(const ProcessManager&) = delete;

    bool spawn(AppInstId app_id, bool is_report) override;

    bool terminate(AppInstId app_id) override;
    bool terminate_forced(AppInstId app_id) override;

    bool register_pid_for_self_app(AppInstId app_id, pid_t pid) override;

    bool init(const node_parser::Nodes &root_nodes);
private:
    bool handlefile_and_fork(spawn_param &spawn_parameters, bool is_report);
    void init_child_and_exec(spawn_param &spawn_parameters);

    bool scoped_set_groups(spawn_param &spawn_parameters);
    static void scoped_set_process_limits(const utils::ProcessLimits &plimits);

    bool postspawn_config_and_continue(AppInstId app_id);
private:
    static constexpr uint32_t MAX_DIR_SIZE{100U};
    char slm_dir_[MAX_DIR_SIZE];
};
}
}

#endif
