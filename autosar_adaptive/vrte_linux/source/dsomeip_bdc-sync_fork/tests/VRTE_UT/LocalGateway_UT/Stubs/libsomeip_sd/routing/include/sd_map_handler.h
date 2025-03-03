#ifndef SOMEIP_LIB_SD_MAP_H
#define SOMEIP_LIB_SD_MAP_H

#include "rx_offer_service.h"

namespace ara
{
namespace com
{
namespace someip
{
struct offer_service_keys_s
{
    service_id_t service_id;
    instance_id_t instance_id;
    major_version_t major_ver;

    inline bool operator==(const offer_service_keys_s value) const
    {
        return (service_id == value.service_id && instance_id == value.instance_id && major_ver == value.major_ver);
    }

    inline bool operator<(const offer_service_keys_s value) const
    {
        return (std::tie(service_id, instance_id, major_ver)
                < std::tie(value.service_id, value.instance_id, value.major_ver));
    }
};

class sd_map_handler
{
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_MAP_H
