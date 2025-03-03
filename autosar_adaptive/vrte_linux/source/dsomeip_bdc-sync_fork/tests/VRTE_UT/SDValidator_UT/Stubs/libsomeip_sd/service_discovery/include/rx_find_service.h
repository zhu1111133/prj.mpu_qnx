#ifndef SOMEIP_LIB_SD_RX_FIND_H
#define SOMEIP_LIB_SD_RX_FIND_H

#include "sd_defines.h"
#include "tx_offer_service.h"

namespace ara
{
namespace com
{
namespace someip
{
using tx_offer_list_t = ara::core::Vector<std::shared_ptr<tx_offer_service>>;

class rx_find_service : public std::enable_shared_from_this<rx_find_service>
{
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_FIND_H
