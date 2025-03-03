#include "timer_thread_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
timer_thread_impl::timer_thread_impl(thread_state init_state) : m_state(init_state)
{
}

void timer_thread_impl::init()
{
}

void timer_thread_impl::stop()
{
}

void timer_thread_impl::reset_timer_thread()
{
}

void timer_thread_impl::set_timer(const std::chrono::microseconds interval, const bool is_periodic)
{
}

void timer_thread_impl::start_timer(const std::function<void(void)>& cbk)
{
}

void timer_thread_impl::stop_timer()
{
}

bool timer_thread_impl::is_running()
{
    return true;
}

} // namespace someip
} // namespace com
} // namespace ara