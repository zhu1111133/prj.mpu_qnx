#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <algorithm>

#include <chrono>
#include <thread>

#include <memory>

#include "log/Log.hpp"

#include "sm/PidCollector.hpp"

#include "get_pid/IPidCollector.hpp"
#include "get_pid/get_process_id.hpp"

#include "utils/PrdFdbus.h"

namespace prd
{
namespace sm
{

// monitor process states periodically
class CollectTimer : public CMethodLoopTimer<PidCollector>
{
public:
    typedef void (PidCollector::*M)(CMethodLoopTimer<PidCollector> *timer);
    CollectTimer(PidCollector *monitor, M method)
    : CMethodLoopTimer<PidCollector>(PERIOD, true, monitor, method)
    {

    }

    ~CollectTimer() override = default;

    CollectTimer(CollectTimer&) = delete;
    CollectTimer& operator=(const CollectTimer&) = delete; 

private:
    static const int32_t PERIOD = 4000; // 4s, total try time MAX_ATTEMPT * PERIOD
};




PidCollector::PidCollector(
    IFileOperationHelper &file_op_helper,    
    node_parser::PrdCfgUtils &cfg_utils,
    IPidCollectProgressor &progressor,    
    IPidCollectNotificator &collect_notificator,
    fds::IProcessFd &iprocfd,
    int32_t max_attempt,
    int32_t priority)
    : IPidCollector(file_op_helper, collect_notificator, max_attempt)
    , cfg_utils_(cfg_utils)
    , progressor_(progressor)
    , worker_{"pid_collector"}
    , iprocfd_(iprocfd)
    , priority_{priority}
{

}

PidCollector::~PidCollector() noexcept
{
    const uint32_t unused = 0;
    static_cast<void>(unused);
}

void PidCollector::lock_fd_operation()
{
    if (true != iprocfd_.lock_fds()) {
        PRD_Log(Severity::ERROR, "PidCollector::lock_fd_operation() failed");
    }
}

void PidCollector::unlock_fd_operation()
{
    if (true != iprocfd_.unlock_fds()) {
        PRD_Log(Severity::ERROR, "PidCollector::unlock_fd_operation() failed");
    }        
}

void PidCollector::post_task(std::function<void()> &&task)
{
    const auto ignored = worker_.sendAsync(new GenericJob(std::move(task)));
    static_cast<void>(ignored);
}

void PidCollector::stop()
{
    if (not started_) {
        return;
    }

    started_ = false;

    auto action = [this] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {
        // worker_ start and timer_ not null strongly correlated
        const auto ignored = timer_->attach(nullptr, false);
        static_cast<void>(ignored);

        done_ = true;
    };
    post_task(action);

    worker_.exit(1);
    const auto ignored = worker_.join();
    static_cast<void>(ignored);
}

void PidCollector::start(const CollectItems &collect_items)
{
    collect_items_ = collect_items;
    started_ = true;

    const auto ignored = worker_.start();
    static_cast<void>(ignored);

    auto action = [this] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {
        timer_.reset(new CollectTimer(this, &PidCollector::do_collect_pids));
        const auto ignored = timer_->attach(&worker_, false);
        static_cast<void>(ignored);
        do_collect_pids(timer_.get());
    };
    post_task(action);
}

void PidCollector::suspend()
{
    auto action = [this] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {    
        if (done_) {
            return;
        }

        if (timer_) {
            const auto ignored = timer_->disable();
            static_cast<void>(ignored);
        }
    };
    post_task(action);
}

void PidCollector::resume()
{
    auto action = [this] () /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
    {
        if (done_) {
            return;
        }
                
        if (timer_) {
            const auto ignored = timer_->enable();
            static_cast<void>(ignored);
        }
    };
    post_task(action);
}

void PidCollector::do_collect_pids(CMethodLoopTimer<PidCollector> *timer)
{
    const bool done = collect_pids();

    if (done) {
        done_ = true;
        const auto ignored = timer->disable();
        static_cast<void>(ignored);
    }
}

void PidCollector::first_collect_done()
{
    PRD_Log(Severity::INFO, "PidCollector::first_collect_done");
    for (auto iter = collect_items_.begin(); iter != collect_items_.end(); ++iter) { /*PRQA S 4297 ++ #RB_DEVIATION_PJ-W3_qacpp_4297*/
        // remove any collect once app
        if (iter->once) {
            PRD_Log(Severity::WARN, "first collect done but collect-once app_id[%d] not found", iter->app_id);
            iter = collect_items_.erase(iter);
            --iter;
        }
    }
}

IPidCollector::ProcessResult PidCollector::handle_process_info(const std::string &process_info, pid_t pid)
{
    ProcessResult process_result = ProcessResult::DONE;

    AppInstId app_id{AppInstId::INVALID};
    for (auto iter = collect_items_.begin(); iter != collect_items_.end(); ++iter) { /*PRQA S 4297 ++ #RB_DEVIATION_PJ-W3_qacpp_4297*/
        // check whether monitored_keyword exist
        auto& root_nodes = cfg_utils_.get_nodes();
        const uint32_t index = static_cast<uint32_t>(iter->app_id);

        // check that out of bounds access
        if (index >= root_nodes.size()) {
            PRD_Log(Severity::ERROR, "PidCollector::handle_process_info component app_id(%d) is illegal, pls check", index);           
            continue; /*PRQA S 4600 ++ #RB_DEVIATION_PJ-W3_qacpp_4600*/
        }

        std::string monitored_keyword = root_nodes[index].monitored_keyword;

        std::string stripped_full_name;
        std::string stripped_process_info;
        std::function<bool(const std::string&, const std::string&)> match;

        if (monitored_keyword.empty()) {
            std::string full_name{root_nodes[index].command};
            for (auto& argument : root_nodes[index].arguments) {
                full_name += " ";
                full_name += argument;
            }
            PRD_Log(Severity::DEBUG, "sibling process full name:[%s]", full_name.c_str());
            stripped_full_name = std::move(full_name);
            strip_path_in_process_name(stripped_full_name);

            stripped_process_info = process_info;
            strip_path_in_process_name(stripped_process_info);

            match = [] (const std::string& search_string, const std::string& process_info) -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
                {
                    return search_string == process_info;
                };

        } else {
            PRD_Log(Severity::DEBUG, "sibling process keyword:[%s]", monitored_keyword.c_str());
            stripped_full_name = std::move(monitored_keyword);
            stripped_process_info = process_info;

            match = [] (const std::string& search_string, const std::string& process_info) -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
                {
                    return process_info.find(search_string) != std::string::npos;
                };
        }

        // WARN: hard code, like '/bin/on  -u 2019:2019 /usr/bin/smartservice', as [on] will be taken place
        // by [smartservice] after launch, match stripped_full_name to /usr/bin/smartservice as workaround.                
        if (stripped_full_name.find("on ", 0) == 0) {
            const size_t pos = stripped_full_name.rfind(stripped_process_info);
            if (pos != std::string::npos 
                && (pos + stripped_process_info.length()) == stripped_full_name.length()) {
                PRD_Log(Severity::DEBUG, "found, %d [%s]-[%s]", pid, stripped_full_name.c_str(), stripped_process_info.c_str()); 
                app_id = iter->app_id;
                iter = collect_items_.erase(iter);
                --iter;
                break;
            }
        }

        if (match(stripped_full_name, stripped_process_info)) {
            app_id = iter->app_id;
            iter = collect_items_.erase(iter);
            --iter;            
            break;
        }
    }

    if (app_id != AppInstId::INVALID) {
        progressor_.collect_data(app_id, pid);
    }

    // still in collecting
    if (not collect_items_.empty()) {
        process_result = ProcessResult::CONTINUE;
    }

    return process_result;
}

}  // namespace sm
}  // namespace prd
