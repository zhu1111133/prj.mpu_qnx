#ifndef SOMEIP_THREAD_IMPL_H
#define SOMEIP_THREAD_IMPL_H
#include "enumeration_types.h"

#include <atomic>
#include <condition_variable>
#include <functional>
#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
class thread_impl : public std::enable_shared_from_this<thread_impl>
{
public:
    thread_impl(thread_state init_state);
    ~thread_impl();
    void init();
    void init(std::condition_variable& available_cv);
    void stop();
    void run(const std::function<void(void)>& cbk);
    std::atomic<thread_state> m_state;
    static void reset_instance_stub(std::function<void(void)> cbk);
    static std::function<void(void)> m_reset_handler;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif