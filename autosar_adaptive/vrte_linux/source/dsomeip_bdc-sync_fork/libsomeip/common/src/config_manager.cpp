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

#include "../include/config_manager.h"

#include <ara/core/string.h>
#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
config_manager::config_manager()
    : m_aa_config(std::make_shared<someip_config_s>()),
      m_sd_config(std::make_shared<someip_config_s>()),
      m_cfg_reader(std::make_shared<config_reader>(m_aa_config, m_sd_config))
{
}

/**
 * \brief Destructor
 */
config_manager::~config_manager()
{
}

/**
 * \brief Loads json files
 * \param[in] p_config_type Configuration type either SD or AA
 * \param[in] p_file_path Json file path
 * \return True if loading json file is successful, otherwise False
 */
bool config_manager::load_json_configuration(e_config_app p_config_type, const ara::core::String& p_file_path) const
{
    return m_cfg_reader->load_config_file(p_config_type, p_file_path);
}

/**
 * \brief Gets json information for services
 * \param[in] p_config_type Configuration type either SD or AA
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \return configuration member values, otherwise nullptr
 */
std::shared_ptr<service_instance_config_s> config_manager::get_service(e_config_app p_config_type,
                                                                       service_id_t service_id,
                                                                       instance_id_t instance_id,
                                                                       major_version_t major,
                                                                       bool is_req_svc)
{
    auto& config = (p_config_type == e_config_app::SD ? m_sd_config : m_aa_config);
    /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    service_instance_map_t services = (is_req_svc == false ? config->m_services : config->m_required_services);
    /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    const ara::core::String config_type = (p_config_type == e_config_app::SD ? "SD" : "AA");
    /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    const ara::core::String service_type = (is_req_svc == false ? "services" : "required-services");

    auto it_service = services.find(service_instance_t{service_id, instance_id, major});
    if (it_service != services.end())
    {
        return it_service->second;
    }
    else
    {
        LOG_DEBUG("could not get configuration information from"
                  << config_type << service_type << "{ service:" << HEX_FORMAT(service_id)
                  << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major) << "}")
        return nullptr;
    }
}

/**
 * \brief Gets list of events from eventgroup using AA json file
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of a group of events inside a service
 * \return eventgroup configuration member values, otherwise nullptr
 */
std::shared_ptr<eventgroup_config_s> config_manager::get_aa_services_eventgroup(service_id_t service_id,
                                                                                instance_id_t instance_id,
                                                                                major_version_t major,
                                                                                eventgroup_id_t eventgroup_id) const
{
    std::shared_ptr<eventgroup_config_s> ret = nullptr;
    auto it_service = m_aa_config->m_services.find(service_instance_t{service_id, instance_id, major});
    if (it_service != m_aa_config->m_services.end())
    {
        auto it_evtgrp = it_service->second->eventgroups.find(eventgroup_id);
        if (it_evtgrp != it_service->second->eventgroups.end())
        {
            ret = it_evtgrp->second;
        }
    }
    else
    {
        LOG_DEBUG("could not get configuration information from AA services { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "}")
    }
    return ret;
}

/**
 * \brief Gets list of events from services eventgroup
 * \param[in] p_config_type Configuration type either SD or AA
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of a group of events inside a service
 * \return eventgroup configuration member values, otherwise nullptr
 */
std::shared_ptr<eventgroup_config_s> config_manager::get_services_eventgroup(e_config_app p_config_type,
                                                                             service_id_t service_id,
                                                                             instance_id_t instance_id,
                                                                             major_version_t major,
                                                                             eventgroup_id_t eventgroup_id) const
{
    std::shared_ptr<eventgroup_config_s> ret = nullptr;
    if (e_config_app::SD == p_config_type)
    {
        auto it_service = m_sd_config->m_services.find(service_instance_t{service_id, instance_id, major});
        if (it_service != m_sd_config->m_services.end())
        {
            auto it_evtgrp = it_service->second->eventgroups.find(eventgroup_id);
            if (it_evtgrp != it_service->second->eventgroups.end())
            {
                ret = it_evtgrp->second;
            }
        }
        else
        {
            LOG_DEBUG("could not get configuration information from SD services { service:"
                      << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
        }
    }
    else
    {
        auto it_service = m_aa_config->m_services.find(service_instance_t{service_id, instance_id, major});
        if (it_service != m_aa_config->m_services.end())
        {
            auto it_evtgrp = it_service->second->eventgroups.find(eventgroup_id);
            if (it_evtgrp != it_service->second->eventgroups.end())
            {
                ret = it_evtgrp->second;
            }
        }
        else
        {
            LOG_DEBUG("could not get configuration information from AA services { service:"
                      << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
        }
    }
    return ret;
}

/**
 * \brief Gets list of events from required services eventgroup
 * \param[in] p_config_type Configuration type either SD or AA
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of a group of events inside a service
 * \return eventgroup configuration member values, otherwise nullptr
 */
std::shared_ptr<eventgroup_config_s> config_manager::get_required_eventgroup(e_config_app p_config_type,
                                                                             service_id_t service_id,
                                                                             instance_id_t instance_id,
                                                                             major_version_t major,
                                                                             eventgroup_id_t eventgroup_id) const
{
    std::shared_ptr<eventgroup_config_s> ret;
    if (e_config_app::SD == p_config_type)
    {
        auto it_service = m_sd_config->m_required_services.find(service_instance_t{service_id, instance_id, major});
        if (it_service != m_sd_config->m_required_services.end())
        {
            auto it_evtgrp = it_service->second->eventgroups.find(eventgroup_id);
            if (it_evtgrp != it_service->second->eventgroups.end())
            {
                ret = it_evtgrp->second;
            }
            else
            {
                LOG_DEBUG("could not get configuration information from SD required-services { service:"
                          << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                          << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
            }
        }
        else
        {
            LOG_DEBUG("could not get configuration information from SD required-services { service:"
                      << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
        }
    }
    else
    {
        auto it_service = m_aa_config->m_required_services.find(service_instance_t{service_id, instance_id, major});
        if (it_service != m_aa_config->m_required_services.end())
        {
            auto it_evtgrp = it_service->second->eventgroups.find(eventgroup_id);
            if (it_evtgrp != it_service->second->eventgroups.end())
            {
                ret = it_evtgrp->second;
            }
            else
            {
                LOG_DEBUG("could not get configuration information from AA required-services { service:"
                          << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                          << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
            }
        }
        else
        {
            LOG_DEBUG("could not get configuration information from AA required-services { service:"
                      << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
        }
    }

    return ret;
}

/**
 * \brief Gets Transport protocol to use based on service, instance and eventgroup ids
 * \param[in] service_instance_config_s shared_ptr for service-instance configuration
 * \param[in] eventgroup_id_t eventgroup id of the service-instance
 * \param[in] event_id_t event id of the service-instance-eventgroup
 * \return protocol_type as transport protocol
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
protocol_type config_manager::get_eventgroup_protocol(std::shared_ptr<service_instance_config_s> service,
                                                      eventgroup_id_t eventgroup_id,
                                                      event_id_t event_id)
{
    protocol_type ret                 = protocol_type::UNKNOWN;
    protocol_type event_protocol      = protocol_type::UNKNOWN;
    protocol_type eventgroup_protocol = protocol_type::INIT;

    ara::core::String addr = "";
    port_t tcp_port        = 0U;
    port_t udp_port        = 0U;

    if (service->static_sd_enabled)
    {
        addr     = service->static_sd_config.src_ip_addr.ip_addr;
        tcp_port = service->static_sd_config.src_ip_addr.tcp_port;
        udp_port = service->static_sd_config.src_ip_addr.udp_port;
    }
    else
    {
        addr     = service->src_addresses.front();
        tcp_port = service->src_ports.tcp_port;
        udp_port = service->src_ports.udp_port;
    }

    if (!addr.empty())
    {
        bool is_udp         = false;
        bool is_tcp         = false;
        bool event_is_found = false;

        auto it_evtgrp = service->eventgroups.find(eventgroup_id);
        if (it_evtgrp != service->eventgroups.end())
        {
            for (auto& event : it_evtgrp->second->events)
            {
                auto it_evt = service->events.find(event);
                if (it_evt != service->events.end())
                {
                    if (it_evt->second->is_reliable)
                    {
                        is_tcp = true;
                    }
                    else
                    {
                        is_udp = true;
                    }

                    if (event_id == event)
                    {
                        event_is_found = true;
                        if (it_evt->second->is_reliable)
                        {
                            event_protocol = protocol_type::TCP;
                        }
                        else
                        {
                            event_protocol = protocol_type::UDP;
                        }
                    }
                }
            }
        }

        if (((0U != tcp_port) || (0U != udp_port)) && (event_is_found))
        {
            if ((is_tcp) && (0U != tcp_port))
            {
                eventgroup_protocol = static_cast<protocol_type>(static_cast<uint8_t>(eventgroup_protocol)
                                                                 | static_cast<uint8_t>(protocol_type::TCP));
            }

            if ((is_udp) && (0U != udp_port))
            {
                eventgroup_protocol = static_cast<protocol_type>(static_cast<uint8_t>(eventgroup_protocol)
                                                                 | static_cast<uint8_t>(protocol_type::UDP));
            }

            if ((protocol_type::UDP_TCP != eventgroup_protocol) && ((is_udp) && (is_tcp)))
            {
                ret = static_cast<protocol_type>(static_cast<uint8_t>(eventgroup_protocol)
                                                 & static_cast<uint8_t>(event_protocol));
            }
            else
            {
                ret = eventgroup_protocol;
            }

            if (protocol_type::INIT == ret)
            {
                ret = protocol_type::UNKNOWN;
            }
        }
    }

    if (protocol_type::UNKNOWN == ret)
    {
        LOG_DEBUG("could not get transport protocol { service:"
                  << HEX_FORMAT(service->service_id) << "instance:" << HEX_FORMAT(service->instance_id)
                  << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "address:" << addr << "tcp_port:" << tcp_port
                  << "udp_port:" << udp_port << "}")
    }

    return ret;
}

/**
 * \brief Gets json information for all eventgroup IDs
 * \param[in] p_config_type Configuration type either SD or AA
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \return list of all services eventgroup IDs
 */
ara::core::Vector<eventgroup_id_t> config_manager::get_service_eventgroup_id(e_config_app p_config_type,
                                                                             service_id_t service_id,
                                                                             instance_id_t instance_id,
                                                                             major_version_t major)
{
    ara::core::Vector<eventgroup_id_t> ret;

    auto& cfg = (e_config_app::SD == p_config_type ? m_sd_config : m_aa_config);
    /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    const ara::core::String& config_type = (e_config_app::SD == p_config_type ? "SD" : "AA");

    auto it_service = cfg->m_services.find(service_instance_t{service_id, instance_id, major});
    if (it_service != cfg->m_services.end())
    {
        try
        {
            ret.reserve(it_service->second->eventgroups.size());
        }
        catch (std::exception& e)
        {
            LOG_ERROR("exception occurred:" << e.what())
        }

        for (auto& eventgroup : it_service->second->eventgroups)
        {
            ret.emplace_back(eventgroup.first);
        }
    }
    else
    {
        LOG_DEBUG("could not get configuration information from"
                  << config_type << "services { service:" << HEX_FORMAT(service_id)
                  << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major) << "}")
    }

    return ret;
}

/**
 * \brief Gets json information for all eventgroup IDs
 * \param[in] p_config_type Configuration type either SD or AA
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \return list of all required services eventgroup IDs
 */
ara::core::Vector<eventgroup_id_t> config_manager::get_required_eventgroup_id(e_config_app p_config_type,
                                                                              service_id_t service_id,
                                                                              instance_id_t instance_id,
                                                                              major_version_t major)
{
    ara::core::Vector<eventgroup_id_t> ret;

    auto& cfg = (e_config_app::SD == p_config_type ? m_sd_config : m_aa_config);
    /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    const ara::core::String& config_type = (e_config_app::SD == p_config_type ? "SD" : "AA");

    auto it_service = cfg->m_required_services.find(service_instance_t{service_id, instance_id, major});
    if (it_service != cfg->m_required_services.end())
    {
        try
        {
            ret.reserve(it_service->second->eventgroups.size());
        }
        catch (std::exception& e)
        {
            LOG_ERROR("exception occurred:" << e.what())
        }

        for (auto& eventgroup : it_service->second->eventgroups)
        {
            ret.emplace_back(eventgroup.first);
        }
    }
    else
    {
        LOG_DEBUG("could not get configuration information from"
                  << config_type << "required-services { service:" << HEX_FORMAT(service_id)
                  << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major) << "}")
    }

    return ret;
}

/**
 * \brief Gets json information for minimum delay
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \return information for minimum delay set in required services json
 */
config_param_s<delay_t> config_manager::get_sd_required_init_min(service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major)
{
    config_param_s<delay_t> ret;

    std::shared_ptr<service_instance_config_s> rqrd_services_cfg_ = get_required_service(e_config_app::SD,
                                                                                         service_id,
                                                                                         instance_id,
                                                                                         major);
    if (nullptr != rqrd_services_cfg_)
    {
        ret = rqrd_services_cfg_->initial_delay.minimum_delay;
    }

    return ret;
}

/**
 * \brief Gets json information for maximum delay
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \return information for maximum delay set in required services json
 */
config_param_s<delay_t> config_manager::get_sd_required_init_max(service_id_t service_id,
                                                                 instance_id_t instance_id,
                                                                 major_version_t major)
{
    config_param_s<delay_t> ret;

    std::shared_ptr<service_instance_config_s> rqrd_services_cfg_ = get_required_service(e_config_app::SD,
                                                                                         service_id,
                                                                                         instance_id,
                                                                                         major);
    if (nullptr != rqrd_services_cfg_)
    {
        ret = rqrd_services_cfg_->initial_delay.maximum_delay;
    }

    return ret;
}

/**
 * \brief Gets json information for repetition phase base delay
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \return information for repetition phase base delay set in required services json
 */
config_param_s<uint32_t> config_manager::get_sd_required_rep_base(service_id_t service_id,
                                                                  instance_id_t instance_id,
                                                                  major_version_t major)
{
    config_param_s<uint32_t> ret;

    std::shared_ptr<service_instance_config_s> rqrd_services_cfg_ = get_required_service(e_config_app::SD,
                                                                                         service_id,
                                                                                         instance_id,
                                                                                         major);
    if (nullptr != rqrd_services_cfg_)
    {
        ret = rqrd_services_cfg_->initial_delay.repetitions_base;
    }

    return ret;
}

/**
 * \brief Gets json information for repetition phase max delay
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \return information for repetition phase max delay set in required services json
 */
config_param_s<uint8_t> config_manager::get_sd_required_rep_max(service_id_t service_id,
                                                                instance_id_t instance_id,
                                                                major_version_t major)
{
    config_param_s<uint8_t> ret;

    std::shared_ptr<service_instance_config_s> rqrd_services_cfg_ = get_required_service(e_config_app::SD,
                                                                                         service_id,
                                                                                         instance_id,
                                                                                         major);
    if (nullptr != rqrd_services_cfg_)
    {
        ret = rqrd_services_cfg_->initial_delay.repetitions_max;
    }

    return ret;
}

/**
 * \brief Gets json information for find TTL value
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \return information for find TTL value
 */
config_param_s<ttl_t> config_manager::get_sd_find_ttl(service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major)
{
    config_param_s<ttl_t> ret;

    std::shared_ptr<service_instance_config_s> rqrd_services_cfg_ = get_required_service(e_config_app::SD,
                                                                                         service_id,
                                                                                         instance_id,
                                                                                         major);
    if (nullptr != rqrd_services_cfg_)
    {
        ret = rqrd_services_cfg_->ttl;
    }

    return ret;
}

/**
 * \brief Gets SD json information for required services
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \return list of information for service discovery configuration values
 */
ara::core::Vector<service_discovery_config_s> config_manager::get_all_required_sd_cfg(service_id_t service_id,
                                                                                      major_version_t major) const
{
    ara::core::Vector<service_discovery_config_s> ret_list;

    try
    {
        ret_list.reserve(m_sd_config->m_required_services.size());
    }
    catch (std::exception& e)
    {
        LOG_ERROR("exception occurred:" << e.what())
    }

    for (auto& req_svc : m_sd_config->m_required_services)
    {
        if ((service_id == req_svc.first.service_id) && (major == req_svc.first.major_ver))
        {
            ret_list.emplace_back(req_svc.second->sd_config);
        }
    }

    return ret_list;
}

/**
 * \brief Gets multicast information for SD in JSON
 * \return list of multicast endpoints
 */
ara::core::Vector<std::pair<ip_endpoint_t, ara::core::String>> config_manager::get_all_sd_multicast_info() const
{
    ara::core::Vector<std::pair<ip_endpoint_t, ara::core::String>> multicast_info_list;

    try
    {
        multicast_info_list.reserve(m_sd_config->m_services.size() + m_sd_config->m_required_services.size());
    }
    catch (std::exception& e)
    {
        LOG_ERROR("exception occurred:" << e.what())
    }

    for (auto& svc : m_sd_config->m_services)
    {
        if (("" != svc.second->sd_config.dst_ipv4_multicast_address) && (0U != svc.second->sd_config.port)
            && ("" != svc.second->sd_config.src_ipv4_address))
        {
            bool endpoint_exist = false;
            for (auto& endpoint : multicast_info_list)
            {
                if ((endpoint.first.first == svc.second->sd_config.dst_ipv4_multicast_address)
                    && (endpoint.first.second == svc.second->sd_config.port)
                    && (endpoint.second == svc.second->sd_config.src_ipv4_address))
                {
                    endpoint_exist = true;
                    break;
                }
            }

            if (!endpoint_exist)
            {
                multicast_info_list.emplace_back(std::make_pair(svc.second->sd_config.dst_ipv4_multicast_address,
                                                                svc.second->sd_config.port),
                                                 svc.second->sd_config.src_ipv4_address);
            }
        }
    }

    for (auto& req_svc : m_sd_config->m_required_services)
    {
        if (("" != req_svc.second->sd_config.dst_ipv4_multicast_address) && (0U != req_svc.second->sd_config.port)
            && ("" != req_svc.second->sd_config.src_ipv4_address))
        {
            bool endpoint_exist = false;
            for (auto& endpoint : multicast_info_list)
            {
                if ((endpoint.first.first == req_svc.second->sd_config.dst_ipv4_multicast_address)
                    && (endpoint.first.second == req_svc.second->sd_config.port)
                    && (endpoint.second == req_svc.second->sd_config.src_ipv4_address))
                {
                    endpoint_exist = true;
                    break;
                }
            }

            if (!endpoint_exist)
            {
                multicast_info_list.emplace_back(std::make_pair(req_svc.second->sd_config.dst_ipv4_multicast_address,
                                                                req_svc.second->sd_config.port),
                                                 req_svc.second->sd_config.src_ipv4_address);
            }
        }
    }

    return multicast_info_list;
}

/**
 * \brief Gets instance of config_manager class
 * \return instance of config_manager class
 */
config_manager& config_manager::get_instance()
{
    static config_manager the_manager;

    return the_manager;
}

/**
 * \brief Gets json information of applications available
 * \param[in] p_config_type Configuration type either SD or AA
 * \return list of applications
 */
application_map_t config_manager::get_applications(e_config_app p_config_type) const
{
    /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    return ((e_config_app::SD == p_config_type) ? m_sd_config->m_applications : m_aa_config->m_applications);
}

/**
 * \brief Gets json information of services available
 * \param[in] p_config_type Configuration type either SD or AA
 * \return list of services
 */
service_instance_map_t config_manager::get_services(e_config_app p_config_type) const
{
    /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    return ((e_config_app::SD == p_config_type) ? m_sd_config->m_services : m_aa_config->m_services);
}

/**
 * \brief Gets json information of required services available
 * \param[in] p_config_type Configuration type either SD or AA
 * \return list of required services
 */
service_instance_map_t config_manager::get_required_services(e_config_app p_config_type) const
{
    /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    return ((e_config_app::SD == p_config_type) ? m_sd_config->m_required_services : m_aa_config->m_required_services);
}

/**
 * \brief Gets json information of a specific required service
 * \param[in] p_config_type Configuration type either SD or AA
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \return required service information
 */
std::shared_ptr<service_instance_config_s> config_manager::get_required_service(e_config_app p_config_type,
                                                                                service_id_t service_id,
                                                                                instance_id_t instance_id,
                                                                                major_version_t major)
{
    std::shared_ptr<service_instance_config_s> service = nullptr;
    auto& cfg = (e_config_app::SD == p_config_type ? m_sd_config : m_aa_config);
    /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    const ara::core::String& config_type = (e_config_app::SD == p_config_type ? "SD" : "AA");

    auto it_service = cfg->m_required_services.find(service_instance_t{service_id, instance_id, major});
    if (it_service != cfg->m_required_services.end())
    {
        service = it_service->second;
    }
    else
    {
        LOG_DEBUG("could not get configuration information from"
                  << config_type << "required-services { service:" << HEX_FORMAT(service_id)
                  << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major) << "}")
    }

    return service;
}

std::shared_ptr<method_config_s> config_manager::get_method_cfg_response(service_id_t service_id,
                                                                         instance_id_t instance_id,
                                                                         major_version_t major,
                                                                         method_id_t method_id) const
{
    std::shared_ptr<method_config_s> ret = nullptr;
    auto it_service = m_aa_config->m_services.find(service_instance_t{service_id, instance_id, major});
    if (it_service != m_aa_config->m_services.end())
    {
        std::shared_ptr<service_instance_config_s> service = it_service->second;
        auto it_method                                     = service->methods.find(method_id);
        if (it_method != service->methods.end())
        {
            ret = it_method->second;
        }
    }
    else
    {
        LOG_DEBUG("could not get configuration information from AA services { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "}")
    }
    return ret;
}

std::shared_ptr<method_config_s> config_manager::get_method_cfg_request(service_id_t service_id,
                                                                        instance_id_t instance_id,
                                                                        major_version_t major,
                                                                        method_id_t method_id) const
{
    std::shared_ptr<method_config_s> ret = nullptr;
    auto it_service = m_aa_config->m_required_services.find(service_instance_t{service_id, instance_id, major});
    if (it_service != m_aa_config->m_required_services.end())
    {
        std::shared_ptr<service_instance_config_s> service = it_service->second;
        auto it_method                                     = service->methods.find(method_id);
        if (it_method != service->methods.end())
        {
            ret = it_method->second;
        }
    }
    else
    {
        LOG_DEBUG("could not get configuration information from AA required-services { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "}")
    }
    return ret;
}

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
client_id_t config_manager::get_client_id(service_id_t service_id,
                                          instance_id_t instance_id,
                                          major_version_t major,
                                          method_id_t method_id,
                                          const ara::core::String& app_name,
                                          bool& method_exists) const
{
    client_id_t ret    = 0U;
    auto find_app_name = m_aa_config->m_applications.find(app_name);

    if (find_app_name != m_aa_config->m_applications.end())
    {
        auto find_service_instance = find_app_name->second->client_ids.find(
            std::make_tuple(service_id, instance_id, major));
        if (find_service_instance != find_app_name->second->client_ids.end())
        {
            auto find_method_id = find_service_instance->second.find(method_id);
            if (find_method_id != find_service_instance->second.end())
            {
                method_exists = true;
                ret           = find_method_id->second;
            }
        }
    }
    return ret;
}

/**
 * \brief Gets json information of eventgroups the event belongs to
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \param[in] event_id Event ID of the service or service instance
 * \return list of eventgroup ids which the event belongs
 */
ara::core::Vector<eventgroup_id_t> config_manager::get_services_eventgroup_id_list(service_id_t service_id,
                                                                                   instance_id_t instance_id,
                                                                                   major_version_t major,
                                                                                   event_id_t event_id)
{
    ara::core::Vector<eventgroup_id_t> eventgroup_ids = get_service_eventgroup_id(e_config_app::AA,
                                                                                  service_id,
                                                                                  instance_id,
                                                                                  major);
    ara::core::Vector<eventgroup_id_t> eventgroup_id_list;

    try
    {
        eventgroup_id_list.reserve(eventgroup_ids.size());
    }
    catch (std::exception& e)
    {
        LOG_ERROR("exception occurred:" << e.what())
    }

    if (false == eventgroup_ids.empty())
    {
        for (auto& eventgrp : eventgroup_ids)
        {
            std::shared_ptr<eventgroup_config_s> get_eventgroup = get_services_eventgroup(e_config_app::AA,
                                                                                          service_id,
                                                                                          instance_id,
                                                                                          major,
                                                                                          eventgrp);
            if (nullptr != get_eventgroup)
            {
                for (auto& event : get_eventgroup->events)
                {
                    if (event_id == event)
                    {
                        eventgroup_id_list.emplace_back(eventgrp);
                    }
                }
            }
        }
    }
    return eventgroup_id_list;
}

/**
 * \brief Gets json information of eventgroups the event belongs to
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \param[in] event_id Event ID of the service or service instance
 * \return list of eventgroup ids which the event belongs
 */
ara::core::Vector<eventgroup_id_t> config_manager::get_req_services_eventgroup_id_list(service_id_t service_id,
                                                                                   instance_id_t instance_id,
                                                                                   major_version_t major,
                                                                                   event_id_t event_id)
{
    ara::core::Vector<eventgroup_id_t> eventgroup_ids = get_required_eventgroup_id(e_config_app::AA,
                                                                                  service_id,
                                                                                  instance_id,
                                                                                  major);
    ara::core::Vector<eventgroup_id_t> eventgroup_id_list;

    try
    {
        eventgroup_id_list.reserve(eventgroup_ids.size());
    }
    catch (std::exception& e)
    {
        LOG_ERROR("exception occurred:" << e.what())
    }

    if (false == eventgroup_ids.empty())
    {
        for (auto& eventgrp : eventgroup_ids)
        {
            std::shared_ptr<eventgroup_config_s> get_eventgroup = get_required_eventgroup(e_config_app::AA,
                                                                                          service_id,
                                                                                          instance_id,
                                                                                          major,
                                                                                          eventgrp);
            if (nullptr != get_eventgroup)
            {
                for (auto& event : get_eventgroup->events)
                {
                    if (event_id == event)
                    {
                        eventgroup_id_list.emplace_back(eventgrp);
                    }
                }
            }
        }
    }
    return eventgroup_id_list;
}

/**
 * \brief Gets json information of instance ID using service ID and destination endpoint
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] dst Destination endpoint
 * \return service instance config values
 */
std::shared_ptr<service_instance_config_s> config_manager::get_required_service(service_id_t service_id,
                                                                                const ip_endpoint_t& dst) const
{
    std::shared_ptr<service_instance_config_s> ret = nullptr;
    for (auto& req_svc : m_aa_config->m_required_services)
    {
        if (req_svc.second->service_id == service_id)
        {
            if (req_svc.second->static_sd_enabled)
            {
                ip_endpoint_t static_multicast_endpoint = req_svc.second->static_sd_config.src_multicast_ip_addr;
                ip_endpoint_t static_tcp_endpoint(req_svc.second->static_sd_config.src_ip_addr.ip_addr,
                                                  req_svc.second->static_sd_config.src_ip_addr.tcp_port);
                ip_endpoint_t static_udp_endpoint(req_svc.second->static_sd_config.src_ip_addr.ip_addr,
                                                  req_svc.second->static_sd_config.src_ip_addr.udp_port);
                // Check if dst endpoint is found in static configuration
                if ((dst == static_tcp_endpoint) || (dst == static_udp_endpoint) || (dst == static_multicast_endpoint))
                {
                    ret = req_svc.second;
                    break;
                }
            }
            else
            {
                // Check if dst endpoint is found in src_addresses vector (unicast address and port)
                auto itr = std::find(req_svc.second->src_addresses.begin(),
                                     req_svc.second->src_addresses.end(),
                                     dst.first);
                if (itr != req_svc.second->src_addresses.end())
                {
                    if ((req_svc.second->src_ports.udp_port == dst.second)
                        || (req_svc.second->src_ports.tcp_port == dst.second))
                    {
                        ret = req_svc.second;
                        break;
                    }
                }
            }
        }
    }
    return ret;
}

/**
 * \brief Gets event config values
 * \param[in] service_instance service instance of m_aa_config
 * \return event config values
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
std::shared_ptr<event_config_s> config_manager::get_event(std::shared_ptr<service_instance_config_s> service_instance,
                                                          event_id_t event_id)
{
    std::shared_ptr<event_config_s> ret = nullptr;
    if (service_instance != nullptr)
    {
        auto it_event = service_instance->events.find(event_id);
        if (it_event != service_instance->events.end())
        {
            ret = it_event->second;
        }
    }

    return ret;
}

/**
 * \brief Gets the maximum threads from thread config of AA or SD
 * \param[in] p_config_type Configuration type, either AA or SD
 * \return Maximum threads based on configuration type
 */
uint16_t config_manager::get_maximum_threads(e_config_app p_config_type) const
{
    if (p_config_type == e_config_app::AA)
    {
        return m_aa_config->m_thread_config.max_threads;
    }
    else
    {
        return m_sd_config->m_thread_config.max_threads;
    }
}

/**
 * \brief Gets the maximum timers from thread config of AA or SD
 * \param[in] p_config_type Configuration type, either AA or SD
 * \return Maximum timers based on configuration type
 */
uint16_t config_manager::get_maximum_timers(e_config_app p_config_type) const
{
    if (p_config_type == e_config_app::AA)
    {
        return m_aa_config->m_thread_config.max_timers;
    }
    else
    {
        return m_sd_config->m_thread_config.max_timers;
    }
}

/**
 * \brief Gets the maximum dispatch threads from thread config of AA
 *
 * \return Maximum dispatch threads of AA
 */
uint16_t config_manager::get_maximum_dispatch_threads() const
{
    return m_aa_config->m_thread_config.max_dispatchers;
}

/**
 * \brief Gets the dispatch queue limit from thread config of AA
 *
 * \return Dispatch queue limit of AA
 */
uint32_t config_manager::get_dispatch_queue_limit() const
{
    return m_aa_config->m_thread_config.dispatch_queue_limit;
}

} // namespace someip
} // namespace com
} // namespace ara
