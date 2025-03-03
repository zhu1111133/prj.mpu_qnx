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

tx_request_route_ptr_t someip_map_handler::get_tx_request_route(service_id_t service,
                                                                instance_id_t instance,
                                                                major_version_t major)
{
    tx_request_route_ptr_t route_info = nullptr;
    if (service == 0x63 && instance == 0x1337) {
        return nullptr;
    }
    {
        route_info = std::make_shared<tx_request_route_s>();
        route_s udp_route;
        route_s tcp_route;

        udp_route.dst.addr = {"192.168.1.20"};
        udp_route.dst.port = 0x8157;
        tcp_route.dst.addr = {"192.168.1.20"};
        tcp_route.dst.port = 0x8157;

        route_info->udp = udp_route;
        route_info->tcp = tcp_route;
    }

    return route_info;
}
} // namespace someip
} // namespace com
} // namespace ara
