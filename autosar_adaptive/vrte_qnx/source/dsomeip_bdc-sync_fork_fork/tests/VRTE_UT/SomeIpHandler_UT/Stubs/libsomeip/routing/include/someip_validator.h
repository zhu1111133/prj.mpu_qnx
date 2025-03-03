#ifndef SOMEIP_LIB_VALIDATOR_H
#define SOMEIP_LIB_VALIDATOR_H

#include "defines.h"

#include <functional>

namespace ara
{
namespace com
{
namespace someip
{

class someip_validator
{
public:
    static e_return_code validate_someip_message(ara::core::Vector<uint8_t>& msg_vec,
                                                 bool is_reliable,
                                                 const ip_endpoint_t& src_endpoint,
                                                 const ip_endpoint_t& dst_endpoint,
                                                 instance_id_t instance_id,
                                                 major_version_t major,
                                                 bool& signal_based);
    static void log_error(e_return_code return_code,
                          service_id_t service_id,
                          method_id_t method_id,
                          const ip_endpoint_t& dst_endpoint,
                          bool is_event);
};
} // namespace someip
} // namespace com
} // namespace ara

#endif