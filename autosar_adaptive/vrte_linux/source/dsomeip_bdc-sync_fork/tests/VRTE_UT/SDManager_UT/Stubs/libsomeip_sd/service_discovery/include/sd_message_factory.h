#ifndef SOMEIP_LIB_MESSAGE_FACTORY_H_
#define SOMEIP_LIB_MESSAGE_FACTORY_H_

#include "eventgroup_entry_impl.h"
#include "ip_option_impl.h"
#include "message_sd_impl.h"
#include "service_entry_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
using ip_option_ptr_t        = std::shared_ptr<ip_option_impl>;
using service_entry_ptr_t    = std::shared_ptr<service_entry_impl>;
using eventgroup_entry_ptr_t = std::shared_ptr<eventgroup_entry_impl>;

class sd_message_factory
{
public:
    static void create_message_sd_header(std::shared_ptr<message_sd_impl> offer_msg)
    {
    }
    static service_entry_ptr_t create_offer_entry_and_options(std::shared_ptr<message_sd_impl> message_header,
                                                              uint16_t service_id,
                                                              uint16_t instance_id,
                                                              uint8_t major_version,
                                                              uint32_t ttl,
                                                              uint32_t minor_version,
                                                              uint16_t port1,
                                                              protocol_type protocol1,
                                                              uint32_t ipv4_addr1,
                                                              uint16_t port2 = 0)
    {
        static service_entry_ptr_t value;
        create_offer_eo_invoked = true;
        return value;
    }
    static service_entry_ptr_t create_stop_offer_entry_and_options(std::shared_ptr<message_sd_impl> message_header,
                                                                   uint16_t service_id,
                                                                   uint16_t instance_id,
                                                                   uint8_t major_version,
                                                                   uint32_t minor_version,
                                                                   uint16_t port1,
                                                                   protocol_type protocol1,
                                                                   uint32_t ipv4_addr1,
                                                                   uint16_t port2 = 0)
    {
        static service_entry_ptr_t value;
        return value;
    }
    static service_entry_ptr_t create_find_entry(std::shared_ptr<message_sd_impl> message_header,
                                                 service_id_t service_id,
                                                 instance_id_t instance_id,
                                                 major_version_t major_version,
                                                 minor_version_t minor_version,
                                                 ttl_t ttl)
    {
        create_find_entry_invoked = true;
        static service_entry_ptr_t value;
        return value;
    }
    static eventgroup_entry_ptr_t create_subscribe_event_entry_and_options(std::shared_ptr<message_sd_impl> msg_header,
                                                                           uint16_t service_id,
                                                                           uint16_t instance_id,
                                                                           uint8_t major_version,
                                                                           uint16_t eventgroup_id,
                                                                           uint32_t counter,
                                                                           uint32_t ttl,
                                                                           uint16_t port_in1,
                                                                           protocol_type protocol1,
                                                                           uint32_t ipv4_addr1,
                                                                           bool request_flag,
                                                                           uint16_t port_in2 = 0)
    {
        create_subscribe_eo_invoked = true;
        if (!is_set)
        {
            is_sub_msg = request_flag;
            is_set     = true;
        }

        eventgroup_entry_ptr_t value;

        value = std::make_shared<eventgroup_entry_impl>();

        value->m_type          = entry_type::SUBS_EVENT_GRP;
        value->m_service_id    = service_id;
        value->m_instance_id   = instance_id;
        value->m_major_ver     = major_version;
        value->m_eventgroup_id = eventgroup_id;
        value->m_ttl           = 1;

        msg_header->m_entries.emplace_back(value);

        return value;
    }
    static eventgroup_entry_ptr_t create_subscribe_event_ack_entry_and_options(
        std::shared_ptr<message_sd_impl> msg_header,
        uint16_t service_id,
        uint16_t instance_id,
        uint8_t major_version,
        uint16_t eventgroup_id,
        uint32_t ttl,
        uint16_t port,
        protocol_type protocol,
        uint32_t ipv4_addr1,
        uint8_t reserved,
        uint8_t reserved_second,
        uint8_t counter)
    {
        create_suback_eo_invoked = true;
        static eventgroup_entry_ptr_t value;
        return value;
    }

    static eventgroup_entry_ptr_t create_subscribe_event_nack_entry_and_options(
        std::shared_ptr<message_sd_impl> msg_header,
        uint16_t service_id,
        uint16_t instance_id,
        uint8_t major_version,
        uint16_t eventgroup_id,
        uint8_t reserved,
        uint8_t counter)
    {
        create_subnack_eo_invoked = true;
        static eventgroup_entry_ptr_t value;
        return value;
    }

    static bool is_sub_msg;
    static bool is_set;
    static bool create_subscribe_eo_invoked;
    static bool create_suback_eo_invoked;
    static bool create_subnack_eo_invoked;
    static bool create_find_entry_invoked;
    static bool create_offer_eo_invoked;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_MESSAGE_FACTORY_H_
