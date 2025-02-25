#ifndef UTILS_TIMEOUTSERVER_HPP_INCLUDED
#define UTILS_TIMEOUTSERVER_HPP_INCLUDED
#include <stdint.h>

#include <vector>

#include "utils/Expectations.hpp"
#include "utils/ITimeoutServer.hpp"
#include "utils/Thread.hpp"
#include "utils/Time.hpp"
#include "utils/Timeout.hpp"
#include "log/Log.hpp"

namespace prd
{
namespace utils
{

// every app inst has one timeout object
class TimeoutServer : public ITimeoutServer,
                      public ITimeoutServices,
                      public ICondition,
                      public IThread
{
public:
    TimeoutServer(uint32_t polling_time, uint32_t size)
        : ITimeoutServer()
        , ITimeoutServices()
        , ICondition()
        , IThread()
        , timeout_set_{}
        , thread_()
        , expectations_()
        , polling_time_(polling_time)
        , is_started_(false)
        , cancel_flag_(false)
        , timeout_index_(0)
    {
        for (uint32_t i = 0; i < size; ++i) {
            auto timeout = new Timeout(*this);
            timeout_set_.push_back(timeout);
        }
    }

    ~TimeoutServer() noexcept override
    {
        for (auto& timeout : timeout_set_) {
            delete timeout;
        }
        timeout_set_.clear();
    }

    TimeoutServer(const TimeoutServer&) = delete;
    TimeoutServer& operator=(const TimeoutServer&) = delete;
 
    bool get_new(ITimeout** timeout) override
    {
        if (!is_started_) {
            PRD_Log(Severity::ERROR, "get_new() - not started");
            return false;
        }
        
        if (true != lock()) {
            PRD_Log(Severity::ERROR, "get_new() - lock error");
            return false;
        }

        bool ret = true;
        if (timeout_index_ < timeout_set_.size()) {
            *timeout = timeout_set_[timeout_index_];
            ++timeout_index_;
        } else {
            PRD_Log(Severity::ERROR, "get_new() - size overload");
            ret = false;
        }

        if (true != unlock()) {
            PRD_Log(Severity::ERROR, "get_new() - lock error");
            return false;
        }

        return ret;
    }

    bool start() override
    {
        if (is_started_) {
            PRD_Log(Severity::ERROR, "start() - already started");
            return false;
        }
        const char* thread_name = "timeout_server";
        if (thread_.create(*this, thread_name) != true) {
            PRD_Log(Severity::ERROR, "start() - not possible to create threads");
            return false;
        }

        is_started_ = true;

        return true;
    }

    bool join() override
    {
        if (!is_started_) {
            PRD_Log(Severity::ERROR, "join() - not started");
            return false;
        }

        if (thread_.join() != true) {
            return false;
        }

        expectations_.deinit();

        is_started_ = false;

        return true;
    }

    bool cancel() override
    {
        if (!is_started_) {
            PRD_Log(Severity::ERROR, "cancel() - not started");
            return false;
        }

        cancel_flag_ = true;
        const bool ret = interrupt_server();
        return ret;
    }
    
    void routine() override
    {
        while (!cancel_flag_) {
            Time now;
            Time min_absolute_time(polling_time_);

            if (true != now.now()) {
                PRD_Log(Severity::ERROR, "Handle() - min_absolute_time.now() failed");
                cancel_flag_ = true;
                break;
            }

            if (min_absolute_time.accumulate(now) != true) {
                PRD_Log(Severity::ERROR, "Handle() - min_absolute_time.accumulate() failed");
                cancel_flag_ = true;
            }
            if (true != check_all_timeouts(now, min_absolute_time)) {
                PRD_Log(Severity::ERROR, "Handle() - while checking timeouts");
                cancel_flag_ = true;
            } else {
                // PRD_Log(Severity::INFO, "wait_and_eval now:%d, min_absolute_time:%d", now.get_ms(), min_absolute_time.get_ms());
                wait_and_eval(min_absolute_time, cancel_flag_);
            }
        }

        cancel_flag_ = false;
    }

private:


    void wait_and_eval(const Time& time, bool& cancel)
    {
        const auto rv = expectations_.start_waiting(time, this);

        if (Expectations::Result::OK == rv) {
            const bool r = expectations_.increment_by(1);
            if (r != true) {
                PRD_Log(Severity::ERROR, "wait_and_eval() - increment_by(1) failed");
                cancel = true;                
            }
        } else if (Expectations::Result::TIMEOUT == rv) {
            // Nothing to do here.
            // All timeouts will be checked when we re-enter the loop.
        } else {
            PRD_Log(Severity::ERROR, "wait_and_eval() - start_waiting() failed");
            cancel = true;
        }
    }

    bool check_all_timeouts(const Time& now, Time& min_absolute_time)
    {
        bool ret = true;

        for (auto& timeout : timeout_set_) {
            if (true != timeout->check(now, min_absolute_time)) {
                ret = false;
            }
        }
        return ret;
    }

    bool interrupt_server() override { return expectations_.signal_onecall(); }
    bool lock() override { return expectations_.lock(); }
    bool unlock() override { return expectations_.unlock(); }
    bool fullfilled(int32_t count) override { return (count < 1); } /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
private:
    std::vector<Timeout*> timeout_set_;
    Thread thread_;
    Expectations expectations_;
    const uint32_t polling_time_;
    bool is_started_;
    bool cancel_flag_;
    uint32_t timeout_index_;
};

} /* namespace utils */
} /* namespace prd */
#endif
