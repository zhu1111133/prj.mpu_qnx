#ifndef SOMEIP_LIB_SD_DEFINES_H
#define SOMEIP_LIB_SD_DEFINES_H

#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{
enum class service_phase : uint8_t
{
    INIT         = 0x00,
    INITIAL_WAIT = 0x01,
    REPETITION   = 0x02,
    MAIN         = 0x03,
};

struct src_dst_endpoint_s
{
    ip_endpoint_t src_endpoint;
    ip_endpoint_t dst_endpoint;

    inline bool operator==(const src_dst_endpoint_s& value) const
    {
        return (src_endpoint == value.src_endpoint && dst_endpoint == value.dst_endpoint);
    }

    inline bool operator<(const src_dst_endpoint_s& value) const
    {
        return (std::tie(src_endpoint, dst_endpoint) < std::tie(value.src_endpoint, value.dst_endpoint));
    }
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_DEFINES_H
