#ifndef SOMEIP_LIB_SD_RX_FIND_H
#define SOMEIP_LIB_SD_RX_FIND_H

#include "log_manager.h"
#include "primitive_types.h"
#include "sd_defines.h"
#include "tx_offer_service.h"

#include <ara/core/vector.h>
#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
using tx_offer_list_t = ara::core::Vector<std::shared_ptr<tx_offer_service>>;

class rx_find_service : public std::enable_shared_from_this<rx_find_service>
{
public:
    rx_find_service()
    {
    }
    rx_find_service(service_id_t service_id,
                    instance_id_t instance_id,
                    major_version_t major_ver,
                    minor_version_t minor_ver)
    {
    }
    ~rx_find_service()
    {
    }
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_FIND_H
