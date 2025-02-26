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
public:
    config_manager()
    {
    }
    virtual ~config_manager()
    {
    }

    static config_manager& get_instance()
    {
        static config_manager the_manager;

        return the_manager;
    }
    ara::com::someip::vlans_element_s vlan_element;
    std::shared_ptr<service_instance_config_s> get_service(e_config_app p_config_type,
                                                           service_id_t service_id,
                                                           instance_id_t instance_id,
                                                           major_version_t major,
                                                           bool is_req_svc = false)
    {
        std::shared_ptr<service_instance_config_s> service = std::make_shared<service_instance_config_s>();
        service->vlans.push_back(vlan_element);

        if (service_id == 0x0001)
        {
            service->static_sd_enabled = false;
        }
        else
        {
            service->static_sd_enabled = true;
        }
        service->vlans[0].src_address                  = "192.168.0.1";
        service->vlans[0].src_ports.udp_port           = 1234;
        service->vlans[0].src_ports.tcp_port           = 2345;
        service->static_sd_config.src_ip_addr.ip_addr  = "192.168.0.2";
        service->static_sd_config.src_ip_addr.udp_port = 1234;
        service->static_sd_config.src_ip_addr.tcp_port = 2345;

        std::shared_ptr<eventgroup_config_s> eventgroup_cfg_1 = std::make_shared<eventgroup_config_s>();
        eventgroup_cfg_1->events.insert(0x8001);
        eventgroup_cfg_1->multicast_threshold = 1;

        std::shared_ptr<eventgroup_config_s> eventgroup_cfg_2 = std::make_shared<eventgroup_config_s>();
        eventgroup_cfg_2->events.insert(0x8002);
        eventgroup_cfg_2->multicast_threshold = 1;

        std::shared_ptr<eventgroup_config_s> eventgroup_cfg_3 = std::make_shared<eventgroup_config_s>();
        eventgroup_cfg_3->events.insert(0x8003);
        eventgroup_cfg_3->multicast_threshold = 1;

        std::shared_ptr<eventgroup_config_s> eventgroup_cfg_4 = std::make_shared<eventgroup_config_s>();
        eventgroup_cfg_4->events.insert(0x8004);
        eventgroup_cfg_4->multicast_threshold = 0;

        std::pair<eventgroup_id_t, std::shared_ptr<eventgroup_config_s>> eventgroup;
        eventgroup = std::make_pair(1, eventgroup_cfg_1);

        service->eventgroups.insert(eventgroup);

        eventgroup = std::make_pair(2, eventgroup_cfg_2);

        service->eventgroups.insert(eventgroup);

        eventgroup = std::make_pair(3, eventgroup_cfg_3);

        service->eventgroups.insert(eventgroup);

        eventgroup = std::make_pair(4, eventgroup_cfg_4);

        service->eventgroups.insert(eventgroup);

        if (service_id == 0x0009)
        {
            return nullptr;
        }
        else
        {
            return service;
        }
    }

    std::shared_ptr<service_instance_config_s> get_required_service(e_config_app p_config_type,
                                                                    service_id_t service_id,
                                                                    instance_id_t instance_id)
    {
        return std::make_shared<service_instance_config_s>();
    }

    std::shared_ptr<service_instance_config_s> get_required_service(service_id_t p_service_id,
                                                                    const ip_endpoint_t& dst) const
    {
        std::shared_ptr<service_instance_config_s> ret = nullptr;
        if (p_service_id != 0x64)
        {
            ret              = std::make_shared<service_instance_config_s>();
            ret->instance_id = 0x13;
        }
        return ret;
    }

    static std::shared_ptr<event_config_s> get_event(std::shared_ptr<service_instance_config_s> service_instance,
                                                     event_id_t event_id)
    {
        std::shared_ptr<event_config_s> event = std::make_shared<event_config_s>();

        event->is_reliable = false;
        if (event_id == 0x8003)
        {
            event->tp_max_segment_len = 20;
            event->serializer         = e_serializer::E_SIGNALBASED;
        }
        else
        {
            event->tp_max_segment_len = 6;
            event->serializer         = e_serializer::E_SOMEIP;
        }

        if (event_id == 0x8001)
        {
            event->is_reliable        = true;
            event->tp_max_segment_len = 6;
            event->serializer         = e_serializer::E_SOMEIP;
        }

        if (event_id == 0x8009)
        {
            return nullptr;
        }
        else
        {
            return event;
        }
    }

    std::shared_ptr<method_config_s> get_method_cfg_response(service_id_t service_id,
                                                             instance_id_t instance_id,
                                                             major_version_t major,
                                                             method_id_t method_id) const
    {
        return std::make_shared<method_config_s>();
    }
    std::shared_ptr<method_config_s> get_method_cfg_request(service_id_t service_id,
                                                            instance_id_t instance_id,
                                                            major_version_t major,
                                                            method_id_t method_id) const
    {
        return std::make_shared<method_config_s>();
    }

    uint32_t get_method_reponse_timeout()
    {
        return 50;
    }

    std::shared_ptr<ara::com::someip::someip_config_s> m_aa_config
        = std::make_shared<ara::com::someip::someip_config_s>();
    std::shared_ptr<ara::com::someip::someip_config_s> m_sd_config
        = std::make_shared<ara::com::someip::someip_config_s>();
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
