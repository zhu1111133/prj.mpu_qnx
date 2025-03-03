#ifndef SOMEIP_MAP_HANDLER_H
#define SOMEIP_MAP_HANDLER_H

#include "someip_map_types.h"

namespace ara
{
namespace com
{
namespace someip
{
class someip_map_handler
{
public:
    tx_request_info_ptr_t get_tx_request(request_id_t request_id);
    void add_tx_request(request_id_t request_id, tx_request_info_ptr_t request_info);
    tx_request_route_ptr_t get_tx_request_route(service_id_t service,
                                                instance_id_t instance,
                                                major_version_t major);  
};

extern someip_map_handler m_someip_map_handler;

} // namespace someip
} // namespace com
} // namespace ara

#endif
