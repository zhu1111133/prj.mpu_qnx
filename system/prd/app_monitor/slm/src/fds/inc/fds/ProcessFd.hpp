#ifndef SRC_FDB_INC_FDS_PROCESS_FD_HPP_
#define SRC_FDB_INC_FDS_PROCESS_FD_HPP_

#include "fds/IProcessFd.hpp"

#include "utils/Mutex.hpp"

#include "utils/AppInstId.hpp"

namespace prd
{
namespace fds
{
class ProcessFd: public IProcessFd
{
public:
    explicit ProcessFd() = default;
    ~ProcessFd() noexcept override
    {
        const uint32_t unused = 0;
        static_cast<void>(unused);
    }
    ProcessFd(const ProcessFd&) = delete;
    ProcessFd& operator=(const ProcessFd&) = delete;

    bool lock_fds() override;
    bool unlock_fds() override;

private:
    utils::Mutex guard_{};
};

} /* namespace fds */
} /* namespace prd */


#endif /* SRC_FDB_INC_FDS_PROCESS_FD_HPP_ */
