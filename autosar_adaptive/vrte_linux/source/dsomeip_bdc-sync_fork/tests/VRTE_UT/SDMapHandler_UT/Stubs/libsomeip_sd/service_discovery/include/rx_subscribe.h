#ifndef SOMEIP_LIB_SD_RX_SUBSCRIBE_H
#define SOMEIP_LIB_SD_RX_SUBSCRIBE_H

#include "primitive_types.h"
#include "sd_defines.h"

#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
class rx_subscribe : public std::enable_shared_from_this<rx_subscribe>
{
public:
    rx_subscribe()
    {
    }
    ~rx_subscribe()
    {
    }
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_SUBSCRIBE_H
