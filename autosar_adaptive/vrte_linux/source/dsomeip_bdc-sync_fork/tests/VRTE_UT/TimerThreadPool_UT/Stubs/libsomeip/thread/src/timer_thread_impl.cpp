#include "timer_thread_impl.h"

namespace ara
{
namespace com
{
namespace someip
{

timer_thread_impl::timer_thread_impl(thread_state init_state)
    : m_state(init_state), m_running(false), m_stop(false), m_restart(false)
{
}

timer_thread_impl::~timer_thread_impl()
{
    m_running.store(false, std::memory_order_release);
    m_stop.store(false, std::memory_order_release);
    m_restart.store(false, std::memory_order_release);
}

void timer_thread_impl::init()
{
}

void timer_thread_impl::stop()
{
    m_stop.store(true, std::memory_order_release);
}

void timer_thread_impl::reset_timer_thread()
{
    m_restart.store(true, std::memory_order_release);
}

bool timer_thread_impl::is_running() const
{
    return (m_running.load(std::memory_order_acquire));
}

} // namespace someip
} // namespace com
} // namespace ara