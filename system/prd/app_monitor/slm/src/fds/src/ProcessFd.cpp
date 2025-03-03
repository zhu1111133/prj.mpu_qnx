#include <cstring>
#include <unistd.h>
#include <fcntl.h>

#include "fds/ProcessFd.hpp"

namespace prd
{
namespace fds
{
bool ProcessFd::lock_fds(void)
{
    bool ret = true;
    if (guard_.lock() != true) {
        ret = false;
    }
    return ret;
}

bool ProcessFd::unlock_fds(void)
{
    bool ret = true;
    if (guard_.unlock() != true) {
        ret = false;
    }
    return ret;
}

} /* namespace em */
} /* namespace prd */
