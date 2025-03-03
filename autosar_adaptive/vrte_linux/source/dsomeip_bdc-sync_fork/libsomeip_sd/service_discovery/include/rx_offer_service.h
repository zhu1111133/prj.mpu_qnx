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

#ifndef SOMEIP_LIB_SD_RX_OFFER_H
#define SOMEIP_LIB_SD_RX_OFFER_H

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

namespace ara
{
namespace com
{
namespace someip
{
using offer_ttl_expire_cbk_t = std::function<
    void(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver, minor_version_t minor_ver)>;
using offer_response_cbk_t
    = std::function<void(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver)>;
using option_ptr_t = std::shared_ptr<option_impl>;
using option_arr_t = ara::core::Vector<option_ptr_t>;

class rx_offer_service : public std::enable_shared_from_this<rx_offer_service>
{
public:
    rx_offer_service();
    rx_offer_service(service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major_ver,
                     minor_version_t minor_ver);
    ~rx_offer_service();
    // rule of five
    rx_offer_service(const rx_offer_service&)            = delete;
    rx_offer_service(rx_offer_service&&)                 = delete;
    rx_offer_service& operator=(const rx_offer_service&) = delete;
    rx_offer_service& operator=(rx_offer_service&&)      = delete;

    void set_service_id(service_id_t service_id);
    void set_instance_id(instance_id_t instance_id);
    void set_major_ver(major_version_t major_ver);
    void set_minor_ver(minor_version_t minor_ver);
    void set_offer_ttl(uint32_t offer_ttl);
    void set_offer_state(offer_service_state state);
    void set_eventgroup_list(const ara::core::Vector<eventgroup_id_t>& eventgroup_list);
    void set_server_endpoint(const ip_endpoint_t& server_endpoint);
    void set_ipv4_options(const option_arr_t& options);

    service_id_t get_service_id() const;
    instance_id_t get_instance_id() const;
    major_version_t get_major_ver() const;
    minor_version_t get_minor_ver() const;
    uint32_t get_offer_ttl() const;
    offer_service_state get_offer_state() const;
    ara::core::Vector<eventgroup_id_t> get_eventgroup_list() const;
    ip_endpoint_t get_server_endpoint() const;
    option_arr_t get_ipv4_options() const;

    // Offer TTL Timer
    void set_offer_ttl_expire_callback(const offer_ttl_expire_cbk_t& callback);
    void start_offer_ttl_timer();
    void stop_offer_ttl_timer();
    void on_expiry_offer_ttl_timer();

    // Request-Response Timer
    void set_response_callback(const offer_response_cbk_t& callback);
    void start_response_timer(delay_t delay);
    void on_expiry_response_timer(uint8_t timer_id);

private:
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_ver;
    minor_version_t m_minor_ver;
    uint32_t m_offer_ttl;
    offer_service_state m_offer_state;
    ara::core::Vector<eventgroup_id_t> m_eventgroup_list{};
    ip_endpoint_t m_server_endpoint{};

    offer_ttl_expire_cbk_t m_offer_ttl_expire_cbk{};
    option_arr_t m_ipv4_options{};

    std::weak_ptr<timer_thread_impl> m_timer_ptr{};

    offer_response_cbk_t m_response_cbk{};
    std::mutex m_response_timers_mutex{};
    std::mutex m_offer_timer_mutex{};
    ara::core::Map<uint8_t, std::weak_ptr<timer_thread_impl>> m_response_timers{};
    uint8_t m_next_timer_id;

    uint8_t get_next_timer_id();
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_OFFER_H
