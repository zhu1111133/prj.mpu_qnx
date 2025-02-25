#ifndef UTILS_ITIMEOUT_HPP_INCLUDED
#define UTILS_ITIMEOUT_HPP_INCLUDED

#include "utils/ITimeoutNotificator.hpp"
#include <stdint.h>

namespace prd
{
namespace utils
{

class ITimeout
{
public:
    virtual ~ITimeout() noexcept = default;
    virtual bool start(uint64_t timeout_ms, ITimeoutNotificator& notification, void* user_data) = 0;
    virtual bool cancel() = 0;
};

} /* namespace utils */
} /* namespace prd */
#endif
