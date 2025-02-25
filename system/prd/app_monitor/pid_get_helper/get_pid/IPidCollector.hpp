#ifndef GET_PID_IPID_COLLECTOR_HPP_
#define GET_PID_IPID_COLLECTOR_HPP_
#include <stdint.h>
#include <sys/types.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>

#include <string>
#include <memory>
#include "get_pid/IFileOperationHelper.hpp"

namespace prd
{

class IPidCollectNotificator
{
public:
    /// @brief specify that first time collection process done
    ///        which can be used to handle special scenario 
    virtual void first_collect_done() = 0;
    /// @brief according to requirement, like collect_pids return true, then call this method
    ///        to indicate that the searching process is over. Do something clean up here.
    virtual void collect_done() = 0;
    virtual ~IPidCollectNotificator() noexcept = default;
};

class IPidCollector
{
public:
    IPidCollector(IFileOperationHelper &file_op_helper, IPidCollectNotificator &collect_notificator, int32_t max_attempt);

    IPidCollector(const IPidCollector&) = delete;
    IPidCollector(IPidCollector&& that) = delete;
    IPidCollector& operator=(const IPidCollector&) = delete;
    IPidCollector& operator=(IPidCollector&&) = delete;

    virtual ~IPidCollector() noexcept
    {
        const uint32_t unused = 0;
        static_cast<void>(unused);
    }

    /// @brief collect pids from /proc/, if pids required are all acquired, 
    ///        process() then will return DONE to stop the searching process.
    ///        Also support fd lock to avoid conflict with posix_spawn() call if needed.
    /// @return 
    bool collect_pids();

protected:
    enum class ProcessResult : int8_t
    {
        DONE,
        CONTINUE
    };

    virtual void first_collect_done() = 0;


    /// @brief check whether the process info is matched, if so, get its pid
    /// @param process_info 
    /// @param pid 
    /// @return 
    virtual ProcessResult handle_process_info(const std::string &process_info, pid_t pid) = 0;

    virtual void lock_fd_operation() = 0;
    virtual void unlock_fd_operation() = 0;

private:
    IFileOperationHelper &file_op_helper_;
    IPidCollectNotificator &collect_notificator_;
    bool is_first_{true};
    const int32_t max_attempt_;
    int32_t attempt_{0};
    struct dirent* readdir_helper(DIR *dir);

};

}  // namespace prd

#endif /* GET_PID_IPID_COLLECTOR_HPP_ */
