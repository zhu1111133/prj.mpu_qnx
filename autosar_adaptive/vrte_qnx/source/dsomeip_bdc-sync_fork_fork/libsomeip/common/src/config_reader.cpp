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

#include "config_reader.h"

#include "../include/config_manager.h"
#include "config/JsonStore.h"

#include "json/json_input_istream.h"
#include <ara/core/array.h>
#include <ara/core/string.h>
#include <errno.h>
#include <stdlib.h>

using namespace bosch::vrte::json;
namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 * \param[out] aa_config_local AA configuration values
 * \param[out] sd_config_local SD configuration values
 */
/* RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
config_reader::config_reader(std::shared_ptr<someip_config_s> aa_config_local,
                             std::shared_ptr<someip_config_s> sd_config_local)
    : m_aa_config(aa_config_local), m_sd_config(sd_config_local), m_error_exists(false)
{
}

#ifdef DUMP_JSON_CONFIG
static int get_ipv4_ttl_value(someip_config_s& config,
                              bool is_reliable,
                              int port,
                              ara::core::String addr,
                              e_socket_type socket_type)
{
    so_addr_info key{is_reliable, port, addr, socket_type};
    auto search_ipv4_ttl = config.m_so_config.find(key);
    if (search_ipv4_ttl != config.m_so_config.end())
    {
        if (search_ipv4_ttl->second.ipv4_ttl.is_set)
        {
            return static_cast<int>(search_ipv4_ttl->second.ipv4_ttl.value);
        }
        return -1;
    }
    return -2;
}

static int get_ipv4_ttl_value_udp_tcp(someip_config_s& config,
                                      int udp_port,
                                      ara::core::String udp_addr,
                                      e_socket_type udp_socket_type,
                                      int tcp_port,
                                      ara::core::String tcp_addr,
                                      e_socket_type tcp_socket_type)
{
    auto udp_ipv4_ttl_value = get_ipv4_ttl_value(config, false, udp_port, udp_addr, udp_socket_type);
    auto tcp_ipv4_ttl_value = get_ipv4_ttl_value(config, true, tcp_port, tcp_addr, tcp_socket_type);
    auto ipv4_ttl_value     = (udp_ipv4_ttl_value > 0) ? udp_ipv4_ttl_value : tcp_ipv4_ttl_value;
    return ipv4_ttl_value;
}

static int get_ipv4_ttl_value_aa_endpoint(someip_config_s& config, vlans_element_s& vlan)
{
    auto ipv4_ttl_value = get_ipv4_ttl_value_udp_tcp(config,
                                                     vlan.src_ports.udp_port,
                                                     vlan.src_address,
                                                     e_socket_type::UNKNOWN,
                                                     vlan.src_ports.tcp_port,
                                                     vlan.src_address,
                                                     e_socket_type::UNKNOWN);
    return ipv4_ttl_value;
}

static void DumpParsedConfig(someip_config_s& config, ara::core::String type)
{
    std::ofstream m_strm;
    ara::core::String space = "";

    m_strm.open("parsed_output.txt", std::ios_base::app);

    m_strm << "**This is: " << type << " **\n";
    m_strm << "{\n";
    space.append("  ");
    // m_aa_config.m_applications
    for (auto const& pair : config.m_applications)
    {
        m_strm << space << "\"" << pair.first << "\": {\n";
        space.append("  ");
        m_strm << space << "\"applications\": [\n";
        space.append("    ");
        m_strm << space << "{\n";
        m_strm << space << "\"name\": \"" << pair.second.get()->name << "\",\n";

        m_strm << space << "\"client_definitions\": [\n";
        space.append("      ");
        for (auto const& pair1 : pair.second.get()->client_ids)
        {
            m_strm << space << "{Service_ID: " << std::get<0>(pair1.first)
                   << " Instance_ID: " << std::get<1>(pair1.first) << "}\n";
            space.append(" ");
            for (auto const& pair2 : pair1.second)
            {
                m_strm << space << "{Method_ID: " << pair2.first << " Client_ID: " << pair2.second << "}\n";
            }
            space.erase(0, 1);
        }
        space.erase(0, 6);
        m_strm << space << "]\n";
        m_strm << space << "}\n";
        space.erase(0, 6);
    }

    // m_aa_config.m_services;
    m_strm << space << "\"services\": [\n";
    space.append("    ");
    for (auto const& pair : config.m_services)
    {
        m_strm << space << "{\n";
        service_id_t sid1  = pair.first.service_id;
        instance_id_t iid1 = pair.first.instance_id;
        service_id_t sid2  = pair.second.get()->service_id;
        instance_id_t iid2 = pair.second.get()->instance_id;
        if (sid1 == sid2 && iid1 == iid2)
        {
            m_strm << space << "\"service_id\": \"" << std::showbase << std::hex << sid1 << "\",\n";
            m_strm << space << "\"instance_id\": \"" << std::showbase << std::hex << iid1 << "\",\n";
        }
        else
        {
            m_strm << "Inconsistent service_id and/or instance_id : " << sid1 << " " << sid2 << " " << iid1 << " "
                   << iid2 << "\n";
        }
        m_strm << space << "\"major\": \"" << std::showbase << std::hex
               << (uint32_t)pair.second.get()->major_version.value;
        m_strm << std::dec << "\", is_set: " << pair.second.get()->major_version.is_set
               << ", is_misconfig: " << pair.second.get()->major_version.is_misconfig << ",\n";
        m_strm << space << "\"minor\": \"" << std::showbase << std::hex
               << (uint32_t)pair.second.get()->minor_version.value;
        m_strm << std::dec << "\", is_set: " << pair.second.get()->minor_version.is_set
               << ", is_misconfig: " << pair.second.get()->minor_version.is_misconfig << ",\n";
        m_strm << space << "\"initial_offer\": {\n";
        space.append("    ");
        m_strm << space << "\"minimum\": \"" << pair.second.get()->initial_delay.minimum_delay.value
               << "\", is_set: " << pair.second.get()->initial_delay.minimum_delay.is_set
               << ", is_misconfig: " << pair.second.get()->initial_delay.minimum_delay.is_misconfig << ",\n";
        m_strm << space << "\"maximum\": \"" << pair.second.get()->initial_delay.maximum_delay.value
               << "\", is_set: " << pair.second.get()->initial_delay.maximum_delay.is_set
               << ", is_misconfig: " << pair.second.get()->initial_delay.maximum_delay.is_misconfig << ",\n";
        m_strm << space << "\"repetition_base\": \"" << pair.second.get()->initial_delay.repetitions_base.value
               << "\", is_set: " << pair.second.get()->initial_delay.repetitions_base.is_set
               << ", is_misconfig: " << pair.second.get()->initial_delay.repetitions_base.is_misconfig << ",\n";
        m_strm << space << "\"repetition_max\": \"" << std::showbase << std::hex
               << (uint32_t)pair.second.get()->initial_delay.repetitions_max.value;
        m_strm << std::dec << "\", is_set: " << pair.second.get()->initial_delay.repetitions_max.is_set
               << ", is_misconfig: " << pair.second.get()->initial_delay.repetitions_max.is_misconfig << "\n";
        space.erase(0, 4);
        m_strm << space << "},\n";
        m_strm << space << "\"cyclic_offer\": \"";
        m_strm << pair.second.get()->cyclic_offer_delay.value
               << "\", is_set: " << pair.second.get()->cyclic_offer_delay.is_set
               << ", is_misconfig: " << pair.second.get()->cyclic_offer_delay.is_misconfig << ",\n";
        m_strm << space << "\"request_response\": {\n";
        space.append("  ");
        m_strm << space << "\"minimum\": \"" << pair.second.get()->response_delay.minimum_delay.value
               << "\", is_set: " << pair.second.get()->response_delay.minimum_delay.is_set
               << ", is_misconfig: " << pair.second.get()->response_delay.minimum_delay.is_misconfig << ",\n";
        m_strm << space << "\"maximum\": \"" << pair.second.get()->response_delay.maximum_delay.value
               << "\", is_set: " << pair.second.get()->response_delay.maximum_delay.is_set
               << ", is_misconfig: " << pair.second.get()->response_delay.maximum_delay.is_misconfig << ",\n";
        space.erase(0, 2);
        m_strm << space << "},\n";
        m_strm << space << "\"offer_ttl\": \"";
        m_strm << std::showbase << std::hex << pair.second.get()->ttl.value << std::dec
               << "\", is_set: " << pair.second.get()->ttl.is_set
               << ", is_misconfig: " << pair.second.get()->ttl.is_misconfig << ",\n";
        m_strm << space << "\"vlans\": [\n";
        space.append("    ");
        for (auto& vlan : pair.second.get()->vlans)
        {
            m_strm << space << "{\n";
            space.append("    ");
            m_strm << space << "\"src_ipv4_address\": "
                   << "\"" << vlan.src_address << "\",\n";
            m_strm << space << "\"src_port\": {\n";
            space.append("    ");
            m_strm << space << "\"src_unreliable_port\": \"" << std::showbase << std::hex << vlan.src_ports.udp_port
                   << "\",\n";
            m_strm << space << "\"src_reliable_port\": \"" << std::showbase << std::hex << vlan.src_ports.tcp_port
                   << "\",\n";
            m_strm << space << "\"src_address\": \"" << std::dec << vlan.src_ports.ip_addr << "\",\n";
            space.erase(0, 4);
            m_strm << space << "},\n";

            auto ipv4_ttl_value = get_ipv4_ttl_value_aa_endpoint(config, vlan);
            m_strm << space << "\"ipv4_ttl\": \"" << ipv4_ttl_value << "\",\n";
            m_strm << space << "\"udp_collection_buffer_size_threshold\": \"" << vlan.accumulation_buffer_size
                   << "\",\n";

            m_strm << space << "\"keep_alive\": {\n";
            space.append("    ");
            m_strm << space << "\"interval\": \"" << std::showbase << std::hex << vlan.keep_alive.interval << "\",\n";
            m_strm << space << "\"probes_max\": \"" << std::showbase << std::hex << vlan.keep_alive.probes_max
                   << "\",\n";
            m_strm << space << "\"enable\": \"" << vlan.keep_alive.enable << "\",\n";
            m_strm << space << "\"time\": \"" << std::showbase << std::hex << vlan.keep_alive.time << "\",\n";
            space.erase(0, 4);
            m_strm << space << "},\n";
            space.erase(0, 4);
            m_strm << space << "},\n";
        }
        space.erase(0, 4);
        m_strm << space << "],\n";
        m_strm << space << "\"events\": [\n";
        for (auto const& pair1 : pair.second.get()->events)
        {
            space.append("    ");
            m_strm << space << "{\n";
            event_id_t evtID1 = pair1.first;
            event_id_t evtID2 = pair1.second.get()->event_id;
            if (evtID1 == evtID2)
            {
                m_strm << space << "\"event_id\": \"" << std::showbase << std::hex << evtID1 << "\",\n" << std::dec;
            }
            else
            {
                m_strm << "Inconsistent event_id : " << std::showbase << std::hex << evtID1 << " " << evtID2 << "\n";
            }
            m_strm << space << "\"is_field\": \"" << std::dec << std::boolalpha << pair1.second.get()->is_field
                   << "\",\n";
            m_strm << space << "\"is_reliable\": \"" << pair1.second.get()->is_reliable << "\",\n";
            m_strm << space << "\"event_burstSize\": \"" << pair1.second.get()->tp_burst_size << "\",\n";
            m_strm << space << "\"event_maximum_segment_length\": \"" << pair1.second.get()->tp_max_segment_len
                   << "\",\n";
            m_strm << space << "\"event_separation_time\": \"" << pair1.second.get()->tp_separation_time.value
                   << "\", is_set: " << pair1.second.get()->tp_separation_time.is_set
                   << ", is_misconfig: " << pair1.second.get()->tp_separation_time.is_misconfig << ",\n";
            m_strm << space << "\"session_handling\": \"" << pair1.second.get()->session_handling << "\",\n";
            m_strm << space << "\"udp_collection_trigger\": \"" << (uint32_t)pair1.second.get()->accumulation_trigger
                   << "\",\n";
            m_strm << space << "\"udp_collection_buffer_timeout\": \"" << pair1.second.get()->accumulation_timeout.value
                   << "\", is_set: " << pair1.second.get()->accumulation_timeout.is_set
                   << ", is_misconfig: " << pair1.second.get()->accumulation_timeout.is_misconfig << ",\n";
            m_strm << space << "\"serializer\": \"" << (uint32_t)pair1.second.get()->serializer << "\",\n";
            m_strm << space << "},\n";
            space.erase(0, 4);
        }
        m_strm << space << "],\n";
        m_strm << space << "\"methods\": [\n";
        for (auto const& pair1 : pair.second.get()->methods)
        {
            space.append("    ");
            m_strm << space << "{\n";
            method_id_t mtdID1 = pair1.first;
            method_id_t mtdID2 = pair1.second.get()->method_id;
            if (mtdID1 == mtdID2)
            {
                m_strm << space << "\"method_id\": \"" << std::showbase << std::hex << mtdID1 << "\",\n" << std::dec;
            }
            else
            {
                m_strm << "Inconsistent event_id : " << std::showbase << std::hex << mtdID1 << " " << mtdID2 << "\n";
            }
            m_strm << space << "\"is_field\": \"" << std::dec << std::boolalpha << pair1.second.get()->is_field
                   << "\",\n";
            m_strm << space << "\"is_reliable\": \"" << pair1.second.get()->is_reliable << "\",\n";
            m_strm << space << "\"method_burstSize_response\": \"" << pair1.second.get()->tp_burst_size << "\",\n";
            m_strm << space << "\"method_maximum_segment_length_response\": \""
                   << pair1.second.get()->tp_max_segment_len << "\",\n";
            m_strm << space << "\"method_separation_time_response\": \"" << pair1.second.get()->tp_separation_time.value
                   << "\", is_set: " << pair1.second.get()->tp_separation_time.is_set
                   << ", is_misconfig: " << pair1.second.get()->tp_separation_time.is_misconfig << ",\n";
            m_strm << space << "\"udp_collection_trigger\": \"" << (uint32_t)pair1.second.get()->accumulation_trigger
                   << "\",\n";
            m_strm << space << "\"udp_collection_buffer_timeout\": \"" << pair1.second.get()->accumulation_timeout.value
                   << "\", is_set: " << pair1.second.get()->accumulation_timeout.is_set
                   << ", is_misconfig: " << pair1.second.get()->accumulation_timeout.is_misconfig << ",\n";
            m_strm << space << "},\n";
            space.erase(0, 4);
        }
        m_strm << space << "],\n";
        m_strm << space << "\"eventgroups\": [\n";
        space.append("    ");
        for (auto const& pair1 : pair.second.get()->eventgroups)
        {
            m_strm << space << "{\n";
            eventgroup_id_t evtGrpID1 = pair1.first;
            eventgroup_id_t evtGrpID2 = pair1.second.get()->eventgroup_id;
            if (evtGrpID1 == evtGrpID2)
            {
                m_strm << space << "\"eventgroup_id\": \"" << std::showbase << std::hex << evtGrpID1 << "\",\n"
                       << std::dec;
            }
            else
            {
                m_strm << "Inconsistent eventgroup_id : " << std::showbase << std::hex << evtGrpID1 << " " << evtGrpID2
                       << "\n";
            }
            m_strm << space << "\"multicast\": {\n";
            space.append("    ");
            m_strm << space << "\"dst_ipv4_address\": \"" << std::dec << pair1.second.get()->multicast_endpoint.first
                   << "\",\n";
            m_strm << space << "\"dst_port\": \"" << std::showbase << std::hex
                   << pair1.second.get()->multicast_endpoint.second << "\",\n";
            space.erase(0, 4);
            m_strm << space << "}\n";
            m_strm << space << "\"event_ids\": " << std::showbase << std::hex;
            for (auto const& elem : pair1.second.get()->events)
            {
                m_strm << "\"" << elem << "\", ";
            }
            m_strm << "\n";
            m_strm << space << "},\n";
        }
        m_strm << space << "}\n";
        space.erase(0, 4);
        space.erase(0, 4);
        m_strm << space << "],\n";
        m_strm << space << "\"static_sd_enable\": \"" << std::boolalpha << pair.second.get()->static_sd_enabled
               << "\",\n";
        m_strm << space << "\"static_sd_config\": {\n";
        space.append("    ");
        m_strm << space << "\"static_sd_src_ipv4_address\": \""
               << pair.second.get()->static_sd_config.src_ip_addr.ip_addr << "\",\n";
        m_strm << space << "\"static_sd_src_port\": {\n";
        space.append("    ");
        m_strm << space << "\"static_sd_src_unreliable_port\": \""
               << pair.second.get()->static_sd_config.src_ip_addr.udp_port << "\",\n";
        m_strm << space << "\"static_sd_src_reliable_port\": \""
               << pair.second.get()->static_sd_config.src_ip_addr.tcp_port << "\",\n";
        space.erase(0, 4);
        m_strm << space << "},\n";
        m_strm << space << "\"static_sd_src_ipv4_multicast_address\": \""
               << pair.second.get()->static_sd_config.src_multicast_ip_addr.first << "\",\n";
        m_strm << space << "\"static_sd_src_multicast_port\": \""
               << pair.second.get()->static_sd_config.src_multicast_ip_addr.second << "\",\n";
        if (pair.second.get()->static_sd_config.dst_addresses.size() != 0)
        {
            m_strm << space << "\"static_sd_dst_ipv4_address\": \""
                   << pair.second.get()->static_sd_config.dst_addresses[0].ip_addr << "\",\n";
            m_strm << space << "\"static_sd_dst_port\": {\n";
            space.append("    ");
            m_strm << space << "\"static_sd_dst_unreliable_port\": \""
                   << pair.second.get()->static_sd_config.dst_addresses[0].udp_port << "\",\n";
            m_strm << space << "\"static_sd_dst_reliable_port\": \""
                   << pair.second.get()->static_sd_config.dst_addresses[0].tcp_port << "\",\n";
        }
        else
        {
            m_strm << space << "\"static_sd_dst_ipv4_address\": \"\",\n";
            m_strm << space << "\"static_sd_dst_port\": {\n";
            space.append("    ");
            m_strm << space << "\"static_sd_dst_unreliable_port\": \"\",\n";
            m_strm << space << "\"static_sd_dst_reliable_port\": \"\",\n";
        }
        space.erase(0, 4);
        m_strm << space << "},\n";
        space.erase(0, 4);
        m_strm << space << "},\n";
        m_strm << space << "\"vlans\": [\n";
        space.append("    ");
        for (auto& vlan : pair.second.get()->vlans)
        {
            m_strm << space << "\"service_discovery\": {\n";
            space.append("    ");

            m_strm << space << "\"sd_src_ipv4_address\": \"" << vlan.sd_config.src_ipv4_address << "\",\n";
            m_strm << space << "\"sd_dst_ipv4_multicast_address\": \"" << vlan.sd_config.dst_ipv4_multicast_address
                   << "\",\n";
            m_strm << space << "\"sd_port\": \"" << std::showbase << std::hex << vlan.sd_config.port << "\",\n";
            m_strm << space << "\"network_mask\": \"" << vlan.sd_config.network_mask << "\"\n";
            space.erase(0, 4);
            m_strm << space << "}\n";
            auto udp_mcast_ipv4_ttl_value = get_ipv4_ttl_value(config,
                                                               false,
                                                               vlan.sd_config.port,
                                                               vlan.sd_config.dst_ipv4_multicast_address,
                                                               e_socket_type::UNKNOWN);
            m_strm << space << "\"ipv4_ttl\": " << udp_mcast_ipv4_ttl_value << '\n';
            space.erase(0, 4);
            m_strm << space << "}\n";
        }
    }
    space.erase(0, 4);
    m_strm << space << "],\n";

    // m_aa_config.m_required_services;
    m_strm << space << "\"required_services\": [\n";
    space.append("    ");
    for (auto const& pair : config.m_required_services)
    {
        m_strm << space << "{\n";
        service_id_t sid1  = pair.first.service_id;
        instance_id_t iid1 = pair.first.instance_id;
        service_id_t sid2  = pair.second.get()->service_id;
        instance_id_t iid2 = pair.second.get()->instance_id;
        if (sid1 == sid2 && iid1 == iid2)
        {
            m_strm << space << "\"service_id\": \"" << std::showbase << std::hex << sid1 << "\",\n";
            m_strm << space << "\"instance_id\": \"" << std::showbase << std::hex << iid1 << "\",\n";
        }
        else
        {
            m_strm << "Inconsistent service_id and/or instance_id : " << sid1 << " " << sid2 << " " << iid1 << " "
                   << iid2 << "\n";
        }
        m_strm << space << "\"major\": \"" << std::showbase << std::hex
               << (uint32_t)pair.second.get()->major_version.value;
        m_strm << std::dec << "\", is_set: " << pair.second.get()->major_version.is_set
               << ", is_misconfig: " << pair.second.get()->major_version.is_misconfig << ",\n";
        m_strm << space << "\"minor\": \"" << std::showbase << std::hex
               << (uint32_t)pair.second.get()->minor_version.value;
        m_strm << std::dec << "\", is_set: " << pair.second.get()->minor_version.is_set
               << ", is_misconfig: " << pair.second.get()->minor_version.is_misconfig << ",\n";
        m_strm << space << "\"initial_find\": {\n";
        space.append("    ");
        m_strm << space << "\"minimum\": \"" << pair.second.get()->initial_delay.minimum_delay.value
               << "\", is_set: " << pair.second.get()->initial_delay.minimum_delay.is_set
               << ", is_misconfig: " << pair.second.get()->initial_delay.minimum_delay.is_misconfig << ",\n";
        m_strm << space << "\"maximum\": \"" << pair.second.get()->initial_delay.maximum_delay.value
               << "\", is_set: " << pair.second.get()->initial_delay.maximum_delay.is_set
               << ", is_misconfig: " << pair.second.get()->initial_delay.maximum_delay.is_misconfig << ",\n";
        m_strm << space << "\"repetition_base\": \"" << pair.second.get()->initial_delay.repetitions_base.value
               << "\", is_set: " << pair.second.get()->initial_delay.repetitions_base.is_set
               << ", is_misconfig: " << pair.second.get()->initial_delay.repetitions_base.is_misconfig << ",\n";
        m_strm << space << "\"repetition_max\": \"" << std::showbase << std::hex
               << (uint32_t)pair.second.get()->initial_delay.repetitions_max.value;
        m_strm << std::dec << "\", is_set: " << pair.second.get()->initial_delay.repetitions_max.is_set
               << ", is_misconfig: " << pair.second.get()->initial_delay.repetitions_max.is_misconfig << "\n";
        space.erase(0, 4);
        m_strm << space << "},\n";
        m_strm << space << "\"cyclic_offer\": \"";
        m_strm << pair.second.get()->cyclic_offer_delay.value
               << "\", is_set: " << pair.second.get()->cyclic_offer_delay.is_set
               << ", is_misconfig: " << pair.second.get()->cyclic_offer_delay.is_misconfig << ",\n";
        m_strm << space << "\"request_response\": {\n";
        space.append("  ");
        m_strm << space << "\"minimum\": \"" << pair.second.get()->response_delay.minimum_delay.value
               << "\", is_set: " << pair.second.get()->response_delay.minimum_delay.is_set
               << ", is_misconfig: " << pair.second.get()->response_delay.minimum_delay.is_misconfig << ",\n";
        m_strm << space << "\"maximum\": \"" << pair.second.get()->response_delay.maximum_delay.value
               << "\", is_set: " << pair.second.get()->response_delay.maximum_delay.is_set
               << ", is_misconfig: " << pair.second.get()->response_delay.maximum_delay.is_misconfig << ",\n";
        space.erase(0, 2);
        m_strm << space << "},\n";
        m_strm << space << "\"find_ttl\": \"";
        m_strm << std::showbase << std::hex << pair.second.get()->ttl.value << std::dec
               << "\", is_set: " << pair.second.get()->ttl.is_set
               << ", is_misconfig: " << pair.second.get()->ttl.is_misconfig << ",\n";
        m_strm << space << "\"vlans\": [\n";
        space.append("    ");
        for (auto& vlan : pair.second.get()->vlans)
        {
            m_strm << space << "{\n";
            space.append("    ");
            m_strm << space << "\"src_ipv4_address\": "
                   << "\"" << vlan.src_address << "\",\n";
            m_strm << space << "\"src_port\": {\n";
            space.append("    ");
            m_strm << space << "\"src_unreliable_port\": \"" << std::showbase << std::hex << vlan.src_ports.udp_port
                   << "\",\n";
            m_strm << space << "\"src_reliable_port\": \"" << std::showbase << std::hex << vlan.src_ports.tcp_port
                   << "\",\n";
            m_strm << space << "\"src_address\": \"" << std::dec << vlan.src_ports.ip_addr << "\",\n";
            space.erase(0, 4);
            m_strm << space << "},\n";

            auto ipv4_ttl_value = get_ipv4_ttl_value_aa_endpoint(config, vlan);
            m_strm << space << "\"ipv4_ttl\": \"" << ipv4_ttl_value << "\",\n";
            m_strm << space << "\"udp_collection_buffer_size_threshold\": \""
                   << "\"" << vlan.accumulation_buffer_size << "\",\n";
        }
        space.erase(0, 4);
        m_strm << space << "}\n";
        space.erase(0, 4);
        m_strm << space << "],\n";
        m_strm << space << "\"events\": [\n";
        for (auto const& pair1 : pair.second.get()->events)
        {
            space.append("    ");
            m_strm << space << "{\n";
            event_id_t evtID1 = pair1.first;
            event_id_t evtID2 = pair1.second.get()->event_id;
            if (evtID1 == evtID2)
            {
                m_strm << space << "\"event_id\": \"" << std::showbase << std::hex << evtID1 << "\",\n" << std::dec;
            }
            else
            {
                m_strm << "Inconsistent event_id : " << std::showbase << std::hex << evtID1 << " " << evtID2 << "\n";
            }
            m_strm << space << "\"is_field\": \"" << std::dec << std::boolalpha << pair1.second.get()->is_field
                   << "\",\n";
            m_strm << space << "\"is_reliable\": \"" << pair1.second.get()->is_reliable << "\",\n";
            m_strm << space << "\"event_maximum_segment_length\": \"" << pair1.second.get()->tp_max_segment_len
                   << "\",\n";
            m_strm << space << "\"event_separation_time\": \"" << pair1.second.get()->tp_separation_time.value
                   << "\", is_set: " << pair1.second.get()->tp_separation_time.is_set
                   << ", is_misconfig: " << pair1.second.get()->tp_separation_time.is_misconfig << ",\n";
            m_strm << space << "\"session_handling\": \"" << pair1.second.get()->session_handling << "\",\n";
            m_strm << space << "\"udp_collection_trigger\": \"" << (uint32_t)pair1.second.get()->accumulation_trigger
                   << "\",\n";
            m_strm << space << "\"udp_collection_buffer_timeout\": \"" << pair1.second.get()->accumulation_timeout.value
                   << "\", is_set: " << pair1.second.get()->accumulation_timeout.is_set
                   << ", is_misconfig: " << pair1.second.get()->accumulation_timeout.is_misconfig << ",\n";
            m_strm << space << "\"serializer\": \"" << (uint32_t)pair1.second.get()->serializer << "\",\n";
            m_strm << space << "},\n";
            space.erase(0, 4);
        }
        m_strm << space << "],\n";
        m_strm << space << "\"methods\": [\n";
        for (auto const& pair1 : pair.second.get()->methods)
        {
            space.append("    ");
            m_strm << space << "{\n";
            method_id_t mtdID1 = pair1.first;
            method_id_t mtdID2 = pair1.second.get()->method_id;
            if (mtdID1 == mtdID2)
            {
                m_strm << space << "\"method_id\": \"" << std::showbase << std::hex << mtdID1 << "\",\n" << std::dec;
            }
            else
            {
                m_strm << "Inconsistent event_id : " << std::showbase << std::hex << mtdID1 << " " << mtdID2 << "\n";
            }
            m_strm << space << "\"is_field\": \"" << std::dec << std::boolalpha << pair1.second.get()->is_field
                   << "\",\n";
            m_strm << space << "\"is_reliable\": \"" << pair1.second.get()->is_reliable << "\",\n";
            m_strm << space << "\"method_burstSize_request\": \"" << pair1.second.get()->tp_burst_size << "\",\n";
            m_strm << space << "\"method_maximum_segment_length_request\": \"" << pair1.second.get()->tp_max_segment_len
                   << "\",\n";
            m_strm << space << "\"method_separation_time_request\": \"" << pair1.second.get()->tp_separation_time.value
                   << "\", is_set: " << pair1.second.get()->tp_separation_time.is_set
                   << ", is_misconfig: " << pair1.second.get()->tp_separation_time.is_misconfig << ",\n";
            m_strm << space << "\"udp_collection_trigger\": \"" << (uint32_t)pair1.second.get()->accumulation_trigger
                   << "\",\n";
            m_strm << space << "\"udp_collection_buffer_timeout\": \"" << pair1.second.get()->accumulation_timeout.value
                   << "\", is_set: " << pair1.second.get()->accumulation_timeout.is_set
                   << ", is_misconfig: " << pair1.second.get()->accumulation_timeout.is_misconfig << ",\n";
            m_strm << space << "},\n";
            space.erase(0, 4);
        }
        m_strm << space << "],\n";
        m_strm << space << "\"eventgroups\": [\n";
        space.append("    ");
        for (auto const& pair1 : pair.second.get()->eventgroups)
        {
            m_strm << space << "{\n";
            eventgroup_id_t evtGrpID1 = pair1.first;
            eventgroup_id_t evtGrpID2 = pair1.second.get()->eventgroup_id;
            if (evtGrpID1 == evtGrpID2)
            {
                m_strm << space << "\"eventgroup_id\": \"" << std::showbase << std::hex << evtGrpID1 << "\",\n"
                       << std::dec;
            }
            else
            {
                m_strm << "Inconsistent eventgroup_id : " << std::showbase << std::hex << evtGrpID1 << " " << evtGrpID2
                       << "\n";
            }
            m_strm << space << "\"multicast\": {\n";
            space.append("    ");
            m_strm << space << "\"dst_ipv4_address\": \"" << std::dec << pair1.second.get()->multicast_endpoint.first
                   << "\",\n";
            m_strm << space << "\"dst_port\": \"" << std::showbase << std::hex
                   << pair1.second.get()->multicast_endpoint.second << "\",\n";
            space.erase(0, 4);
            m_strm << space << "}\n";
            m_strm << space << "\"event_ids\": " << std::showbase << std::hex;
            for (auto const& elem : pair1.second.get()->events)
            {
                m_strm << "\"" << elem << "\", ";
            }
            m_strm << "\n";
            m_strm << space << "},\n";
        }
        space.erase(0, 4);
        m_strm << space << "],\n";
        m_strm << space << "\"static_sd_enable\": \"" << std::boolalpha << pair.second.get()->static_sd_enabled
               << "\",\n";
        m_strm << space << "\"static_sd_config\": {\n";
        space.append("    ");
        m_strm << space << "\"static_sd_src_ipv4_address\": \""
               << pair.second.get()->static_sd_config.src_ip_addr.ip_addr << "\",\n";
        m_strm << space << "\"static_sd_src_port\": {\n";
        space.append("    ");
        m_strm << space << "\"static_sd_src_unreliable_port\": \""
               << pair.second.get()->static_sd_config.src_ip_addr.udp_port << "\",\n";
        m_strm << space << "\"static_sd_src_reliable_port\": \""
               << pair.second.get()->static_sd_config.src_ip_addr.tcp_port << "\",\n";
        space.erase(0, 4);
        m_strm << space << "},\n";
        m_strm << space << "\"static_sd_src_ipv4_multicast_address\": \""
               << pair.second.get()->static_sd_config.src_multicast_ip_addr.first << "\",\n";
        m_strm << space << "\"static_sd_src_multicast_port\": \""
               << pair.second.get()->static_sd_config.src_multicast_ip_addr.second << "\",\n";
        if (pair.second.get()->static_sd_config.dst_addresses.size() != 0)
        {
            m_strm << space << "\"static_sd_dst_ipv4_address\": \""
                   << pair.second.get()->static_sd_config.dst_addresses[0].ip_addr << "\",\n";
            m_strm << space << "\"static_sd_dst_port\": {\n";
            space.append("    ");
            m_strm << space << "\"static_sd_dst_unreliable_port\": \""
                   << pair.second.get()->static_sd_config.dst_addresses[0].udp_port << "\",\n";
            m_strm << space << "\"static_sd_dst_reliable_port\": \""
                   << pair.second.get()->static_sd_config.dst_addresses[0].tcp_port << "\",\n";
        }
        else
        {
            m_strm << space << "\"static_sd_dst_ipv4_address\": \"\",\n";
            m_strm << space << "\"static_sd_dst_port\": {\n";
            space.append("    ");
            m_strm << space << "\"static_sd_dst_unreliable_port\": \"\",\n";
            m_strm << space << "\"static_sd_dst_reliable_port\": \"\",\n";
        }
        space.erase(0, 4);
        m_strm << space << "},\n";
        space.erase(0, 4);
        m_strm << space << "},\n";

        m_strm << space << "\"vlans\": [\n";
        space.append("    ");
        for (auto& vlan : pair.second.get()->vlans)
        {
            m_strm << space << "\"service_discovery\": {\n";
            space.append("    ");

            m_strm << space << "\"sd_src_ipv4_address\": \"" << vlan.sd_config.src_ipv4_address << "\",\n";
            m_strm << space << "\"sd_dst_ipv4_multicast_address\": \"" << vlan.sd_config.dst_ipv4_multicast_address
                   << "\",\n";
            m_strm << space << "\"sd_port\": \"" << std::showbase << std::hex << vlan.sd_config.port << "\",\n";
            m_strm << space << "\"network_mask\": \"" << vlan.sd_config.network_mask << "\"\n";
            space.erase(0, 4);
            m_strm << space << "}\n";
            auto udp_mcast_ipv4_ttl_value = get_ipv4_ttl_value(config,
                                                               false,
                                                               vlan.sd_config.port,
                                                               vlan.sd_config.dst_ipv4_multicast_address,
                                                               e_socket_type::UNKNOWN);
            m_strm << space << "\"ipv4_ttl\": " << udp_mcast_ipv4_ttl_value << '\n';

            m_strm << space << "}\n";
        }
        space.erase(0, 4);
        m_strm << space << "],\n";
    }
    space.erase(0, 4);
    m_strm << space << "],\n";
    m_strm << space << "\"received_tp\": {\n";
    space.append("    ");
    m_strm << space << "\"udp_maximum_receive_buffer_size\": \"" << config.m_udp_config.rx_max_buffer_size << "\",\n";
    m_strm << space << "\"udp_cancel_overlapped_data\": \"" << config.m_udp_config.cancel_overlapped_data_flag
           << "\",\n";
    m_strm << space << "\"wait_timer_for_segmented_data\": \"" << config.m_udp_config.segmented_data_wait_timeout
           << "\"\n";
    space.erase(0, 4);
    m_strm << space << "},\n";
    m_strm << space << "\"max_tx_buffer_size_for_someip_msg\": \"" << config.tx_max_buffer_size << "\",\n";
    m_strm << space << "\"thread_config\": {\n";
    space.append("    ");
    m_strm << space << "\"max_threads\": \"" << config.m_thread_config.max_threads << "\",\n";
    m_strm << space << "\"max_timers\": \"" << config.m_thread_config.max_timers << "\",\n";
    m_strm << space << "\"max_dispatchers\": \"" << config.m_thread_config.max_dispatchers << "\",\n";
    m_strm << space << "\"dispatch_queue_limit\": \"" << config.m_thread_config.dispatch_queue_limit << "\"\n";
    space.erase(0, 4);
    m_strm << space << "},\n";
    m_strm << space << "\"sd_collection_timeout\": \"" << config.m_sd_collection_timeout.value
           << "\", is_set: " << config.m_sd_collection_timeout.is_set
           << ", is_misconfig: " << config.m_sd_collection_timeout.is_misconfig << ",\n";
    m_strm << space << "\"socket_config\": [\n";
    space.append("    ");
    for (auto const& pair2 : config.m_so_config)
    {
        m_strm << space << "{\n";
        m_strm << space << "\"is_reliable\": \"" << pair2.first.is_reliable << "\",\n";
        m_strm << space << "\"port\": \"" << pair2.first.port << "\",\n";
        m_strm << space << "\"address\": \"" << pair2.first.addr << "\",\n";
        m_strm << space << "\"socket_type\": \"" << (uint32_t)pair2.first.socket_type << "\"\n";
        m_strm << space << "},\n";
    }
    space.erase(0, 4);
    m_strm << space << "]\n";
    space.erase(0, 4);
    m_strm << space << "}\n";

    m_strm.close();
}
#endif

void config_reader::Open(ara::core::StringView configPath) noexcept
{
    _parsed = false;
    _strm.close();
    _strm.open(configPath.data());
    if (!_strm.is_open())
    {
        std::cerr << "ConfigLoader::Open - Configuration file " << configPath << " could not be opened.\n";
        std::exit(EXIT_FAILURE);
    }
}

void config_reader::Parse(e_config_app& config_type) noexcept
{
    static constexpr std::size_t PARSER_MEM_SIZE      = 100U * 1024U;
    static constexpr uint32_t PARSER_MAX_INPUT_LEVELS = 16U;
    ara::core::Vector<char> parserMem;

    if (!_strm.is_open())
    {
        std::cerr << "ConfigLoader::Parse - stream is not open, call Open first.\n";
        std::exit(EXIT_FAILURE);
    }

    if (_parsed)
    {
        std::cerr << "ConfigLoader::Parse - file has already been parsed.\n";
        return;
    }

    try
    {
        parserMem.resize(PARSER_MEM_SIZE);
    }
    catch (std::exception& e)
    {
        std::cerr << "ConfigLoader::Parse - exception occurred:" << e.what() << "\n";
        std::exit(EXIT_FAILURE);
    }

    JsonInputIStream jsonStream(_strm);
    // config_storer config_storer(m_sd_config);
    /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    JsonStore _jsonStore(config_type, (config_type == e_config_app::AA) ? m_aa_config : m_sd_config);
    auto jsonParser = JsonParserInterface::create_parser(PARSER_MEM_SIZE, parserMem.data(), _jsonStore);
    JsonError err   = jsonParser->parse(jsonStream, PARSER_MAX_INPUT_LEVELS);
    if (err != bosch::vrte::json::JsonError::JSON_NO_ERROR)
    {
        std::cerr << "ConfigLoader::Open - Parser error " << static_cast<int32_t>(err) << " encountered\n";
        std::exit(EXIT_FAILURE);
    }
    _strm.close();
    _parsed = true;
}

/**
 * \brief Loads the specified configuration file
 * \param[in] p_config_type Configuration type either SD or AA
 * \param[in] p_file_path Json file path
 * \return True if loading json file is successful, otherwise False
 */
bool config_reader::load_config_file(e_config_app& p_config_type, const ara::core::String& p_file_path)
{
    bool ret = true;

    Open(ara::core::StringView(p_file_path));

    Parse(p_config_type);
#ifdef DUMP_JSON_CONFIG
    if (p_config_type == e_config_app::AA)
    {
        DumpParsedConfig(*m_aa_config.get(), "Gateway");
    }
    else
    {
        DumpParsedConfig(*m_sd_config.get(), "Service Discovery Manager");
    }
#endif

    return ret;
}

} // namespace someip
} // namespace com
} // namespace ara
