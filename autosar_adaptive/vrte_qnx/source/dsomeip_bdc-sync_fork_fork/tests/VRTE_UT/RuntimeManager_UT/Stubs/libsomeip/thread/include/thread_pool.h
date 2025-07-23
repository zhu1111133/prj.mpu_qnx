#ifndef SOMEIP_THREAD_POOL_H
#define SOMEIP_THREAD_POOL_H

#include <atomic>
#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
class thread_pool : public std::enable_shared_from_this<thread_pool>
{
public:
    thread_pool();
    void set_max_size(size_t thread_pool_size, size_t dispatcher_pool_size = 0U);
};

extern thread_pool m_thr_pool;

} // namespace someip
} // namespace com
} // namespace ara

#endif