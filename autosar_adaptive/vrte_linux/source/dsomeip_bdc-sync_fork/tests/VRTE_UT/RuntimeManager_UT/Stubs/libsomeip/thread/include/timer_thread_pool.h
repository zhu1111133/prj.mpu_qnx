#ifndef SOMEIP_LIB_TMR_THR_POOL_H
#define SOMEIP_LIB_TMR_THR_POOL_H

#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
class timer_thread_pool
{
public:
    timer_thread_pool();
    void set_max_size(size_t pool_size);
};

extern timer_thread_pool m_tmr_thr_pool;

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_TMR_THR_POOL_H