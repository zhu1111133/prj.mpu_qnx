#ifndef UTILS_ITIMEOUTNOTIFICATOR_HPP_INCLUDED
#define UTILS_ITIMEOUTNOTIFICATOR_HPP_INCLUDED

namespace prd
{
namespace utils
{

class ITimeoutNotificator
{
public:
    virtual ~ITimeoutNotificator() noexcept = default;
    virtual void timeout_notification(void* user_data) = 0;
};
} /* namespace utils */
} /* namespace prd */
#endif
