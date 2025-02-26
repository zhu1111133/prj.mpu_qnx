#ifndef SOMEIP_MAP_HANDLER_H
#define SOMEIP_MAP_HANDLER_H

#include "handler_types.h"
#include "primitive_types.h"
#include "someip_constants.h"
#include "someip_map_types.h"
#include "someip_types.h"

#include <algorithm>
#include <ara/core/map.h>
#include <mutex>

namespace ara
{
namespace com
{
namespace someip
{
enum class e_map_entry_state
{
    E_ADDED,
    E_DELETED
};

using tx_request_route_handler_t = std::function<void(tx_route_key_s, tx_request_route_ptr_t, e_map_entry_state)>;
using rx_request_route_handler_t = std::function<void(const rx_route_key_s&, rx_request_route_ptr_t, e_map_entry_state)>;

using eventgroup_event_pair_t      = std::pair<eventgroup_id_t, ara::core::Vector<event_id_t>>;
using eventgroup_event_list_pair_t = ara::core::Vector<eventgroup_event_pair_t>;

class someip_map_handler
{
public:
    std::shared_ptr<tx_subscribe_info> get_tx_subscribe(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        eventgroup_id_t eventgroup_id,
                                                        major_version_t major);

    tx_subscribe_map_t get_tx_subscribe_map();
    e_return_code get_multicast_instance(service_id_t service_id,
                                         event_id_t event_id,
                                         const ip_endpoint_t& dst,
                                         instance_id_t& instance,
                                         major_version_t& major);

    rx_eventgroup_endpoints_t get_rx_subscribe_endpoints(service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major,
                                                         eventgroup_id_t eventgroup_id);
    tx_request_route_map_t get_tx_request_route_map();
    tx_request_route_ptr_t get_tx_request_route(service_id_t service, instance_id_t instance, major_version_t major);
    rx_request_route_ptr_t get_rx_request_route(const ip_endpoint_sock_s& src,
                                                bool is_reliable,
                                                service_id_t service,
                                                major_version_t major);

    void add_tx_route_event(service_id_t service,
                            instance_id_t instance,
                            major_version_t major,
                            event_id_t event_id,
                            tx_route_event_ptr_t route_info);

    tx_route_event_ptr_t get_tx_route_event(service_id_t service,
                                            instance_id_t instance,
                                            major_version_t major,
                                            event_id_t event_id);

    void add_rx_request(rx_request_key_s request_key, rx_request_info_ptr_t request_info);
    void del_rx_request(rx_request_key_s request_key);
    rx_request_info_ptr_t get_rx_request(rx_request_key_s request_key);

    // APIs for map with sent requests
    void add_tx_request(request_id_t request_id, tx_request_info_ptr_t request_info);
    void del_tx_request(request_id_t request_id = 0);
    tx_request_info_ptr_t get_tx_request(request_id_t request_id);
    tx_request_map_t get_tx_request_map() const;

    void add_tx_session(session_id_t session);
    void del_tx_session(session_id_t session = 0);
    e_session_flag get_tx_session(session_id_t session);

    void clear_all_someip_maps();

    void add_initial_event(service_id_t service,
                           instance_id_t instance,
                           major_version_t major,
                           eventgroup_id_t eventgroup,
                           event_id_t event,
                           const ip_endpoint_t& src_endpoint,
                           const ip_endpoint_t& dst_endpoint,
                           const ara::core::Vector<uint8_t>& msg,
                           bool is_reliable);

    std::shared_ptr<tx_subscribe_info> get_event_info(service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major,
                                                      const ip_endpoint_t& dst,
                                                      event_id_t event);

    tx_request_route_map_t m_tx_request_route;
    tx_request_map_t m_tx_request;
};

extern someip_map_handler m_someip_map_handler;

} // namespace someip
} // namespace com
} // namespace ara

#endif
