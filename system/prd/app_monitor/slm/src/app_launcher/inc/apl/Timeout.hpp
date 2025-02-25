#ifndef APL_TIMEOUT_HPP_INCLUDED
#define APL_TIMEOUT_HPP_INCLUDED

#include "utils/ITimeout.hpp"
#include "utils/ITimeoutNotificator.hpp"
#include "utils/ITimeoutServer.hpp"

namespace prd
{
namespace apl
{

class Timeout
{
public:
    Timeout();
    ~Timeout() = default;

    bool initialize(utils::ITimeoutServer& timeout_server);

    void set_report_flag(const bool is_report_) { is_reporting = is_report_; }

    bool start_starting_app_timeout(
        uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, void* data);
    bool start_stopping_app_timeout(
        uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, void* data);

    bool cancel();

    void timeout_expired();

    Timeout& operator=(const Timeout&) = delete;
    Timeout(const Timeout&) = delete;

private:
    utils::ITimeout* timeout;

    bool timeout_active;

    bool is_reporting;

    bool skip_next_cancel;
};

} /* namespace apl */
} /* namespace prd */

#endif
