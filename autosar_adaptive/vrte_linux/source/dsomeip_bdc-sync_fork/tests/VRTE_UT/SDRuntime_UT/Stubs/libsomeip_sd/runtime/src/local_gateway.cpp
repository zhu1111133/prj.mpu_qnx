#include "local_gateway.h"

namespace ara
{
namespace com
{
namespace someip
{
local_gateway::local_gateway(const ara::core::String& apl_name)
    : m_apl_name(apl_name), m_sd_mgr(service_discovery_manager::get())
{
}

local_gateway::~local_gateway()
{
}

bool local_gateway::init()
{
    m_sd_mgr.m_state = class_state::INITIALIZED;
    return true;
}

void local_gateway::start()
{
    m_sd_mgr.m_state = class_state::STARTED;
}

void local_gateway::stop()
{
    m_sd_mgr.m_state = class_state::STOPPED;
}

void local_gateway::register_availability_handler(const sd_availability_handler_t& handler)
{
    const service_id_t service_id       = 0x1;
    const instance_id_t instance_id     = 0x1;
    const major_version_t major_version = 0x1;
    const minor_version_t minor_version = 0x1;
    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    const bool is_reboot_detected                   = false;
    const bool is_available                         = false;
    const bool has_expired                          = false;
    const e_availability_status availability_status = e_availability_status::E_UPDATED;

    if (handler)
    {
        handler(service_id,
                instance_id,
                major_version,
                minor_version,
                ipv4_endpoints,
                is_reboot_detected,
                is_available,
                has_expired,
                availability_status);
    }
}

void local_gateway::register_subscription_handler(const sd_subscription_handler_t& handler)
{
    const service_id_t service_id       = 0x1;
    const instance_id_t instance_id     = 0x1;
    const major_version_t major_version = 0x1;
    const eventgroup_id_t eventgroup_id = 0x1;
    const endpoint_t ipv4_endpoints     = std::make_pair(0x1, 0x3);
    const bool is_reboot_detected       = false;
    const bool is_subscribed            = false;
    const bool has_expired              = false;
    const bool is_subscribe_sent        = false;

    if (handler)
    {
        handler(service_id,
                instance_id,
                major_version,
                eventgroup_id,
                ipv4_endpoints,
                is_reboot_detected,
                is_subscribed,
                has_expired,
                is_subscribe_sent);
    }
}

void local_gateway::register_subscriber_handler(const sd_subscriber_handler_t& handler)
{
    const service_id_t service_id       = 0x1;
    const instance_id_t instance_id     = 0x1;
    const major_version_t major_version = 0x1;
    const eventgroup_id_t eventgroup_id = 0x1;
    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    const bool is_initial_data = false;
    const bool is_subscribed   = false;
    const bool is_expired      = false;
    const bool is_suback_sent  = false;

    if (handler)
    {
        handler(service_id,
                instance_id,
                major_version,
                eventgroup_id,
                ipv4_endpoints,
                is_initial_data,
                is_subscribed,
                is_expired,
                is_suback_sent);
    }
}

void local_gateway::register_tcp_state_handler(const sd_tcp_state_handler_t& handler)
{
    const service_id_t service_id   = 0x1;
    const instance_id_t instance_id = 0x1;
    const major_version_t major     = 0x1;
    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    bool is_connected = false;

    if (handler)
    {
        handler(service_id, instance_id, major, ipv4_endpoints, is_connected);
    }
}

void local_gateway::find_service(service_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major_version,
                                 minor_version_t minor_version)
{
    m_sd_mgr.m_sd_message = sd_message::FIND_SERVICE;
}

void local_gateway::stop_find_service(service_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major_version,
                                      minor_version_t minor_version)
{
    m_sd_mgr.m_sd_message = sd_message::STOP_FIND_SERVICE;
}

void local_gateway::offer_service(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major_version,
                                  minor_version_t minor_version)
{
    m_sd_mgr.m_sd_message = sd_message::OFFER_SERVICE;
}

void local_gateway::stop_offer_service(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major_version,
                                       minor_version_t minor_version)
{
    m_sd_mgr.m_sd_message = sd_message::STOP_OFFER_SERVICE;
}

void local_gateway::subscribe(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major_version,
                              eventgroup_id_t eventgroup_id,
                              const ara::core::Map<protocol_type, endpoint_t>& endpoints)
{
    source_endpoint_s source_endpoint;
    m_sd_mgr.m_sd_message = sd_message::SUBSCRIBE;
}
void local_gateway::unsubscribe(service_id_t service_id,
                                instance_id_t instance_id,
                                major_version_t major_version,
                                eventgroup_id_t eventgroup_id,
                                const ara::core::Map<protocol_type, endpoint_t>& endpoints)
{
    source_endpoint_s source_endpoint;
    m_sd_mgr.m_sd_message = sd_message::UNSUBSCRIBE;
}

} // namespace someip
} // namespace com
} // namespace ara
