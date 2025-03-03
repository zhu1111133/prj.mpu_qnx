//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#ifndef SOMEIP_LIB_SD_RX_SUBSCRIBE_H
#define SOMEIP_LIB_SD_RX_SUBSCRIBE_H

#include "ara/core/map.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "defines.h"
#include "option_impl.h"
#include "primitive_types.h"
#include "sd_defines.h"
#include "timer_thread_pool.h"

#include <memory>
#include <mutex>
#include <set>
#include <stdlib.h>

namespace ara
{
namespace com
{
namespace someip
{
using option_ptr_t = std::shared_ptr<option_impl>;
using option_arr_t = ara::core::Vector<option_ptr_t>;

struct remote_subscriber_s
{
    /* RULECHECKER_comment(1, 11, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    uint32_t counter = 0U;
    e_subscriber_state state{};
    uint32_t server_ttl = 0U;
    event_endpoint_s event_endpoint{};
    ip_endpoint_t src_endpoint{};
    ip_endpoint_t dst_endpoint{};
    option_arr_t ipv4_options{};
    bool should_invoke_callback = false;
    bool init_requested_flag    = true;
    ara::core::String server_app_name{};
};

using rx_subscribe_cbk_t        = std::function<void(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major,
                                              eventgroup_id_t eventgroup_id,
                                              const event_endpoint_s& event_endpoint)>;
using remote_subscribers_list_t = ara::core::Vector<std::shared_ptr<remote_subscriber_s>>;

class rx_subscribe : public std::enable_shared_from_this<rx_subscribe>
{
public:
    rx_subscribe();
    rx_subscribe(service_id_t service_id,
                 instance_id_t instance_id,
                 eventgroup_id_t eventgroup_id,
                 major_version_t major_ver);
    ~rx_subscribe();
    // rule of five
    rx_subscribe(const rx_subscribe&)            = delete;
    rx_subscribe(rx_subscribe&&)                 = delete;
    rx_subscribe& operator=(const rx_subscribe&) = delete;
    rx_subscribe& operator=(rx_subscribe&&)      = delete;

    void set_service_id(service_id_t service_id);
    void set_instance_id(instance_id_t instance_id);
    void set_eventgroup_id(eventgroup_id_t eventgroup_id);
    void set_major_ver(major_version_t major_ver);
    void set_rx_subscribe_callback(const rx_subscribe_cbk_t& cbk);

    service_id_t get_service_id() const;
    instance_id_t get_instance_id() const;
    eventgroup_id_t get_eventgroup_id() const;
    major_version_t get_major_ver() const;
    remote_subscribers_list_t get_clients_list();
    size_t get_client_count();
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
    bool add_client_to_list(std::shared_ptr<remote_subscriber_s> remote_subscriber);
    std::shared_ptr<remote_subscriber_s> find_client_in_list(const event_endpoint_s& event_endpoint);
    bool del_client_from_list(const event_endpoint_s& event_endpoint);
    void start_server_subscribe_ttl_timer(const event_endpoint_s& event_endpoint, uint32_t ttl);
    void stop_server_subscribe_ttl_timer(const event_endpoint_s& event_endpoint);
    void on_expiry_server_subscribe_ttl_timer(const event_endpoint_s& event_endpoint);

private:
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_ver;
    eventgroup_id_t m_eventgroup_id;
    remote_subscribers_list_t m_clients_list{};
    ara::core::Map<event_endpoint_s, std::weak_ptr<timer_thread_impl>> m_timer_map{};

    std::mutex m_subscribers_mutex{};
    std::mutex m_timers_mutex{};
    rx_subscribe_cbk_t m_rx_subscribe_cbk{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_SUBSCRIBE_H
