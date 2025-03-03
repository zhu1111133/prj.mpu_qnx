#include "service_discovery_manager.h"

namespace ara
{
namespace com
{
namespace someip
{
service_discovery_manager& service_discovery_manager::get()
{
    static service_discovery_manager the_sd_manager;
    return the_sd_manager;
}

bool service_discovery_manager::init()
{
    m_state = class_state::INITIALIZED;
    return m_initialized;
}

void service_discovery_manager::start()
{
    m_state = class_state::STARTED;
}

void service_discovery_manager::stop()
{
    m_state = class_state::STOPPED;
}

void service_discovery_manager::local_find_service(const ara::core::String& app_name,
                                                   service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major,
                                                   minor_version_t minor)
{
    m_sd_message = sd_message::FIND_SERVICE;
}

void service_discovery_manager::local_stop_find_service(const ara::core::String& app_name,
                                                        service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        major_version_t major,
                                                        minor_version_t minor)
{
    m_sd_message = sd_message::STOP_FIND_SERVICE;
}

void service_discovery_manager::local_offer_service(const ara::core::String& app_name,
                                                    service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major,
                                                    minor_version_t minor)
{
    offer_service_keys_s offer_key = {service_id, instance_id, major};
    dummy_offer_map.emplace(offer_key, minor);
}

void service_discovery_manager::local_stop_offer_service(service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major,
                                                         minor_version_t minor)
{
    offer_service_keys_s offer_key = {service_id, instance_id, major};
    dummy_offer_map.erase(offer_key);
}

void service_discovery_manager::local_subscribe(const ara::core::String& app_name,
                                                service_id_t service_id,
                                                instance_id_t instance_id,
                                                major_version_t major,
                                                eventgroup_id_t eventgroup_id,
                                                const source_endpoint_s& source_endpoint)
{
    m_sd_message = sd_message::SUBSCRIBE;
}

void service_discovery_manager::local_unsubscribe(const ara::core::String& app_name,
                                                  service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major,
                                                  eventgroup_id_t eventgroup_id,
                                                  const source_endpoint_s& source_endpoint)
{
    m_sd_message = sd_message::UNSUBSCRIBE;
}

void service_discovery_manager::send_subscribe_response(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        major_version_t major,
                                                        eventgroup_id_t eventgroup_id,
                                                        const event_endpoint_s& endpoints,
                                                        bool suback)
{
    m_subscribe_response = suback;
}

void service_discovery_manager::handle_aa_reboot(ara::core::String app_name)
{
}

void service_discovery_manager::set_find_ttl_expiry_cbk(const lg_find_ttl_expiry_cbk_t& cbk)
{
    m_find_ttl_cbk = cbk;
}

void service_discovery_manager::set_offer_ttl_expiry_cbk(const lg_offer_ttl_expiry_cbk_t& cbk)
{
    m_offer_ttl_cbk = cbk;
}

void service_discovery_manager::set_availability_cbk(const lg_availability_cbk_t& cbk)
{
    m_availability_cbk = cbk;
}

void service_discovery_manager::set_client_subscribe_cbk(const lg_client_subscription_cbk_t& cbk)
{
    m_lg_client_subscribe_cbk = cbk;
}

void service_discovery_manager::set_server_subscribe_cbk(const lg_server_subscription_cbk_t& cbk)
{
    m_lg_server_subscribe_cbk = cbk;
}

void service_discovery_manager::set_request_tcp_state_cbk(const lg_request_tcp_state_cbk_t& cbk)
{
    m_tcp_state_cbk = cbk;
}

void service_discovery_manager::invoke_find_ttl_expiry_cbk_stub()
{
    if (m_find_ttl_cbk)
    {
        service_id_t service_id       = 0x0063;
        instance_id_t instance_id     = 0x0013;
        major_version_t major_version = 0x01;
        minor_version_t minor_version = 0x00;
        m_find_ttl_cbk(service_id, instance_id, major_version, minor_version, "");
    }
}

void service_discovery_manager::invoke_find_not_sent_availability_cbk_stub()
{
    if (m_availability_cbk)
    {
        service_id_t service_id       = 0x0063;
        instance_id_t instance_id     = 0x0013;
        major_version_t major_version = 0x01;
        minor_version_t minor_version = 0x00;
        option_arr_t endpoints;
        m_availability_cbk(service_id, instance_id, major_version, minor_version, true, false, endpoints);
    }
}

} // namespace someip
} // namespace com
} // namespace ara
