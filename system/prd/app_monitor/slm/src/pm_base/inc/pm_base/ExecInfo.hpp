#ifndef PRD_EXECINFO_HPP_
#define PRD_EXECINFO_HPP_
#include <vector>
#include <sys/types.h>
#include "pm_base/IExecInfo.hpp"

namespace prd
{
namespace pm
{

class ExecInfo : public IExecInfo
{
public:
    ExecInfo() = default;
    ~ExecInfo() noexcept override;

    ExecInfo(const ExecInfo&) = delete;
    ExecInfo& operator=(const ExecInfo&) = delete;

    bool init(const node_parser::Nodes &root_nodes) override;

    AppInstId get_appid(const pid_t pid) override;
    pid_t get_pid(AppInstId app_id) override;
    bool set_pid(AppInstId app_id, const pid_t pid) override;
    bool reset_pid(AppInstId app_id) override;

private:
    class PidPrv
    {
    public:
        explicit PidPrv(AppInstId app_id)
            : app_id_(app_id)
            , posix_pid_(0)
            , is_valid_(false) {}

        virtual ~PidPrv() = default;

        PidPrv(const PidPrv&) = default;
        PidPrv& operator=(const PidPrv&) = delete;

        void set_pid(pid_t pid)
        {
            posix_pid_ = pid;
            is_valid_ = true;
        }

        pid_t get_pid() const
        {
            if (is_valid_) {
                return posix_pid_;
            }
            return -1;
        }

        void reset_pid()
        {
            is_valid_ = false;
        }

        AppInstId get_appid() const { return app_id_; }

    private:
        AppInstId app_id_;
        pid_t posix_pid_;
        bool is_valid_;
    };

    /// @brief app_id == index
    std::vector<PidPrv> app_pids_;
};

} /* namespace pm */
} /* namespace prd */

#endif
