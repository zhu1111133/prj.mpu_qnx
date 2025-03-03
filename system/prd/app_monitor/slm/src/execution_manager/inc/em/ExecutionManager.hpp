#ifndef EXECUTIONMANAGER_HPP_INCLUDED
#define EXECUTIONMANAGER_HPP_INCLUDED

#include <string>

#include "utils/ITimeoutServer.hpp"
#include "utils/PrimaryConfig.hpp"
#ifdef __QNX__
#include "prd/qnx/ProcessManager.hpp"
#else // LINUX
#include "prd/linux/ProcessManager.hpp"
#endif
#include "apl/ApplicationLauncher.hpp"
#include "fds/ProcessFd.hpp"
#include "sm/SysMonitor.hpp"
#include "node_parser/PrdCfgUtils.hpp"

#include "ShutdownHandler.hpp"
#include "lcm_client/LcmClient.hpp"

#include "pm_base/ExecInfo.hpp"

#include "lr/Launcher.hpp"

#include "utils/PrdFdbus.h"

namespace prd
{

namespace em
{

class ExecutionManager : public utils::ISecurityPolicy
{
public:
    explicit ExecutionManager(node_parser::PrdCfgUtils &cfg_utils, utils::ITimeoutServer *timeout_server);
    ~ExecutionManager() noexcept override;

    ExecutionManager(const ExecutionManager&) = delete;
    ExecutionManager& operator=(const ExecutionManager&) = delete;

    bool init();
    bool start();
    void cancel();
    void join();
    void wait_to_quit();
    
    bool get_qnx_secpol(const char *secpolname, uint32_t &type_id) override;
private:
    bool start_services();
    node_parser::PrdCfgUtils &cfg_utils_;
    CBaseWorker em_worker_;
    
    utils::ITimeoutServer& toutserver;
    fds::ProcessFd procfd_;
    pm::ExecInfo execinfo_;
    pm::ProcessManager process_manager_; 
    apl::ApplicationLauncher app_launcher_;

    sh::ShutdownHandler shutdown_handler_;

    lr::Launcher launcher_;

    sm::SysMonitor slm_;

    std::unique_ptr<lcm::PowerModeReceiver> pm_client_;
    lcm::LcmClient lcm_client_;


    bool is_cancelled_{false};
    bool is_joined_{false};

};

}  // namespace em
}  // namespace prd

#endif // EXECUTIONMANAGER_HPP_INCLUDED
