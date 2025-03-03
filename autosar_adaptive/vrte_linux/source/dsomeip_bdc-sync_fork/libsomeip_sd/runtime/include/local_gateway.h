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

#ifndef SOMEIP_LOCAL_GATEWAY_H
#define SOMEIP_LOCAL_GATEWAY_H

#include "primitive_types.h"
#include "sd_handler_types.h"
#include "service_discovery_manager.h"
#include "someip_utility.h"

#include <ara/core/map.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <memory>
#include <thread>

#include <queue>

namespace ara
{
namespace com
{
namespace someip
{

class local_gateway : public std::enable_shared_from_this<local_gateway>
{
public:
    local_gateway(const ara::core::String& apl_name);
    virtual ~local_gateway();
    // rule of five
    local_gateway()                                = delete;
    local_gateway(const local_gateway&)            = delete;
    local_gateway(local_gateway&&)                 = delete;
    local_gateway& operator=(const local_gateway&) = delete;
    local_gateway& operator=(local_gateway&&)      = delete;

    bool init();
    void start();
    void stop();
    void find_service(service_id_t service_id,
                      instance_id_t instance_id,
                      major_version_t major_version,
                      minor_version_t minor_version);
    void stop_find_service(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major_version,
                           minor_version_t minor_version);
    void offer_service(service_id_t service_id,
                       instance_id_t instance_id,
                       major_version_t major_version,
                       minor_version_t minor_version);
    void stop_offer_service(service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            minor_version_t minor_version);
    void subscribe(service_id_t service_id,
                   instance_id_t instance_id,
                   major_version_t major_version,
                   eventgroup_id_t eventgroup_id,
                   const ara::core::Map<protocol_type, endpoint_t>& endpoints);
    void unsubscribe(service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major_version,
                     eventgroup_id_t eventgroup_id,
                     const ara::core::Map<protocol_type, endpoint_t>& endpoints);
    void register_availability_handler(const sd_availability_handler_t& handler);
    void register_subscription_handler(const sd_subscription_handler_t& handler);
    void register_subscriber_handler(const sd_subscriber_handler_t& handler);
    void register_tcp_state_handler(const sd_tcp_state_handler_t& handler);

private:
    void on_ttl_expiry_find_service(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major_version,
                                    minor_version_t minor_version,
                                    const ara::core::String&) const;
    void on_ttl_expiry_offer_service(service_id_t service_id,
                                     instance_id_t instance_id,
                                     major_version_t major_version,
                                     minor_version_t minor_version) const;
    void on_change_availability_status(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major_version,
                                       minor_version_t minor_version,
                                       bool is_available,
                                       bool is_reboot_detected,
                                       option_arr_t& endpoint_options) const;
    void on_change_client_subscription_status(service_id_t service_id,
                                              instance_id_t instance_id,
                                              eventgroup_id_t eventgroup_id,
                                              major_version_t major,
                                              bool is_subscribed,
                                              bool has_expired,
                                              option_arr_t& endpoint_options,
                                              bool is_reboot_detected,
                                              bool is_sent) const;
    void on_change_server_subscriber_status(service_id_t service_id,
                                            instance_id_t instance_id,
                                            eventgroup_id_t eventgroup_id,
                                            major_version_t major,
                                            bool is_subscribed,
                                            bool has_expired,
                                            option_arr_t& endpoint_options,
                                            bool request_flag,
                                            bool is_sent) const;

    void request_tcp_state(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major,
                           eventgroup_id_t eventgroup_id,
                           option_arr_t& endpoint_options);

    ara::core::String m_apl_name;
    service_discovery_manager& m_sd_mgr;

    sd_availability_handler_t m_sd_availability_cbk{};
    sd_subscription_handler_t m_sd_subscription_cbk{};
    sd_subscriber_handler_t m_sd_subscriber_cbk{};
    sd_tcp_state_handler_t m_sd_tcp_state_cbk{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LOCAL_GATEWAY_H
