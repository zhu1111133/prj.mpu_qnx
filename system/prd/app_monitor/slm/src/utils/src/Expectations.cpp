#include <cstring>
#include "utils/Expectations.hpp"
#include "log/Log.hpp"

namespace prd
{
namespace utils
{

Expectations::Expectations()
    : Mutex()
    , ICondition()
    , cond_()
    , nr_of_expectations_(1)
{
    const auto ignored = set_condattr();
    static_cast<void>(ignored);
}

int32_t Expectations::set_condattr()
{
    pthread_condattr_t condattr;

    if (0 != pthread_condattr_init(&condattr)) {
        PRD_Log(Severity::ERROR, "Expectations() - error while initializing the cond_ var");
        return -1; 
    }   

    if (0 != pthread_condattr_setclock(&condattr, CLOCK_MONOTONIC)) {
        PRD_Log(Severity::ERROR, "Expectations() - error while initializing the cond_ var");
    }   

    if (0 != pthread_condattr_setpshared(&condattr, PTHREAD_PROCESS_PRIVATE)) {
        PRD_Log(Severity::ERROR, "Expectations() - error while initializing the cond_ var");
    }   

    if (0 != pthread_cond_init(&cond_, &condattr)) {
        PRD_Log(Severity::ERROR, "Expectations() - error while initializing the cond_ var");
    }

    if (0 != pthread_condattr_destroy(&condattr)) {
        PRD_Log(Severity::ERROR, "Expectations() - error while destroy the cond_ var");
        return -1; 
    }        
    return 0;
}

void Expectations::deinit()
{
    const auto ignored = pthread_cond_destroy(&cond_);
    static_cast<void>(ignored);
}

Expectations::~Expectations() noexcept
{
    const uint32_t unused = 0;
    static_cast<void>(unused);
}

bool Expectations::increment_by(const int32_t amount)
{
    if (true != this->lock()) {
        return false;
    }

    nr_of_expectations_ += amount;

    bool ret = true;

    if (true != this->unlock()) {
        ret = false;
    }

    return ret;
}

bool Expectations::signal_onecall()
{
    if (true != this->lock()) {
        return false;
    }
    nr_of_expectations_--;

    bool ret = true;

    if (pthread_cond_signal(&cond_) != 0) {
        ret = false;
    }

    if (true != this->unlock()) {
        ret = false;
    }

    return ret;
}

bool Expectations::broadcast_onecall()
{
    if (true != this->lock()) {
        return false;
    }

    nr_of_expectations_--;

    bool ret = true;

    if (pthread_cond_broadcast(&cond_) != 0) {
        ret = false;
    }

    if (true != this->unlock()) {
        ret = false;
    }

    return ret;
}

Expectations::Result Expectations::start_waiting(const uint64_t ms_relative_timeout, ICondition* const condition)
{
    if (true != this->lock()) {
        return Result::ERROR;
    }

    auto ret = Result::OK;

    Time abs_time;

    if (true != abs_time.now()) {
        PRD_Log(Severity::ERROR, "start_waiting() - abs_time.now() failed");
        ret = Result::ERROR;
    } else {
        const bool bool_ret = abs_time.accumulate(ms_relative_timeout);

        if (true == bool_ret) {
            ret = start_waiting_internal(abs_time, condition);
        } else {
            ret = Result::ERROR;  
        }
    }

    if (true != this->unlock()) {
        ret = Result::ERROR;
    }

    return ret;
}

Expectations::Result Expectations::start_waiting(const Time& abs_time, ICondition* const condition)
{
    if (true != this->lock()) {
        return Result::ERROR;
    }

    const auto ret = start_waiting_internal(abs_time, condition);

    if (true != this->unlock()) {
        return Result::ERROR;
    }

    return ret;
}

bool Expectations::wait_forever(ICondition* const condition)
{
    if (true != this->lock()) {
        return false;
    }

    const auto ret = start_waiting_internal(condition);

    if (true != this->unlock()) {
        return false;
    }

    return ret;
}

Expectations::Result Expectations::start_waiting_internal(const Time& abs_time, ICondition* condition)
{
    if (nullptr == condition) {
        condition = this;
    }

    timespec timeout_spec;

    abs_time.get_timespec(timeout_spec);

    Result ret = Result::OK;

    while (!condition->fullfilled(nr_of_expectations_)) {
        const int32_t rc = pthread_cond_timedwait(&cond_, &mutex_, &timeout_spec); /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
        if (0 == rc) {
            // nothing to do
        } else if (ETIMEDOUT == rc) {
            ret = Result::TIMEOUT;
            break;
        } else {
            PRD_Log(Severity::ERROR, "start_waiting() - pthread_cond_timedwait() failed: %d", rc);
            ret = Result::ERROR;
            break;
        }
    }
    return ret;
}

bool Expectations::start_waiting_internal(ICondition* condition)
{
    if (nullptr == condition) {
        condition = this;
    }

    bool ret = true;

    while (!condition->fullfilled(nr_of_expectations_)) {
        const int32_t rc = pthread_cond_wait(&cond_, &mutex_); /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/

        if (0 == rc) {
            // nothing to do
        } else {
            PRD_Log(Severity::ERROR, "start_waitingInternal() - pthread_cond_wait() failed: %d", rc);
            ret = false;
            break;
        }
    }
    return ret;
}

bool Expectations::fullfilled(const int32_t count)
{ 
    return (0 == count);
}

}
}
