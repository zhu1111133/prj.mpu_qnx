#ifndef PROCESSDRIVERBASE_HPP_INCLUDED
#define PROCESSDRIVERBASE_HPP_INCLUDED
#include <string>
#include <vector>
#include <signal.h>
#include "apl/IProcess.hpp"
#include "apl/IExecutor.hpp"
#include "fds/IProcessFd.hpp"
#include "pm_base/StateReporter.hpp"
#include "pm_base/IExecInfo.hpp"
#include "utils/ExecInstanceAttr.hpp"

#include "utils/Time.hpp"
#include "utils/Thread.hpp"
#include "utils/ISecurityPolicy.hpp"
#include "utils/Credentials.hpp"
#include "utils/PrimaryConfig.hpp"

#include "node_parser/PrdCfgUtils.hpp"

#include "sm/ISelfTerminatedHandler.hpp"
#include "node_parser/node.hpp"

#include "utils/PrdFdbus.h"

namespace prd
{
namespace pm
{

struct spawn_param
{
    AppInstId app_id{AppInstId::INVALID};
    std::string command{};
    std::string current_working_dir{};
    node_parser::Arguments arguments{};
    const char **argv{nullptr};
    Environments env_vars{};
    const char **environ{nullptr};
    utils::ExecInstanceAttr instattr{}; /*PRQA S 2966 ++ #RB_DEVIATION_PJ-W3_qacpp_2966*/
};

/// @brief ProcessManagerBase class
///
/// 1. start and stop an application
/// 2. track the termination of a process
class ProcessManagerBase : public apl::IExecutor, public utils::IThread, public ISelfTerminatedHandler
{
public:
    ProcessManagerBase(node_parser::PrdCfgUtils &cfg_utils,
        CBaseWorker &em_worker,
        IExecInfo &execinfo,
        fds::IProcessFd &iprocfd);

    ~ProcessManagerBase() noexcept override
    {
        const uint32_t unused = 0;
        static_cast<void>(unused);
    }
    ProcessManagerBase(const ProcessManagerBase&) = delete;
    ProcessManagerBase& operator=(const ProcessManagerBase&) = delete;

    bool start(apl::IProcess &iprocess, utils::ISecurityPolicy *secpol);
    void join();
    bool cancel();
    void set_sleep_time_when_no_spawn(uint32_t ms_time);

    /// @brief if sibling process termination detected, handle it like child process crash
    /// @param app_id 
    void handle_self_termination(AppInstId app_id) override;
    void routine() override;

protected:
    bool fill_parameters(spawn_param &spawn_parameters);

    bool send_signal(AppInstId app_id, int32_t signo);
    
    bool set_scheduling_params();
    node_parser::PrdCfgUtils &cfg_utils_;
    CBaseWorker &em_worker_;
    utils::Thread termination_tracker_{};
    IExecInfo &iexecinfo_;
    StateReporter state_reporter_;
    fds::IProcessFd &iprocfd_;
    bool is_quit_{false};
    utils::ISecurityPolicy* secpol_{nullptr};
    utils::SchedulingParameters exm_sched_param_{};
    utils::Credentials exm_credentials_{};

    static constexpr uint16_t INTCHILDPOLLING = 1000U;
    utils::Time no_child_sleep_time_{INTCHILDPOLLING};

private:
    void handle_termination(const siginfo_t &info);

    /// @brief print detailed crashed information for debug
    /// @param app_id 
    /// @param sig_info 
    static void print_child_termination_info(AppInstId app_id, const siginfo_t &sig_info);

};
}
}

#endif
