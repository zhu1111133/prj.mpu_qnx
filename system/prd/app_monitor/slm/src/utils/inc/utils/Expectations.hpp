#ifndef EXPECTATIONS_HPP_INCLUDED
#define EXPECTATIONS_HPP_INCLUDED

#include <cerrno>
#include <pthread.h>
#include <stdint.h>

#include "utils/Mutex.hpp"
#include "utils/Time.hpp"

namespace prd
{
namespace utils
{
class ICondition
{
public:
    virtual ~ICondition() noexcept = default;
    ICondition() = default;

    virtual bool fullfilled(int32_t count) = 0;
};

class Expectations : public Mutex, public ICondition
{
public:
    enum class Result : uint8_t
    {
        OK,
        TIMEOUT,
        ERROR
    };

    Expectations();
    ~Expectations() noexcept override;

    void deinit();

    Expectations(const Expectations& ) = delete;
    Expectations& operator=(const Expectations& ) = delete;

    virtual bool signal_onecall();
    virtual bool broadcast_onecall();

    bool increment_by(const int32_t amount);

    virtual Expectations::Result start_waiting(const uint64_t ms_relative_timeout, ICondition* const condition);
    virtual Expectations::Result start_waiting(const Time& abs_time, ICondition* const condition);

    bool wait_forever(ICondition* const condition);
    
    bool fullfilled(const int32_t count) override;
private:
    Expectations::Result start_waiting_internal(const Time& abs_time, ICondition* condition);
    bool start_waiting_internal(ICondition* condition);
    int32_t set_condattr();

    pthread_cond_t cond_;
    int32_t nr_of_expectations_;
};

}
}
#endif
