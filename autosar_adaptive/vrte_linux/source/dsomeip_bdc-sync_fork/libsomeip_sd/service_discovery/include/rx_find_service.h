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

#ifndef SOMEIP_LIB_SD_RX_FIND_H
#define SOMEIP_LIB_SD_RX_FIND_H

#include "ara/core/string.h"
#include "defines.h"
#include "log_manager.h"
#include "primitive_types.h"
#include "sd_defines.h"
#include "someip_utility.h"
#include "timer_thread_pool.h"
#include "tx_offer_service.h"

#include <ara/core/map.h>
#include <ara/core/vector.h>
#include <list>
#include <memory>
#include <mutex>
#include <stdlib.h>

namespace ara
{
namespace com
{
namespace someip
{
using tx_offer_list_t = ara::core::Vector<std::shared_ptr<tx_offer_service>>;
using rx_find_cbk_t   = std::function<void(service_id_t service_id,
                                         instance_id_t instance_id,
                                         major_version_t major_ver,
                                         minor_version_t minor_ver,
                                         const ip_endpoint_t& src_endpoint)>;

class rx_find_service : public std::enable_shared_from_this<rx_find_service>
{
    using timer_ptr_map_t = ara::core::Map<uint8_t, std::weak_ptr<timer_thread_impl>>;

public:
    rx_find_service();
    rx_find_service(service_id_t service_id,
                    instance_id_t instance_id,
                    major_version_t major_ver,
                    minor_version_t minor_ver);
    ~rx_find_service();
    // rule of five
    rx_find_service(const rx_find_service&)            = delete;
    rx_find_service(rx_find_service&&)                 = delete;
    rx_find_service& operator=(const rx_find_service&) = delete;
    rx_find_service& operator=(rx_find_service&&)      = delete;

    void set_service_id(service_id_t service_id);
    void set_instance_id(instance_id_t instance_id);
    void set_major_ver(major_version_t major_ver);
    void set_minor_ver(minor_version_t minor_ver);
    void set_offer_service_list(const tx_offer_list_t& tx_offer_list);

    service_id_t get_service_id() const;
    instance_id_t get_instance_id() const;
    major_version_t get_major_ver() const;
    minor_version_t get_minor_ver() const;
    tx_offer_list_t get_offer_service_list() const;
    size_t get_running_timers_count();

    void start_response_timer(delay_t response_delay, const ip_endpoint_t& src_endpoint);
    void set_send_offer_service_cbk(const rx_find_cbk_t& callback);

private:
    void on_expiry_response_timer(const ip_endpoint_t& src_endpoint, uint8_t timer_id);
    uint8_t get_next_timer_id();

    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_ver;
    minor_version_t m_minor_ver;
    uint8_t m_next_timer_id;

    std::mutex m_timer_ptr_map_mutex{};

    tx_offer_list_t m_offer_service_list{};
    timer_ptr_map_t m_timer_ptr_map{};

    rx_find_cbk_t m_send_offer_service_cbk{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_FIND_H
