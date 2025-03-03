#ifndef SYSMON_PIDCOLLECTOR_HPP_INCLUDED
#define SYSMON_PIDCOLLECTOR_HPP_INCLUDED

#include <memory>

#include "sm/IPidCollectProgressor.hpp"
#include "get_pid/IPidCollector.hpp"
#include "fds/IProcessFd.hpp"
#include "node_parser/PrdCfgUtils.hpp"

#include "utils/PrdFdbus.h"

namespace prd
{
class IPidCollector;

namespace sm
{
class CollectTimer;
static constexpr const int32_t MAX_ATTEMPT = 30;
static constexpr const int32_t DEFAULT_PRIORITY = 8;

struct CollectItem
{
    AppInstId app_id;
    bool once;
};
typedef std::vector<CollectItem> CollectItems;

/// @brief collect process pid gradually
class PidCollector : public IPidCollector
{
public:
    PidCollector(
        IFileOperationHelper &file_op_helper,
        node_parser::PrdCfgUtils &cfg_utils,
        IPidCollectProgressor &progressor,
        IPidCollectNotificator &collect_notificator,
        fds::IProcessFd &iprocfd,
        int32_t max_attempt = MAX_ATTEMPT,
        int32_t priority = DEFAULT_PRIORITY);

    PidCollector(const PidCollector&) = delete;
    PidCollector& operator=(const PidCollector&) = delete;

    void start(const CollectItems &collect_items);
    void stop();
    
    void suspend();
    void resume();

    ~PidCollector() noexcept override;

    void lock_fd_operation() override;
    void unlock_fd_operation() override;
private:
    void first_collect_done() override;
    ProcessResult handle_process_info(const std::string &process_info, pid_t pid) override;



    void post_task(std::function<void()> &&task);

    /// @brief check the state of processes get from /proc periodically
    /// @param timer 
    void do_collect_pids(CMethodLoopTimer<PidCollector> *timer);

    node_parser::PrdCfgUtils &cfg_utils_;
    IPidCollectProgressor &progressor_;    
    CollectItems collect_items_{};
    std::shared_ptr<CollectTimer> timer_{};
    CBaseWorker worker_;
    bool started_{false};
    bool done_{false};
    fds::IProcessFd &iprocfd_;
    int32_t priority_;
};

}  // namespace sm
}  // namespace prd

#endif // SYSMON_PIDCOLLECTOR_HPP_INCLUDED
