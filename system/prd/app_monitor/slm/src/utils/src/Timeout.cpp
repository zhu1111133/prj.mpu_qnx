#include "utils/Timeout.hpp"
#include "log/Log.hpp"

namespace prd
{
namespace utils
{

Timeout::Timeout(ITimeoutServices &services)
    : ITimeout()
    , services_(services)
    , notification_(nullptr)
    , user_data_(nullptr)
    , target_time_()
    , in_use_(false)
{
}

bool Timeout::start(uint64_t const timeout_ms, ITimeoutNotificator& notification, void* const user_data)
{
    if (true != services_.lock()) {
        PRD_Log(Severity::ERROR, "start() - mutex error");
        return false;
    }

    bool ret = true;

    if (in_use_) {
        PRD_Log(Severity::WARN, "start() - already in use");
        ret = false;
    } else {
        if (true != target_time_.now()) {
            PRD_Log(Severity::ERROR, "start() - target_time_.now() failed");
            ret = false;
        } else {
            ret = target_time_.accumulate(timeout_ms);
            if (true == ret) {
                in_use_ = true;
                notification_ = &notification; /*PRQA S 2516 ++ #RB_DEVIATION_PJ-W3_qacpp_2516*/
                user_data_ = user_data;
            }
        }
    }

    if (true != services_.unlock()) {
        PRD_Log(Severity::ERROR, "start() - mutex error");
        ret = false;
    }

    if (true == ret) {
        if (true != services_.interrupt_server()) {
            PRD_Log(Severity::ERROR, "start() - server interruption error");
            ret = false;
        }
    }

    return ret;
}

bool Timeout::cancel()
{
    if (true != services_.lock()) {
        PRD_Log(Severity::ERROR, "cancel() - mutex error");
        return false;
    }

    bool ret = true;

    if (!in_use_) {
        PRD_Log(Severity::WARN, "cancel() - not in use");
        ret = false;
    } else {
        in_use_ = false;
    }

    if (true != services_.unlock()) {
        PRD_Log(Severity::ERROR, "cancel() - mutex error");
        ret = false;
    }

    return ret;
}

bool Timeout::check(const Time& now, Time& min_abs_time)
{
    if (true != services_.lock()) {
        PRD_Log(Severity::ERROR, "cancel() - mutex error");
        return false;
    }

    bool fire = false;

    if (in_use_) {
        if (now.greater_or_equal_than(target_time_)) {
            fire = true;
            in_use_ = false;
        } else {
            Time::min(min_abs_time, target_time_);
        }
    }

    bool ret = true;

    if (true != services_.unlock()) {
        PRD_Log(Severity::ERROR, "cancel() - mutex error");
        ret = false;
    }

    if (fire) {
        notification_->timeout_notification(user_data_);
    }

    return ret;
}

} /* namespace utils */
} /* namespace prd */
