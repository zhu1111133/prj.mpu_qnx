#include "thread_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
std::function<void(void)> thread_impl::m_reset_handler;

thread_impl::thread_impl(thread_state)
{
}

thread_impl::~thread_impl()
{
    m_reset_handler = nullptr;
}

void thread_impl::init()
{
}

void thread_impl::init(std::condition_variable&)
{
}

void thread_impl::stop()
{
}

void thread_impl::run(const std::function<void(void)>& cbk)
{
    if (m_reset_handler)
    {
        m_reset_handler();
    }
    if (cbk)
    {
        cbk();
    }
}

void thread_impl::reset_instance_stub(std::function<void(void)> cbk)
{
    m_reset_handler = cbk;
}

} // namespace someip
} // namespace com
} // namespace ara