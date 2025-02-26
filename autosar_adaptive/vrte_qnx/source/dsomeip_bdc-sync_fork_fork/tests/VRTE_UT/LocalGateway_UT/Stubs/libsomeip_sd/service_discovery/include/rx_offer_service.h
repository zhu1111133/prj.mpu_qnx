#ifndef SOMEIP_LIB_SD_RX_OFFER_H
#define SOMEIP_LIB_SD_RX_OFFER_H

#include "ara/core/map.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "option_impl.h"
#include "primitive_types.h"
#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
using option_ptr_t = std::shared_ptr<option_impl>;
using option_arr_t = ara::core::Vector<option_ptr_t>;

class rx_offer_service : public std::enable_shared_from_this<rx_offer_service>
{
public:
    rx_offer_service() {}
    rx_offer_service(service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major_ver,
                     minor_version_t minor_ver) {}
    ~rx_offer_service() {}

    option_arr_t m_ipv4_options;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_OFFER_H
