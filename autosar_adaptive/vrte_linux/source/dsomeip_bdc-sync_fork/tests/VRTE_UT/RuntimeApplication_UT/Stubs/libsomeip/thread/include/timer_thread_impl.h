#ifndef SOMEIP_LIB_TMR_THR_IMPL_H
#define SOMEIP_LIB_TMR_THR_IMPL_H
#include "log_manager.h"

namespace ara
{
namespace com
{
namespace someip
{
class timer_thread_impl : public std::enable_shared_from_this<timer_thread_impl>{};
// Max length of thread name is 16
// https://man7.org/linux/man-pages/man3/pthread_setname_np.3.html
constexpr std::size_t THREAD_NAME_MAX_LENGTH = 16U;
} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_TMR_THR_IMPL_H