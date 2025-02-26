#ifndef SOMEIP_LIB_MESSAGE_FACTORY_H_
#define SOMEIP_LIB_MESSAGE_FACTORY_H_

#include "eventgroup_entry_impl.h"
#include "ip_option_impl.h"
#include "message_sd_impl.h"

#include <ara/core/map.h>

namespace ara
{
namespace com
{
namespace someip
{
using ip_option_ptr_t = std::shared_ptr<ip_option_impl>;

class sd_message_factory
{
public:
    sd_message_factory()
    {
    }
    ~sd_message_factory()
    {
    }
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_MESSAGE_FACTORY_H_
