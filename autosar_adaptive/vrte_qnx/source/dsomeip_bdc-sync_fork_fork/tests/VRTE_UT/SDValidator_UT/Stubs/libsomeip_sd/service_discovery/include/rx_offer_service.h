#ifndef SOMEIP_LIB_SD_RX_OFFER_H
#define SOMEIP_LIB_SD_RX_OFFER_H

#include "option_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
class rx_offer_service : public std::enable_shared_from_this<rx_offer_service>
{
public:
    minor_version_t get_minor_ver()
    {
        return m_minor_version;
    }

    minor_version_t m_minor_version;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_OFFER_H
