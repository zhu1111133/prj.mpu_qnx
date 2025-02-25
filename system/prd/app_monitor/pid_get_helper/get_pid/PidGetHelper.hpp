#ifndef GET_PID_PID_GET_HELPER_HPP_
#define GET_PID_PID_GET_HELPER_HPP_
#include <functional>

#include "get_pid/IPidCollector.hpp"

namespace prd
{
class IFileOperationHelper;
class Notificator : public IPidCollectNotificator
{
public:
    Notificator() = default;
    ~Notificator() noexcept override
    {
        const uint32_t unused = 0;
        static_cast<void>(unused);
    }
    Notificator(const Notificator &other) = delete;
    Notificator& operator=(const Notificator& other) = delete;    
    void first_collect_done() override {}
    void collect_done() override {}
};

class PidGetHelper : public IPidCollector
{
public:
    PidGetHelper(
        IFileOperationHelper &file_op_helper,
        IPidCollectNotificator &notificator,
        const std::string &search_info,
        bool strip_path,
        std::function<bool(const std::string&, const std::string&)> &&match)
        : IPidCollector(file_op_helper, notificator, 1)
        , search_info_(search_info)
        , strip_path_(strip_path)
        , match_(std::move(match)) 
    {
    }

    ~PidGetHelper() noexcept override
    {
        const uint32_t unused = 0;
        static_cast<void>(unused);
    }


    PidGetHelper(const PidGetHelper &other) = delete;
    PidGetHelper& operator=(const PidGetHelper& other) = delete;

    pid_t get_pid() const { return pid_; }

protected:
    void lock_fd_operation() override {} 
    void unlock_fd_operation() override {}
    void first_collect_done() override {}
    ProcessResult handle_process_info(const std::string &process_info, pid_t pid) override;

private:
    std::string search_info_;
    bool strip_path_;
    std::function<bool(const std::string&, const std::string&)> match_;
    pid_t pid_{-1};    
};

}  // namespace prd

#endif /* GET_PID_PID_GET_HELPER_HPP_ */
