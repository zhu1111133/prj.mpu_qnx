#include "apl/Timeout.hpp"
#include "utils/Try.hpp"

namespace prd
{
namespace apl
{

Timeout::Timeout()
    : timeout(nullptr)
    , timeout_active(false)
    , is_reporting(false)
    , skip_next_cancel(false)
{
}

bool Timeout::initialize(utils::ITimeoutServer& timeout_server)
{
    // Now allocate a timeout object, if not already done.
    if (nullptr == timeout) {
        TRY_MSG(timeout_server.get_new(&timeout), "Not possible to get a new timeout object");
    }

    return true;
}

bool Timeout::start_starting_app_timeout(uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, void* data)
{
    timeout_active = true;

    if (is_reporting) {
        TRY_MSG(timeout->start(time_ms, timeout_notificator, data),
            "Not possible to start the starting timeout");
    } else {
        skip_next_cancel = true;
    }

    return true;
}

bool Timeout::start_stopping_app_timeout(uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, void* data)
{
    skip_next_cancel = false;
    timeout_active = true;

    TRY_MSG(timeout->start(time_ms, timeout_notificator, data),
        "Not possible to start the stopping timeout");

    return true;
}

bool Timeout::cancel()
{
    if ((!skip_next_cancel) && (timeout_active)) {
        TRY_MSG(timeout->cancel(), "Not possible to cancel timeout");
    }

    skip_next_cancel = false;
    timeout_active = false;

    return true;
}

void Timeout::timeout_expired() { timeout_active = false; }

} /* namespace apl */
} /* namespace prd */
