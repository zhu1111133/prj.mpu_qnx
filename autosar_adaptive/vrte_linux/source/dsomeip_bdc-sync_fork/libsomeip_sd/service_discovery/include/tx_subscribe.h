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

#ifndef SOMEIP_LIB_SD_TX_SUBSCRIBE_H
#define SOMEIP_LIB_SD_TX_SUBSCRIBE_H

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
#include <stdlib.h>

namespace ara
{
namespace com
{
namespace someip
{
struct local_subscriber_s
{
    /* RULECHECKER_comment(1, 11, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    source_endpoint_s src_endpoint{};
    uint8_t counter = 0U;
    std::weak_ptr<timer_thread_impl> timer_ptr{};
    ara::core::Vector<ara::core::String> client_name_list{};
    e_subscriber_state state{};
    bool is_retry_subscribe_running = false;
    bool stop_flag                  = false;
    bool is_sent_by_retry_subscribe = false;
    std::mutex retry_subscribe_mutex{};
    std::condition_variable retry_subscribe_cv{};
    std::condition_variable thread_end_cv{};
};

using option_ptr_t          = std::shared_ptr<option_impl>;
using option_arr_t          = ara::core::Vector<option_ptr_t>;
using tx_subscribe_cbk_t    = std::function<void(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major,
                                              eventgroup_id_t eventgroup_id,
                                              const source_endpoint_s& src_endpoint)>;
using endpoint_client_map_t = ara::core::Map<source_endpoint_s, std::shared_ptr<local_subscriber_s>>;

class tx_subscribe : public std::enable_shared_from_this<tx_subscribe>
{
public:
    tx_subscribe();
    tx_subscribe(service_id_t service_id,
                 instance_id_t instance_id,
                 major_version_t major_ver,
                 eventgroup_id_t eventgroup_id);
    ~tx_subscribe();
    // rule of five
    tx_subscribe(const tx_subscribe&)            = delete;
    tx_subscribe(tx_subscribe&&)                 = delete;
    tx_subscribe& operator=(const tx_subscribe&) = delete;
    tx_subscribe& operator=(tx_subscribe&&)      = delete;

    void set_service_id(service_id_t service_id);
    void set_instance_id(instance_id_t instance_id);
    void set_eventgroup_id(eventgroup_id_t eventgroup_id);
    void set_major_ver(major_version_t major_ver);
    void set_req_min_delay(config_param_s<delay_t> delay);
    void set_req_max_delay(config_param_s<delay_t> delay);
    void set_subscribe_ttl(config_param_s<delay_t> ttl);
    void set_multicast_option(const option_arr_t& option);
    void set_tx_subscribe_callback(const tx_subscribe_cbk_t& cbk);
    void set_subscribe_retry_delay(config_param_s<delay_t> delay);
    void set_subscribe_retry_max(config_param_s<uint8_t> max);
    void set_subscribe_retry_infinite(bool is_infinite);

    service_id_t get_service_id() const;
    instance_id_t get_instance_id() const;
    eventgroup_id_t get_eventgroup_id() const;
    major_version_t get_major_ver() const;
    config_param_s<delay_t> get_subscribe_ttl() const;
    config_param_s<delay_t> get_req_min_delay() const;
    config_param_s<delay_t> get_req_max_delay() const;
    option_arr_t get_multicast_option() const;
    config_param_s<delay_t> get_subscribe_retry_delay() const;
    config_param_s<uint8_t> get_subscribe_retry_max() const;
    bool is_subscribe_retry_infinite() const;

    /* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
    void add_client_endpoint(const source_endpoint_s& src_endpoint,
                             std::shared_ptr<local_subscriber_s> local_subscriber);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
    static bool add_app_name_in_list(std::shared_ptr<local_subscriber_s> local_subscriber,
                                     const ara::core::String& app_name);

    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
    static bool check_app_name_exists(std::shared_ptr<local_subscriber_s> local_subscriber,
                                      const ara::core::String& app_name);

    bool del_client_endpoint(const source_endpoint_s& src_endpoint);

    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
    static bool del_app_name_in_list(std::shared_ptr<local_subscriber_s> local_subscriber,
                                     const ara::core::String& app_name);

    size_t get_client_endpoint_count();
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", false) */
    static size_t get_app_name_count(std::shared_ptr<local_subscriber_s> local_subscriber);

    std::shared_ptr<local_subscriber_s> get_client_endpoint(const source_endpoint_s& src_endpoint);
    std::shared_ptr<local_subscriber_s> get_client_endpoint_by_counter(uint8_t counter);
    ara::core::Vector<std::shared_ptr<local_subscriber_s>> get_client_endpoint_list();

    void start_subscribe_ttl(const source_endpoint_s& src_endpoint);
    void stop_subscribe_ttl(const source_endpoint_s& src_endpoint);
    void on_expiry_subscribe_ttl(const source_endpoint_s& src_endpoint);

private:
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    eventgroup_id_t m_eventgroup_id;
    major_version_t m_major_ver;
    config_param_s<ttl_t> m_client_ttl{};

    config_param_s<delay_t> m_req_min_delay{};
    config_param_s<delay_t> m_req_max_delay{};
    option_arr_t m_multicast_option{};
    config_param_s<delay_t> m_subscribe_retry_delay{};
    config_param_s<uint8_t> m_subscribe_retry_max{};
    bool m_is_subscribe_retry_infinite;

    tx_subscribe_cbk_t m_tx_subscribe_cbk{};
    endpoint_client_map_t m_endpoint_client_map{};

    std::mutex m_endpoint_map_mutex{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_TX_SUBSCRIBE_H
