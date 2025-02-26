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

#ifndef SOMEIP_CONFIG_MANAGER_H
#define SOMEIP_CONFIG_MANAGER_H

#include "config_reader.h"
#include "config_types.h"
#include "enumeration_types.h"
#include "log_manager.h"

#include <ara/core/string.h>
#include <iostream>
#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
class config_manager
{
public:
    config_manager();
    virtual ~config_manager();
    // rule of five
    config_manager(const config_manager&)            = delete;
    config_manager(config_manager&&)                 = delete;
    config_manager& operator=(const config_manager&) = delete;
    config_manager& operator=(config_manager&&)      = delete;

    static config_manager& get_instance();
    bool load_json_configuration(e_config_app p_config_type, const ara::core::String& p_file_path) const;

    config_param_s<delay_t> get_sd_required_init_min(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major);
    config_param_s<delay_t> get_sd_required_init_max(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major);
    config_param_s<uint32_t> get_sd_required_rep_base(service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major);
    config_param_s<uint8_t> get_sd_required_rep_max(service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major);
    config_param_s<ttl_t> get_sd_find_ttl(service_id_t service_id, instance_id_t instance_id, major_version_t major);
    ara::core::Vector<service_discovery_config_s> get_all_required_sd_cfg(service_id_t service_id,
                                                                          major_version_t major) const;
    ara::core::Vector<std::pair<ip_endpoint_t, ara::core::String>> get_all_sd_multicast_info() const;

    application_map_t get_applications(e_config_app p_config_type) const;
    service_instance_map_t get_services(e_config_app p_config_type) const;
    service_instance_map_t get_required_services(e_config_app p_config_type) const;

    ara::core::Vector<eventgroup_id_t> get_service_eventgroup_id(e_config_app p_config_type,
                                                                 service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major);
    ara::core::Vector<eventgroup_id_t> get_required_eventgroup_id(e_config_app p_config_type,
                                                                  service_id_t service_id,
                                                                  instance_id_t instance_id,
                                                                  major_version_t major);
    std::shared_ptr<service_instance_config_s> get_service(e_config_app p_config_type,
                                                           service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major,
                                                           bool is_req_svc = false);
    client_id_t get_client_id(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major,
                              method_id_t method_id,
                              const ara::core::String& app_name,
                              bool& method_exists) const;
    std::shared_ptr<service_instance_config_s> get_required_service(e_config_app p_config_type,
                                                                    service_id_t service_id,
                                                                    instance_id_t instance_id,
                                                                    major_version_t major);
    std::shared_ptr<method_config_s> get_method_cfg_response(service_id_t service_id,
                                                             instance_id_t instance_id,
                                                             major_version_t major,
                                                             method_id_t method_id) const;
    std::shared_ptr<method_config_s> get_method_cfg_request(service_id_t service_id,
                                                            instance_id_t instance_id,
                                                            major_version_t major,
                                                            method_id_t method_id) const;
    std::shared_ptr<eventgroup_config_s> get_services_eventgroup(e_config_app p_config_type,
                                                                 service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major,
                                                                 eventgroup_id_t eventgroup_id) const;
    std::shared_ptr<eventgroup_config_s> get_required_eventgroup(e_config_app p_config_type,
                                                                 service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major,
                                                                 eventgroup_id_t eventgroup_id) const;
    std::shared_ptr<eventgroup_config_s> get_aa_services_eventgroup(service_id_t service_id,
                                                                    instance_id_t instance_id,
                                                                    major_version_t major,
                                                                    eventgroup_id_t eventgroup_id) const;
    ara::core::Vector<eventgroup_id_t> get_services_eventgroup_id_list(service_id_t service_id,
                                                                       instance_id_t instance_id,
                                                                       major_version_t major,
                                                                       event_id_t event_id);
    ara::core::Vector<eventgroup_id_t> get_req_services_eventgroup_id_list(service_id_t service_id,
                                                                       instance_id_t instance_id,
                                                                       major_version_t major,
                                                                       event_id_t event_id);
    std::shared_ptr<service_instance_config_s> get_required_service(service_id_t service_id,
                                                                    const ip_endpoint_t& dst) const;
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static std::shared_ptr<event_config_s> get_event(std::shared_ptr<service_instance_config_s> service_instance,
                                                     event_id_t event_id);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static protocol_type get_eventgroup_protocol(std::shared_ptr<service_instance_config_s> service,
                                                 eventgroup_id_t eventgroup_id,
                                                 event_id_t event_id);
    uint16_t get_maximum_threads(e_config_app p_config_type) const;
    uint16_t get_maximum_timers(e_config_app p_config_type) const;
    uint16_t get_maximum_dispatch_threads() const;
    uint32_t get_dispatch_queue_limit() const;

    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    std::shared_ptr<someip_config_s> m_aa_config;
    std::shared_ptr<someip_config_s> m_sd_config;
    std::shared_ptr<config_reader> m_cfg_reader;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
