#include "someip_validator.h"

namespace ara
{
namespace com
{
namespace someip
{

e_return_code someip_validator::validate_someip_message(ara::core::Vector<uint8_t>& msg_vec,
                                                        bool is_reliable,
                                                        const ip_endpoint_t& src_endpoint,
                                                        const ip_endpoint_t& dst_endpoint,
                                                        instance_id_t instance_id,
                                                        major_version_t major,
                                                        bool& signal_based)
{
    e_return_code return_code = e_return_code::E_OK;

    if (src_endpoint.second == 9999)
    {
        return_code = e_return_code::E_NOT_OK;
    }

    return return_code;
}

void someip_validator::log_error(e_return_code return_code,
                                 service_id_t service_id,
                                 method_id_t method_id,
                                 const ip_endpoint_t& dst_endpoint,
                                 bool is_event)
{
}

} // namespace someip
} // namespace com
} // namespace ara
