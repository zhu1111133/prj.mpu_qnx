#ifndef UTILS_TIMEOUT_HPP_INCLUDED
#define UTILS_TIMEOUT_HPP_INCLUDED

#include "utils/ITimeout.hpp"
#include "utils/ITimeoutNotificator.hpp"
#include "utils/Time.hpp"

namespace prd
{
namespace utils
{

class ITimeoutServices
{
public:
    virtual ~ITimeoutServices() noexcept = default;


    virtual bool lock() = 0;
    virtual bool unlock() = 0;
    virtual bool interrupt_server() = 0;
};

class Timeout : public utils::ITimeout
{
public:
    explicit Timeout(ITimeoutServices &services);
    ~Timeout() noexcept override
    {
        const uint32_t unused = 0;
        static_cast<void>(unused);
    }
    Timeout(const Timeout&) = delete;
    Timeout& operator=(const Timeout&) = delete;

    bool check(const Time& now, Time& min_abs_time);

    bool start(uint64_t const timeout_ms, ITimeoutNotificator& notification, void* const user_data) override;
    bool cancel() override;

private:
    ITimeoutServices &services_;
    ITimeoutNotificator* notification_;
    void* user_data_;
    Time target_time_;
    bool in_use_;

};

} /* namespace utils */
} /* namespace prd */
#endif
