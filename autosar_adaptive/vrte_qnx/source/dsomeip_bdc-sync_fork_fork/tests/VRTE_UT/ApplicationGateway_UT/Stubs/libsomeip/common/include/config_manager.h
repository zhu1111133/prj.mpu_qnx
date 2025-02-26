#ifndef SOMEIP_CONFIG_MANAGER_H
#define SOMEIP_CONFIG_MANAGER_H

#include "config_types.h"
#include "enumeration_types.h"

#include <ara/core/string.h>
#include <iostream>
#include <memory>

#define D_UINT8_ONE static_cast<uint8_t>(1)

namespace ara
{
namespace com
{
namespace someip
{
class config_manager
{
private:
    static uint32_t m_dispatch_queue_limit;

public:
    config_manager();
    virtual ~config_manager();

    static config_manager& get_instance();
    ara::com::someip::vlans_element_s vlan_element;

    service_instance_map_t get_services(e_config_app p_config_type) const
    {
        service_instance_map_t service_instances;
        if (p_config_type == e_config_app::AA && !empty_config_flag)
        {
            service_instance_t service_instance_1{0x0063, 0x0013, 0x01};
            std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst_1
                = std::make_shared<ara::com::someip::service_instance_config_s>();
            service_instance_inst_1->vlans.push_back(vlan_element);
            service_instance_inst_1->service_id           = service_instance_1.service_id;
            service_instance_inst_1->instance_id          = service_instance_1.instance_id;
            service_instance_inst_1->major_version.value  = service_instance_1.major_ver;
            service_instance_inst_1->major_version.is_set = true;
            service_instance_inst_1->minor_version.value  = 0x1;
            service_instance_inst_1->minor_version.is_set = true;
            service_instance_inst_1->static_sd_enabled    = true;

            service_instance_inst_1->vlans[0].src_address        = "192.168.1.10";
            service_instance_inst_1->vlans[0].src_ports.tcp_port = 5000;
            service_instance_inst_1->vlans[0].src_ports.udp_port = 6000;

            service_instance_inst_1->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
            service_instance_inst_1->static_sd_config.src_ip_addr.tcp_port = 5000;
            service_instance_inst_1->static_sd_config.src_ip_addr.udp_port = 6000;

            source_endpoint_s dst_endpoint;
            dst_endpoint.ip_addr  = "192.168.1.20";
            dst_endpoint.tcp_port = 5001;
            dst_endpoint.udp_port = 6001;
            service_instance_inst_1->static_sd_config.dst_addresses.emplace_back(dst_endpoint);

            std::shared_ptr<eventgroup_config_s> eventgroup_info = std::make_shared<eventgroup_config_s>();
            eventgroup_info->eventgroup_id                       = 0x0001;

            std::shared_ptr<event_config_s> event_info = std::make_shared<event_config_s>();
            event_info->event_id                       = 0x8001;

            service_instance_inst_1->events.emplace(0x8001, event_info);
            service_instance_inst_1->eventgroups.emplace(0x0001, eventgroup_info);

            service_instances[service_instance_1] = service_instance_inst_1;
        }
        return service_instances;
    }

    service_instance_map_t get_required_services(e_config_app p_config_type) const
    {
        service_instance_map_t service_instances;
        if (p_config_type == e_config_app::AA && !empty_config_flag)
        {
            service_instance_t service_instance_1{0x1, 0x1, 0x1};
            std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst_1
                = std::make_shared<ara::com::someip::service_instance_config_s>();
            service_instance_inst_1->service_id           = service_instance_1.service_id;
            service_instance_inst_1->instance_id          = service_instance_1.instance_id;
            service_instance_inst_1->major_version.value  = service_instance_1.major_ver;
            service_instance_inst_1->major_version.is_set = true;
            service_instance_inst_1->minor_version.value  = 0x1;
            service_instance_inst_1->minor_version.is_set = true;

            service_instances[service_instance_1] = service_instance_inst_1;

            service_instance_t service_instance_2{0x2, 0x2, 0x2};
            std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst_2
                = std::make_shared<ara::com::someip::service_instance_config_s>();
            service_instance_inst_2->service_id           = service_instance_2.service_id;
            service_instance_inst_2->instance_id          = service_instance_2.instance_id;
            service_instance_inst_2->major_version.value  = service_instance_2.major_ver;
            service_instance_inst_2->major_version.is_set = true;
            service_instance_inst_2->minor_version.value  = 0x2;
            service_instance_inst_2->minor_version.is_set = true;

            service_instances[service_instance_2] = service_instance_inst_2;

            service_instance_t service_instance_3{0x0063, 0x0013, 0x1};
            std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst_3
                = std::make_shared<ara::com::someip::service_instance_config_s>();
            service_instance_inst_3->vlans.push_back(vlan_element);
            service_instance_inst_3->service_id           = service_instance_3.service_id;
            service_instance_inst_3->instance_id          = service_instance_3.instance_id;
            service_instance_inst_3->major_version.value  = service_instance_3.major_ver;
            service_instance_inst_3->major_version.is_set = true;
            service_instance_inst_3->minor_version.value  = 0x1;
            service_instance_inst_3->minor_version.is_set = true;
            service_instance_inst_3->static_sd_enabled    = true;

            service_instance_inst_3->vlans[0].src_address        = "192.168.1.10";
            service_instance_inst_3->vlans[0].src_ports.tcp_port = 5000;
            service_instance_inst_3->vlans[0].src_ports.udp_port = 6000;

            service_instance_inst_3->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
            service_instance_inst_3->static_sd_config.src_ip_addr.tcp_port = 5000;
            service_instance_inst_3->static_sd_config.src_ip_addr.udp_port = 6000;

            source_endpoint_s dst_endpoint;
            dst_endpoint.ip_addr  = "192.168.1.20";
            dst_endpoint.tcp_port = 5001;
            dst_endpoint.udp_port = 6001;
            service_instance_inst_3->static_sd_config.dst_addresses.emplace_back(dst_endpoint);

            service_instances[service_instance_3] = service_instance_inst_3;

            service_instance_t service_instance_4{0x2, 0x4, 0x2};
            std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst_4
                = std::make_shared<ara::com::someip::service_instance_config_s>();
            service_instance_inst_4->service_id           = service_instance_4.service_id;
            service_instance_inst_4->instance_id          = service_instance_4.instance_id;
            service_instance_inst_4->major_version.value  = service_instance_4.major_ver;
            service_instance_inst_4->major_version.is_set = true;
            service_instance_inst_4->minor_version.value  = 0x2;
            service_instance_inst_4->minor_version.is_set = true;

            service_instances[service_instance_4] = service_instance_inst_4;
        }
        return service_instances;
    }

    std::shared_ptr<eventgroup_config_s> get_aa_services_eventgroup(service_id_t service_id,
                                                                    instance_id_t,
                                                                    major_version_t,
                                                                    eventgroup_id_t) const
    {
        std::shared_ptr<eventgroup_config_s> eventgroup_config = std::make_shared<eventgroup_config_s>();

        eventgroup_config->events.emplace(0x0001);

        if (service_id == 0x0008)
        {
            eventgroup_config = nullptr;
        }
        else if (service_id == 0x0007)
        {
            eventgroup_config->events.clear();
        }

        return eventgroup_config;
    }

    std::shared_ptr<service_instance_config_s> get_service(e_config_app,
                                                           service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major,
                                                           bool is_req_svc = false)
    {
        std::shared_ptr<service_instance_config_s> return_ptr = std::make_shared<service_instance_config_s>();
        return_ptr->vlans.push_back(vlan_element);

        if (instance_id == 0x0013)
        {
            if (service_id == 0x0063)
            {
                return_ptr->vlans[0].src_address        = "192.168.1.10";
                return_ptr->vlans[0].src_ports.tcp_port = 6001;
            }
            else if (service_id == 0x0064)
            {
                return_ptr->vlans[0].src_address        = "192.168.1.11";
                return_ptr->vlans[0].src_ports.tcp_port = 6000;
            }
            else if (service_id == 0xcccc)
            {
                return_ptr->static_sd_enabled = true;
            }
        }
        else if (service_id == 0xdead && instance_id == 0xbeef && is_req_svc == false) // nullptr
        {
            return_ptr = nullptr;
        }

        return return_ptr;
    }

    std::shared_ptr<service_instance_config_s> get_required_service(e_config_app,
                                                                    service_id_t service_id,
                                                                    instance_id_t instance_id,
                                                                    major_version_t major)
    {
        std::shared_ptr<service_instance_config_s> config_ret = nullptr;
        if (((service_id == 0x8) || (service_id == 0x0063) || (service_id == 0x0065) || (service_id == 0x0068))
            && (!empty_config_flag))
        {
            config_ret = std::make_shared<service_instance_config_s>();
            config_ret->vlans.push_back(vlan_element);

            config_ret->service_id  = service_id;
            config_ret->instance_id = instance_id;

            config_param_s<major_version_t> major_version;
            major_version.value       = major;
            major_version.is_set      = true;
            config_ret->major_version = major_version;

            config_param_s<minor_version_t> minor_version;
            minor_version.value       = 0x01;
            minor_version.is_set      = true;
            config_ret->minor_version = minor_version;

            initial_delay_s initial_delay;
            initial_delay.minimum_delay.value     = 10;
            initial_delay.minimum_delay.is_set    = true;
            initial_delay.maximum_delay.value     = 10;
            initial_delay.maximum_delay.is_set    = true;
            initial_delay.repetitions_base.value  = 2;
            initial_delay.repetitions_base.is_set = true;
            initial_delay.repetitions_max.value   = 3;
            initial_delay.repetitions_max.is_set  = true;
            config_ret->initial_delay             = initial_delay;

            config_param_s<ttl_t> ttl;
            ttl.value       = 20;
            ttl.is_set      = true;
            config_ret->ttl = ttl;

            source_endpoint_s src_ports;
            src_ports.ip_addr              = "192.168.0.10";
            src_ports.tcp_port             = 0x1771;
            src_ports.udp_port             = 0x1388;
            config_ret->vlans[0].src_ports = src_ports;

            ara::core::String src_address;
            src_address                      = "192.168.0.10";
            config_ret->vlans[0].src_address = src_address;

            if (service_id == 0x0065)
            {
                config_ret->static_sd_enabled                             = true;
                config_ret->static_sd_config.src_ip_addr.ip_addr          = "192.168.1.10";
                config_ret->static_sd_config.src_ip_addr.tcp_port         = 0x1770;
                config_ret->static_sd_config.src_ip_addr.udp_port         = 0x1388;
                config_ret->static_sd_config.src_multicast_ip_addr.first  = "224.244.224.245";
                config_ret->static_sd_config.src_multicast_ip_addr.second = 0x6000;
            }
            else
            {
                config_ret->static_sd_enabled = false;
            }

            service_discovery_config_s sd_config;
            sd_config.port                       = 0x771b;
            sd_config.src_ipv4_address           = "192.168.0.10";
            sd_config.dst_ipv4_multicast_address = "224.244.224.245";
            config_ret->vlans[0].sd_config       = sd_config;

            // Unique configuration member (services)
            config_param_s<uint32_t> cyclic_offer_delay;
            cyclic_offer_delay.value       = 3;
            cyclic_offer_delay.is_set      = true;
            config_ret->cyclic_offer_delay = cyclic_offer_delay;

            response_delay_s response_delay;

            config_param_s<delay_t> minimum_delay;
            minimum_delay.value          = 10;
            minimum_delay.is_set         = true;
            response_delay.minimum_delay = minimum_delay;

            config_param_s<delay_t> maximum_delay;
            maximum_delay.value          = 10;
            maximum_delay.is_set         = true;
            response_delay.maximum_delay = maximum_delay;

            config_ret->response_delay = response_delay;
        }
        else if ((service_id != 0xdead) && (instance_id == 0xbeef)) // Used in OnRebootDetectedNotConfiguredOrStatic
        {
            config_ret = std::make_shared<service_instance_config_s>();
            if (service_id == 0xcccc)
            {
                config_ret->static_sd_enabled = true;
            }
        }

        return config_ret;
    }

    std::shared_ptr<service_instance_config_s> get_required_service(service_id_t p_service_id,
                                                                    const ip_endpoint_t&) const
    {
        std::shared_ptr<service_instance_config_s> config_ret = nullptr;
        if (p_service_id == 0x0063)
        {
            config_ret = std::make_shared<service_instance_config_s>();
            config_ret->vlans.push_back(vlan_element);
            config_ret->service_id  = 0x0063;
            config_ret->instance_id = 0x0013;

            config_param_s<major_version_t> major_version;
            major_version.value       = 0x01;
            major_version.is_set      = true;
            config_ret->major_version = major_version;

            config_param_s<minor_version_t> minor_version;
            minor_version.value       = 0x01;
            minor_version.is_set      = true;
            config_ret->minor_version = minor_version;

            initial_delay_s initial_delay;
            initial_delay.minimum_delay.value     = 10;
            initial_delay.minimum_delay.is_set    = true;
            initial_delay.maximum_delay.value     = 10;
            initial_delay.maximum_delay.is_set    = true;
            initial_delay.repetitions_base.value  = 2;
            initial_delay.repetitions_base.is_set = true;
            initial_delay.repetitions_max.value   = 3;
            initial_delay.repetitions_max.is_set  = true;
            config_ret->initial_delay             = initial_delay;

            config_param_s<ttl_t> ttl;
            ttl.value       = 20;
            ttl.is_set      = true;
            config_ret->ttl = ttl;

            source_endpoint_s src_ports;
            src_ports.ip_addr              = "192.168.0.10";
            src_ports.tcp_port             = 0x1771;
            src_ports.udp_port             = 0x1388;
            config_ret->vlans[0].src_ports = src_ports;

            ara::core::String src_address;
            src_address                      = "192.168.0.10";
            config_ret->vlans[0].src_address = src_address;

            config_ret->static_sd_enabled = false;

            service_discovery_config_s sd_config;
            sd_config.port                       = 0x771b;
            sd_config.src_ipv4_address           = "192.168.0.10";
            sd_config.dst_ipv4_multicast_address = "224.244.224.245";
            config_ret->vlans[0].sd_config       = sd_config;

            // Unique configuration member (services)
            config_param_s<uint32_t> cyclic_offer_delay;
            cyclic_offer_delay.value       = 3;
            cyclic_offer_delay.is_set      = true;
            config_ret->cyclic_offer_delay = cyclic_offer_delay;

            response_delay_s response_delay;

            config_param_s<delay_t> minimum_delay;
            minimum_delay.value          = 10;
            minimum_delay.is_set         = true;
            response_delay.minimum_delay = minimum_delay;

            config_param_s<delay_t> maximum_delay;
            maximum_delay.value          = 10;
            maximum_delay.is_set         = true;
            response_delay.maximum_delay = maximum_delay;

            config_ret->response_delay = response_delay;
        }

        return config_ret;
    }

    static protocol_type get_eventgroup_protocol(std::shared_ptr<service_instance_config_s>,
                                                 eventgroup_id_t,
                                                 event_id_t event_id)
    {
        protocol_type protocol_ret = protocol_type::UNKNOWN;
        switch (event_id)
        {
        case 0x8002:
            protocol_ret = protocol_type::UDP;
            break;
        case 0x8003:
            protocol_ret = protocol_type::TCP;
            break;
        case 0x8004:
            protocol_ret = protocol_type::UDP_TCP;
            break;
        }
        return protocol_ret;
    }

    std::shared_ptr<eventgroup_config_s> get_required_eventgroup(e_config_app p_config_type,
                                                                 service_id_t service_id,
                                                                 instance_id_t,
                                                                 major_version_t,
                                                                 eventgroup_id_t) const
    {
        std::shared_ptr<eventgroup_config_s> ret = nullptr;
        if (p_config_type == e_config_app::AA)
        {
            ret = std::make_shared<eventgroup_config_s>();
            if (service_id == 0x0068)
            {
                ret->subscribe_retry_max.is_set   = true;
                ret->subscribe_retry_max.value    = 0;
                ret->subscribe_retry_delay.is_set = true;
                ret->subscribe_retry_delay.value  = 0;
            }
            else if (service_id == 0x0063)
            {
                ret->subscribe_retry_max.is_set   = true;
                ret->subscribe_retry_max.value    = 5;
                ret->subscribe_retry_delay.is_set = true;
                ret->subscribe_retry_delay.value  = 50;
            }
            else if (service_id == 0x0090)
            {
                ret->subscribe_retry_max.is_set   = false;
                ret->subscribe_retry_max.value    = 5;
                ret->subscribe_retry_delay.is_set = true;
                ret->subscribe_retry_delay.value  = 50;
            }
            else if (service_id == 0x0073)
            {
                ret->subscribe_retry_max.is_set   = true;
                ret->subscribe_retry_max.value    = 5;
                ret->subscribe_retry_delay.is_set = true;
                ret->subscribe_retry_delay.value  = 3000;
            }
            else if (service_id == 0xdead)
            {
                ret = nullptr;
            }
        }
        return ret;
    }

    std::shared_ptr<eventgroup_config_s> get_services_eventgroup(e_config_app,
                                                                 service_id_t service_id,
                                                                 instance_id_t,
                                                                 major_version_t,
                                                                 eventgroup_id_t) const
    {
        std::shared_ptr<eventgroup_config_s> eventgroup_config = std::make_shared<eventgroup_config_s>();

        if (service_id == 0x0009)
        {
            eventgroup_config = nullptr;
        }
        else
        {
            eventgroup_config->multicast_endpoint.first  = "255.255.255.255";
            eventgroup_config->multicast_endpoint.second = 123;
        }

        return eventgroup_config;
    }

    ara::core::Vector<eventgroup_id_t> get_services_eventgroup_id_list(service_id_t,
                                                                       instance_id_t,
                                                                       major_version_t,
                                                                       event_id_t)
    {
        ara::core::Vector<eventgroup_id_t> eventgroups;
        return eventgroups;
    }

    ara::core::Vector<eventgroup_id_t> get_req_services_eventgroup_id_list(service_id_t,
                                                                           instance_id_t,
                                                                           major_version_t,
                                                                           event_id_t)
    {
        ara::core::Vector<eventgroup_id_t> eventgroups;
        eventgroup_id_t evgrp1{0x01};
        eventgroups.emplace_back(evgrp1);
        eventgroup_id_t evgrp2{0x02};
        eventgroups.emplace_back(evgrp2);
        return eventgroups;
    }

    client_id_t get_client_id(service_id_t,
                              instance_id_t,
                              major_version_t major,
                              method_id_t,
                              const ara::core::String&,
                              bool& method_exists)
    {
        method_exists = true;
        return 0;
    }

    std::shared_ptr<event_config_s> get_event(const std::shared_ptr<service_instance_config_s>&, event_id_t)
    {
        return std::make_shared<event_config_s>();
    }

    std::shared_ptr<method_config_s> get_method_cfg_response(service_id_t,
                                                             instance_id_t,
                                                             major_version_t,
                                                             method_id_t) const
    {
        return std::make_shared<method_config_s>();
    }

    std::shared_ptr<method_config_s> get_method_cfg_request(service_id_t,
                                                            instance_id_t,
                                                            major_version_t,
                                                            method_id_t) const
    {
        return std::make_shared<method_config_s>();
    }

    static uint32_t get_dispatch_queue_limit();
    static void set_dispatch_queue_limit(uint32_t limit);

    static someip_config_s m_aa_config;
    static someip_config_s m_sd_config;

    static bool empty_config_flag;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
