#ifndef SOMEIP_LIB_SD_RX_OFFER_H
#define SOMEIP_LIB_SD_RX_OFFER_H

#include "option_impl.h"
#include "primitive_types.h"
#include "sd_defines.h"

#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
class rx_offer_service : public std::enable_shared_from_this<rx_offer_service>
{
public:
    rx_offer_service()
    {
    }
    ~rx_offer_service()
    {
    }
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_OFFER_H
