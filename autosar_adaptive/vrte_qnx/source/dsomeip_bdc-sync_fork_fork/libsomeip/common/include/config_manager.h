//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
/**
 * \brief Message class used for methods used to load the configuration from json
 */
class config_manager
{
public:
    /**
     * \brief Constructor
     */
    config_manager();
    /**
     * \brief Destructor
     */
    virtual ~config_manager();
    // rule of five
    config_manager(const config_manager&) = delete;
    config_manager(config_manager&&)      = delete;
    config_manager& operator=(const config_manager&) = delete;
    config_manager& operator=(config_manager&&) = delete;
    /**
     * \brief Gets instance of config_manager class
     * \return instance of config_manager class
     */
    static config_manager& get_instance();
    /**
     * \brief Loads json files
     * \param[in] p_config_type Configuration type either SD or AA
     * \param[in] p_file_path Json file path
     * \return True if loading json file is successful, otherwise False
     */
    bool load_json_configuration(e_config_app p_config_type, const ara::core::String& p_file_path) const;
    /**
     * \brief Gets json information for minimum delay
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \return information for minimum delay set in required services json
     */
    config_param_s<delay_t> get_sd_required_init_min(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major);
    /**
     * \brief Gets json information for maximum delay
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \return information for maximum delay set in required services json
     */
    config_param_s<delay_t> get_sd_required_init_max(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major);

    /**
     * \brief Gets json information for repetition phase base delay
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \return information for repetition phase base delay set in required services json
     */
    config_param_s<uint32_t> get_sd_required_rep_base(service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major);
    /**
     * \brief Gets json information for repetition phase max delay
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \return information for repetition phase max delay set in required services json
     */
    config_param_s<uint8_t> get_sd_required_rep_max(service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major);
    /**
     * \brief Gets json information for find TTL value
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \return information for find TTL value
     */
    config_param_s<ttl_t> get_sd_find_ttl(service_id_t service_id, instance_id_t instance_id, major_version_t major);
    /**
     * \brief Gets SD json information for required services
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \return list of information for service discovery configuration values
     */
    ara::core::Vector<service_discovery_config_s> get_all_required_sd_cfg(service_id_t service_id,
                                                                          major_version_t major) const;
    /**
     * \brief Gets multicast information for SD in JSON
     * \return list of multicast endpoints
     */
    ara::core::Vector<std::pair<ip_endpoint_t, ara::core::String>> get_all_sd_multicast_info() const;
    /**
     * \brief Gets json information of applications available
     * \param[in] p_config_type Configuration type either SD or AA
     * \return list of applications
     */
    application_map_t get_applications(e_config_app p_config_type) const;
    /**
     * \brief Gets json information of services available
     * \param[in] p_config_type Configuration type either SD or AA
     * \return list of services
     */
    service_instance_map_t get_services(e_config_app p_config_type) const;
    /**
     * \brief Gets json information of required services available
     * \param[in] p_config_type Configuration type either SD or AA
     * \return list of required services
     */
    service_instance_map_t get_required_services(e_config_app p_config_type) const;
    /**
     * \brief Gets json information for all eventgroup IDs
     * \param[in] p_config_type Configuration type either SD or AA
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \return list of all services eventgroup IDs
     */
    ara::core::Vector<eventgroup_id_t> get_service_eventgroup_id(e_config_app p_config_type,
                                                                 service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major);
    /**
     * \brief Gets json information for all eventgroup IDs
     * \param[in] p_config_type Configuration type either SD or AA
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \return list of all required services eventgroup IDs
     */
    ara::core::Vector<eventgroup_id_t> get_required_eventgroup_id(e_config_app p_config_type,
                                                                  service_id_t service_id,
                                                                  instance_id_t instance_id,
                                                                  major_version_t major);
    /**
     * \brief Gets json information for services
     * \param[in] p_config_type Configuration type either SD or AA
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \return configuration member values, otherwise nullptr
     */
    std::shared_ptr<service_instance_config_s> get_service(e_config_app p_config_type,
                                                           service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major,
                                                           bool is_req_svc = false);
    /**
     * \brief Gets json information of a client ID
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \param[in] method_id Method ID of the service or service instance
     * \param[in] app_name Application name of AA
     * \param[out] method_exists Checks whether method is defined as client-server operation
     * \return client ID
     */
    client_id_t get_client_id(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major,
                              method_id_t method_id,
                              const ara::core::String& app_name,
                              bool& method_exists) const;
    /**
     * \brief Gets json information of a specific required service
     * \param[in] p_config_type Configuration type either SD or AA
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \return required service information
     */
    std::shared_ptr<service_instance_config_s> get_required_service(e_config_app p_config_type,
                                                                    service_id_t service_id,
                                                                    instance_id_t instance_id,
                                                                    major_version_t major);
    /**
     * \brief Gets json information of a specific required method
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \param[in] method_id Method ID of the service or service instance
     * \return required method information
     */
    std::shared_ptr<method_config_s> get_method_cfg_response(service_id_t service_id,
                                                             instance_id_t instance_id,
                                                             major_version_t major,
                                                             method_id_t method_id) const;
    /**
     * \brief Gets json information of a specific request method
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \param[in] method_id Method ID of the service or service instance
     * \return request method information
     */
    std::shared_ptr<method_config_s> get_method_cfg_request(service_id_t service_id,
                                                            instance_id_t instance_id,
                                                            major_version_t major,
                                                            method_id_t method_id) const;
    /**
     * \brief Gets list of events from services eventgroup
     * \param[in] p_config_type Configuration type either SD or AA
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of a group of events inside a service
     * \return eventgroup configuration member values, otherwise nullptr
     */
    std::shared_ptr<eventgroup_config_s> get_services_eventgroup(e_config_app p_config_type,
                                                                 service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major,
                                                                 eventgroup_id_t eventgroup_id) const;
    /**
     * \brief Gets list of events from required services eventgroup
     * \param[in] p_config_type Configuration type either SD or AA
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of a group of events inside a service
     * \return eventgroup configuration member values, otherwise nullptr
     */
    std::shared_ptr<eventgroup_config_s> get_required_eventgroup(e_config_app p_config_type,
                                                                 service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major,
                                                                 eventgroup_id_t eventgroup_id) const;
    /**
     * \brief Gets list of events from eventgroup using AA json file
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \param[in] eventgroup_id Eventgroup ID of a group of events inside a service
     * \return eventgroup configuration member values, otherwise nullptr
     */
    std::shared_ptr<eventgroup_config_s> get_aa_services_eventgroup(service_id_t service_id,
                                                                    instance_id_t instance_id,
                                                                    major_version_t major,
                                                                    eventgroup_id_t eventgroup_id) const;
    /**
     * \brief Gets json information of eventgroups the event belongs to
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \param[in] event_id Event ID of the service or service instance
     * \return list of eventgroup ids which the event belongs
     */
    ara::core::Vector<eventgroup_id_t> get_services_eventgroup_id_list(service_id_t service_id,
                                                                       instance_id_t instance_id,
                                                                       major_version_t major,
                                                                       event_id_t event_id);
    /**
     * \brief Gets json information of eventgroups the event belongs to
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major Version of the service or service instance
     * \param[in] event_id Event ID of the service or service instance
     * \return list of eventgroup ids which the event belongs
     */
    ara::core::Vector<eventgroup_id_t> get_req_services_eventgroup_id_list(service_id_t service_id,
                                                                           instance_id_t instance_id,
                                                                           major_version_t major,
                                                                           event_id_t event_id);
    /**
     * \brief Gets json information of instance ID using service ID and destination endpoint
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] dst Destination endpoint
     * \return service instance config values
     */
    std::shared_ptr<service_instance_config_s> get_required_service(service_id_t service_id,
                                                                    const ip_endpoint_t& dst) const;
    /**
     * \brief Gets event config values
     * \param[in] service_instance service instance of m_aa_config
     * \return event config values
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static std::shared_ptr<event_config_s> get_event(std::shared_ptr<service_instance_config_s> service_instance,
                                                     event_id_t event_id);
    /**
     * \brief Gets Transport protocol to use based on service, instance and eventgroup ids
     * \param[in] service_instance_config_s shared_ptr for service-instance configuration
     * \param[in] eventgroup_id_t eventgroup id of the service-instance
     * \param[in] event_id_t event id of the service-instance-eventgroup
     * \return protocol_type as transport protocol
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    static protocol_type get_eventgroup_protocol(std::shared_ptr<service_instance_config_s> service,
                                                 eventgroup_id_t eventgroup_id,
                                                 event_id_t event_id);
    /**
     * \brief Gets the maximum threads from thread config of AA or SD
     * \param[in] p_config_type Configuration type, either AA or SD
     * \return Maximum threads based on configuration type
     */
    uint8_t get_maximum_threads(e_config_app p_config_type) const;
    /**
     * \brief Gets the maximum timers from thread config of AA or SD
     * \param[in] p_config_type Configuration type, either AA or SD
     * \return Maximum timers based on configuration type
     */
    uint8_t get_maximum_timers(e_config_app p_config_type) const;
    /**
     * \brief Gets the maximum dispatch threads from thread config of AA
     *
     * \return Maximum dispatch threads of AA
     */
    uint8_t get_maximum_dispatch_threads() const;
    /**
     * \brief Gets the dispatch queue limit from thread config of AA
     *
     * \return Dispatch queue limit of AA
     */
    uint32_t get_dispatch_queue_limit() const;
    /**
     * \brief Gets the method response timeout of AA in seconds
     *
     * \return the method response timeout of AA in seconds
     */
    uint32_t get_method_reponse_timeout() const;
    /**
     * @brief Get the SD socket polling timeout properties
     * 
     * @return the timeout and polling period in milliseconds 
     */
    socket_op_timeout_s get_sd_sock_polling_timeout() const;
    /**
     * @brief Get the SOMEIP socket polling timeout properties
     * 
     * @return the timeout and polling period in milliseconds 
     */
    socket_op_timeout_s get_someip_sock_polling_timeout() const;
    /**
     * \brief Gets the value of the multicast_loop AA or SD
     *
     * \return 1 if the multicast_loop is enable or 0 if it is disable
     */
    bool get_multicast_loop(e_config_app p_config_type) const;
    /**
     * \brief Gets the monitor link state period of SD in seconds
     *
     * \return the monitor link state period of SD in seconds
    */
    uint32_t get_monitor_link_state_period() const;

    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    std::shared_ptr<someip_config_s> m_aa_config;
    std::shared_ptr<someip_config_s> m_sd_config;
    std::shared_ptr<config_reader> m_cfg_reader;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
