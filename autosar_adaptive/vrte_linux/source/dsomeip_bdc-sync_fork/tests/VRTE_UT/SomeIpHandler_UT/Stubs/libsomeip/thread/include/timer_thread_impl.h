#ifndef SOMEIP_LIB_TMR_THR_IMPL_H
#define SOMEIP_LIB_TMR_THR_IMPL_H

#include "enumeration_types.h"

#include <atomic>
#include <chrono>
#include <functional>

namespace ara
{
namespace com
{
namespace someip
{
class timer_thread_impl
{
public:
    timer_thread_impl(thread_state init_state);

    void init();
    void stop();
    void reset_timer_thread();
    void start_timer(const std::function<void(void)>& cbk);
    void stop_timer();
    void set_timer(const std::chrono::microseconds interval, const bool is_periodic = false);
    bool is_running();

    std::atomic<thread_state> m_state;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_TMR_THR_IMPL_H