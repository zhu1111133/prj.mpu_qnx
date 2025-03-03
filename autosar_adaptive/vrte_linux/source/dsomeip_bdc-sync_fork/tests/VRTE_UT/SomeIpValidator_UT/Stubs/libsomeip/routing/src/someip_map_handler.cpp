#include "someip_map_handler.h"

namespace ara
{
namespace com
{
namespace someip
{
tx_request_info_ptr_t someip_map_handler::get_tx_request(request_id_t request_id)
{
    tx_request_info_ptr_t request_info = nullptr;

    if (request_id == 0x003c0001)
    {
        request_info = std::make_shared<tx_request_info_s>();

        ip_endpoint_sock_s ip_endpoint_src;
        ip_endpoint_src.addr = {"192.168.1.20"};
        ip_endpoint_src.port = 0x8157;

        ip_endpoint_sock_s ip_endpoint_dst;
        ip_endpoint_dst.addr = {"192.168.1.10"};
        ip_endpoint_dst.port = 0x1771;

        request_info->message_id = 0x00630c12;
        request_info->src        = ip_endpoint_src;
        request_info->dst        = ip_endpoint_dst;
    }

    return request_info;
}

} // namespace someip
} // namespace com
} // namespace ara
