#ifndef SOMEIPSD_MESSAGE_SD_IMPL_H
#define SOMEIPSD_MESSAGE_SD_IMPL_H

#include "log_manager.h"
#include "message_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
class message_sd_impl : public message_impl, public std::enable_shared_from_this<message_sd_impl>
{
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIPSD_MESSAGE_SD_IMPL_H
