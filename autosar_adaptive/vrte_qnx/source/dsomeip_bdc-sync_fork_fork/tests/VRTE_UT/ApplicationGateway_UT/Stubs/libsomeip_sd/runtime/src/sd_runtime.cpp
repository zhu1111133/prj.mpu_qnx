#include "sd_runtime.h"

namespace ara
{
namespace com
{
namespace someip
{
class sd_runtime::sd_runtime_impl
{
public:
    sd_runtime_impl(const ara::core::String& apl_name);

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

    void invoke_availability_handler_stub();
    void invoke_offer_ttl_expired_availability_handler_stub();
    void invoke_offer_service_availability_handler_stub();
    void invoke_stop_offer_service_availability_handler_stub();
    void invoke_subscribe_subscriber_handler_stub();
    void invoke_unsubscribe_subscriber_handler_stub();
    void invoke_subscribe_expired_subscriber_handler_stub();
    void invoke_suback_send_failed_subscriber_handler_stub();
    void invoke_tcp_state_handler_stub();
    void invoke_subscription_handler_stub();
    void invoke_failure_to_send_subscribe_stub(service_id_t service_id,
                                               instance_id_t instance_id,
                                               major_version_t major_version,
                                               eventgroup_id_t eventgroup_id,
                                               endpoint_t ipv4_endpoints);
    void invoke_on_expiry_tx_subscribe_stub(service_id_t service_id,
                                            instance_id_t instance_id,
                                            major_version_t major_version,
                                            eventgroup_id_t eventgroup_id,
                                            endpoint_t ipv4_endpoints);
    void invoke_on_rx_subscribe_nack_stub(service_id_t service_id,
                                          instance_id_t instance_id,
                                          major_version_t major_version,
                                          eventgroup_id_t eventgroup_id,
                                          endpoint_t ipv4_endpoints);
    class_state m_state{class_state::UNKNOWN};
    sd_message m_sd_message{sd_message::UNKNOWN};

    bool m_initialized{false};
    bool m_availability_handler_invoked{false};
    bool m_subscription_handler_invoked{false};
    bool m_subscriber_handler_invoked{false};
    bool m_tcp_state_handler_invoked{false};
    bool m_tcp_state_connected{false};
    sd_availability_handler_t m_availability_handler;
    sd_subscription_handler_t m_subscription_handler;
    sd_subscriber_handler_t m_subscriber_handler;
    sd_tcp_state_handler_t m_tcp_state_handler;
};

sd_runtime::sd_runtime(const ara::core::String& apl_name)
    : m_apl_name(apl_name), m_sd_runtime(std::make_unique<sd_runtime_impl>(apl_name))
{
}

sd_runtime::~sd_runtime()
{
}

bool sd_runtime::init()
{
    bool result = m_sd_runtime->init();
    m_state     = m_sd_runtime->m_state;
    return result;
}

void sd_runtime::start()
{
    m_sd_runtime->start();
    m_state = m_sd_runtime->m_state;
}

void sd_runtime::stop()
{
    m_sd_runtime->stop();
    m_state = m_sd_runtime->m_state;
    if (m_apl_name == "BAD_WEAK_PTR_APP")
    {
        throw std::bad_weak_ptr();
    }
}

void sd_runtime::find_service(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major_version,
                              minor_version_t minor_version)
{
    m_sd_runtime->find_service(service_id, instance_id, major_version, minor_version);
    m_sd_message = m_sd_runtime->m_sd_message;
}

void sd_runtime::stop_find_service(service_id_t service_id,
                                   instance_id_t instance_id,
                                   major_version_t major_version,
                                   minor_version_t minor_version)
{
    m_sd_runtime->stop_find_service(service_id, instance_id, major_version, minor_version);
}

void sd_runtime::offer_service(service_id_t service_id,
                               instance_id_t instance_id,
                               major_version_t major_version,
                               minor_version_t minor_version)
{
    m_sd_runtime->offer_service(service_id, instance_id, major_version, minor_version);
    m_sd_message = m_sd_runtime->m_sd_message;
}

void sd_runtime::subscribe(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major_version,
                           eventgroup_id_t eventgroup_id,
                           const ara::core::Map<protocol_type, endpoint_t>& endpoints)
{
    m_sd_runtime->subscribe(service_id, instance_id, major_version, eventgroup_id, endpoints);
    m_sd_message = m_sd_runtime->m_sd_message;
}
void sd_runtime::unsubscribe(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_version,
                             eventgroup_id_t eventgroup_id,
                             const ara::core::Map<protocol_type, endpoint_t>& endpoints)
{
    m_sd_runtime->unsubscribe(service_id, instance_id, major_version, eventgroup_id, endpoints);
    m_sd_message = m_sd_runtime->m_sd_message;
}

void sd_runtime::stop_offer_service(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major_version,
                                    minor_version_t minor_version)
{
    m_sd_runtime->stop_offer_service(service_id, instance_id, major_version, minor_version);
    m_sd_message = m_sd_runtime->m_sd_message;
}

void sd_runtime::register_availability_handler(const sd_availability_handler_t& handler)
{
    m_sd_runtime->register_availability_handler(handler);
    m_availability_handler_invoked = m_sd_runtime->m_availability_handler_invoked;
}

void sd_runtime::register_subscription_handler(const sd_subscription_handler_t& handler)
{
    m_sd_runtime->register_subscription_handler(handler);
    m_subscription_handler_invoked = m_sd_runtime->m_subscription_handler_invoked;
}

void sd_runtime::register_subscriber_handler(const sd_subscriber_handler_t& handler)
{
    m_sd_runtime->register_subscriber_handler(handler);
    m_subscriber_handler_invoked = m_sd_runtime->m_subscriber_handler_invoked;
}

void sd_runtime::register_tcp_state_handler(const sd_tcp_state_handler_t& handler)
{
    m_sd_runtime->register_tcp_state_handler(handler);
    m_tcp_state_handler_invoked = m_sd_runtime->m_tcp_state_handler_invoked;
}

void sd_runtime::invoke_availability_handler_stub()
{
    m_sd_runtime->invoke_availability_handler_stub();
}

void sd_runtime::invoke_offer_ttl_expired_availability_handler_stub()
{
    m_sd_runtime->invoke_offer_ttl_expired_availability_handler_stub();
}

void sd_runtime::invoke_offer_service_availability_handler_stub()
{
    m_sd_runtime->invoke_offer_service_availability_handler_stub();
}

void sd_runtime::invoke_stop_offer_service_availability_handler_stub()
{
    m_sd_runtime->invoke_stop_offer_service_availability_handler_stub();
}

void sd_runtime::invoke_subscribe_subscriber_handler_stub()
{
    m_sd_runtime->invoke_subscribe_subscriber_handler_stub();
}

void sd_runtime::invoke_unsubscribe_subscriber_handler_stub()
{
    m_sd_runtime->invoke_unsubscribe_subscriber_handler_stub();
}

void sd_runtime::invoke_subscribe_expired_subscriber_handler_stub()
{
    m_sd_runtime->invoke_subscribe_expired_subscriber_handler_stub();
}

void sd_runtime::invoke_suback_send_failed_subscriber_handler_stub()
{
    m_sd_runtime->invoke_suback_send_failed_subscriber_handler_stub();
}

void sd_runtime::invoke_tcp_state_handler_stub()
{
    m_sd_runtime->invoke_tcp_state_handler_stub();
}

void sd_runtime::get_tcp_connection_state()
{
    m_tcp_state_connected = m_sd_runtime->m_tcp_state_connected;
}

void sd_runtime::invoke_subscription_handler_stub()
{
    m_sd_runtime->invoke_subscription_handler_stub();
}

void sd_runtime::invoke_failure_to_send_subscribe_stub(service_id_t service_id,
                                                       instance_id_t instance_id,
                                                       major_version_t major_version,
                                                       eventgroup_id_t eventgroup_id,
                                                       endpoint_t ipv4_endpoints)
{
    m_sd_runtime->invoke_failure_to_send_subscribe_stub(service_id,
                                                        instance_id,
                                                        major_version,
                                                        eventgroup_id,
                                                        ipv4_endpoints);
}

void sd_runtime::invoke_on_expiry_tx_subscribe_stub(service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major_version,
                                                    eventgroup_id_t eventgroup_id,
                                                    endpoint_t ipv4_endpoints)
{
    m_sd_runtime->invoke_on_expiry_tx_subscribe_stub(service_id,
                                                     instance_id,
                                                     major_version,
                                                     eventgroup_id,
                                                     ipv4_endpoints);
}

void sd_runtime::invoke_on_rx_subscribe_nack_stub(service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major_version,
                                                  eventgroup_id_t eventgroup_id,
                                                  endpoint_t ipv4_endpoints)
{
    m_sd_runtime->invoke_on_rx_subscribe_nack_stub(service_id, instance_id, major_version, eventgroup_id, ipv4_endpoints);
}

sd_runtime::sd_runtime_impl::sd_runtime_impl(const ara::core::String& apl_name)
{
    m_initialized = !apl_name.empty();
}

bool sd_runtime::sd_runtime_impl::init()
{
    m_state = class_state::INITIALIZED;
    return m_initialized;
}

void sd_runtime::sd_runtime_impl::start()
{
    m_state = class_state::STARTED;
}

void sd_runtime::sd_runtime_impl::stop()
{
    m_state = class_state::STOPPED;
}

void sd_runtime::sd_runtime_impl::find_service(service_id_t service_id,
                                               instance_id_t instance_id,
                                               major_version_t major_version,
                                               minor_version_t minor_version)
{
    m_sd_message = sd_message::FIND_SERVICE;
}

void sd_runtime::sd_runtime_impl::stop_find_service(service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major_version,
                                                    minor_version_t minor_version)
{
}

void sd_runtime::sd_runtime_impl::offer_service(service_id_t service_id,
                                                instance_id_t instance_id,
                                                major_version_t major_version,
                                                minor_version_t minor_version)
{
    m_sd_message = sd_message::OFFER_SERVICE;
}

void sd_runtime::sd_runtime_impl::stop_offer_service(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major_version,
                                                     minor_version_t minor_version)
{
    m_sd_message = sd_message::STOP_OFFER_SERVICE;
}

void sd_runtime::sd_runtime_impl::subscribe(service_id_t service_id,
                                            instance_id_t instance_id,
                                            major_version_t major_version,
                                            eventgroup_id_t eventgroup_id,
                                            const ara::core::Map<protocol_type, endpoint_t>& endpoints)
{
    m_sd_message = sd_message::SUBSCRIBE;
}
void sd_runtime::sd_runtime_impl::unsubscribe(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major_version,
                                              eventgroup_id_t eventgroup_id,
                                              const ara::core::Map<protocol_type, endpoint_t>& endpoints)
{
    m_sd_message = sd_message::UNSUBSCRIBE;
}

void sd_runtime::sd_runtime_impl::register_availability_handler(const sd_availability_handler_t& handler)
{
    m_availability_handler         = handler;
    m_availability_handler_invoked = true;
}

void sd_runtime::sd_runtime_impl::register_subscription_handler(const sd_subscription_handler_t& handler)
{
    m_subscription_handler         = handler;
    m_subscription_handler_invoked = true;
}

void sd_runtime::sd_runtime_impl::register_subscriber_handler(const sd_subscriber_handler_t& handler)
{
    m_subscriber_handler         = handler;
    m_subscriber_handler_invoked = true;
}

void sd_runtime::sd_runtime_impl::register_tcp_state_handler(const sd_tcp_state_handler_t& handler)
{
    m_tcp_state_handler         = handler;
    m_tcp_state_handler_invoked = true;
}

void sd_runtime::sd_runtime_impl::invoke_availability_handler_stub()
{
    if (m_availability_handler)
    {
        service_id_t service_id       = 0x0063;
        instance_id_t instance_id     = 0x0013;
        major_version_t major_version = 0x01;
        minor_version_t minor_version = 0x00;
        ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
        ipv4_endpoints[protocol_type::UDP] = std::make_pair(0xc8a8000a, 0x1771);
        ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xc8a8000a, 0x1771);
        m_availability_handler(service_id,
                               instance_id,
                               major_version,
                               minor_version,
                               ipv4_endpoints,
                               false,
                               false,
                               true,
                               e_availability_status::E_FIND_TTL_EXPIRED);
    }
}

void sd_runtime::sd_runtime_impl::invoke_subscription_handler_stub()
{
    if (m_subscription_handler)
    {
        service_id_t service_id       = 0x0001;
        instance_id_t instance_id     = 0x0002;
        major_version_t major_version = 0x04;
        eventgroup_id_t eventgroup_id = 0x0003;
        endpoint_t ipv4_endpoints     = std::make_pair(0xc0a80114, 0x8000);
        bool is_reboot_detected       = false;
        bool is_subscribed            = true;
        bool has_expired              = false;
        bool is_subscribe_sent        = false;
        m_subscription_handler(service_id,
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

void sd_runtime::sd_runtime_impl::invoke_offer_ttl_expired_availability_handler_stub()
{
    if (m_availability_handler)
    {
        service_id_t service_id       = 0x0063;
        instance_id_t instance_id     = 0x0013;
        major_version_t major_version = 0x01;
        minor_version_t minor_version = 0x00;
        ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
        ipv4_endpoints[protocol_type::UDP] = std::make_pair(0xc8a8000a, 0x1771);
        ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xc8a8000a, 0x1771);
        m_availability_handler(service_id,
                               instance_id,
                               major_version,
                               minor_version,
                               ipv4_endpoints,
                               false,
                               false,
                               true,
                               e_availability_status::E_OFFER_TTL_EXPIRED);
    }
}

void sd_runtime::sd_runtime_impl::invoke_offer_service_availability_handler_stub()
{
    if (m_availability_handler)
    {
        service_id_t service_id       = 0x0063;
        instance_id_t instance_id     = 0x0013;
        major_version_t major_version = 0x01;
        minor_version_t minor_version = 0x00;
        ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
        ipv4_endpoints[protocol_type::UDP] = std::make_pair(0xc8a8000a, 0x1771);
        ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xc8a8000a, 0x1771);
        m_availability_handler(service_id,
                               instance_id,
                               major_version,
                               minor_version,
                               ipv4_endpoints,
                               false,
                               true,
                               false,
                               e_availability_status::E_UPDATED);
    }
}

void sd_runtime::sd_runtime_impl::invoke_stop_offer_service_availability_handler_stub()
{
    if (m_availability_handler)
    {
        service_id_t service_id       = 0x0063;
        instance_id_t instance_id     = 0x0013;
        major_version_t major_version = 0x01;
        minor_version_t minor_version = 0x00;
        ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
        ipv4_endpoints[protocol_type::UDP] = std::make_pair(0xc8a8000a, 0x1771);
        ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xc8a8000a, 0x1771);
        m_availability_handler(service_id,
                               instance_id,
                               major_version,
                               minor_version,
                               ipv4_endpoints,
                               false,
                               false,
                               false,
                               e_availability_status::E_UPDATED);
    }
}

void sd_runtime::sd_runtime_impl::invoke_subscribe_subscriber_handler_stub()
{
    if (m_subscriber_handler)
    {
        service_id_t service_id       = 0x0001;
        instance_id_t instance_id     = 0x0002;
        eventgroup_id_t eventgroup_id = 0x03;
        major_version_t major_version = 0x04;
        bool is_initial_data          = true;
        bool is_subscribed            = true;
        bool is_expired               = false;
        bool is_suback_sent           = true;

        ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
        ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 123);

        m_subscriber_handler(service_id,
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

void sd_runtime::sd_runtime_impl::invoke_unsubscribe_subscriber_handler_stub()
{
    if (m_subscriber_handler)
    {
        service_id_t service_id       = 0x0001;
        instance_id_t instance_id     = 0x0002;
        eventgroup_id_t eventgroup_id = 0x03;
        major_version_t major_version = 0x04;
        bool is_initial_data          = true;
        bool is_subscribed            = false;
        bool is_expired               = false;
        bool is_suback_sent           = true;

        ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
        ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 456);

        m_subscriber_handler(service_id,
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

void sd_runtime::sd_runtime_impl::invoke_subscribe_expired_subscriber_handler_stub()
{
    if (m_subscriber_handler)
    {
        service_id_t service_id       = 0x0001;
        instance_id_t instance_id     = 0x0002;
        eventgroup_id_t eventgroup_id = 0x03;
        major_version_t major_version = 0x04;
        bool is_initial_data          = true;
        bool is_subscribed            = false;
        bool is_expired               = true;
        bool is_suback_sent           = true;

        ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
        ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 456);

        m_subscriber_handler(service_id,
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

void sd_runtime::sd_runtime_impl::invoke_suback_send_failed_subscriber_handler_stub()
{
    if (m_subscriber_handler)
    {
        service_id_t service_id       = 0x0001;
        instance_id_t instance_id     = 0x0002;
        eventgroup_id_t eventgroup_id = 0x03;
        major_version_t major_version = 0x04;
        bool is_initial_data          = true;
        bool is_subscribed            = false;
        bool is_expired               = false;
        bool is_suback_sent           = false;

        ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
        ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 456);

        m_subscriber_handler(service_id,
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

void sd_runtime::sd_runtime_impl::invoke_tcp_state_handler_stub()
{
    if (m_tcp_state_handler)
    {
        service_id_t service_id       = 0x0063;
        instance_id_t instance_id     = 0x0013;
        major_version_t major_version = 0x01;
        bool is_connected             = false;

        ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
        ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A8011E, 8001);

        m_tcp_state_handler(service_id, instance_id, major_version, ipv4_endpoints, is_connected);

        m_tcp_state_connected = is_connected;
    }
}

void sd_runtime::sd_runtime_impl::invoke_failure_to_send_subscribe_stub(service_id_t service_id,
                                                                        instance_id_t instance_id,
                                                                        major_version_t major_version,
                                                                        eventgroup_id_t eventgroup_id,
                                                                        endpoint_t ipv4_endpoints)
{
    if (m_subscription_handler)
    {
        m_subscription_handler(service_id,
                               instance_id,
                               major_version,
                               eventgroup_id,
                               ipv4_endpoints,
                               false,
                               false,
                               false,
                               false);
    }
}

void sd_runtime::sd_runtime_impl::invoke_on_expiry_tx_subscribe_stub(service_id_t service_id,
                                                                     instance_id_t instance_id,
                                                                     major_version_t major_version,
                                                                     eventgroup_id_t eventgroup_id,
                                                                     endpoint_t ipv4_endpoints)
{
    if (m_subscription_handler)
    {
        m_subscription_handler(service_id,
                               instance_id,
                               major_version,
                               eventgroup_id,
                               ipv4_endpoints,
                               false,
                               false,
                               true,
                               true);
    }
}

void sd_runtime::sd_runtime_impl::invoke_on_rx_subscribe_nack_stub(service_id_t service_id,
                                                                   instance_id_t instance_id,
                                                                   major_version_t major_version,
                                                                   eventgroup_id_t eventgroup_id,
                                                                   endpoint_t ipv4_endpoints)
{
    if (m_subscription_handler)
    {
        m_subscription_handler(service_id,
                               instance_id,
                               major_version,
                               eventgroup_id,
                               ipv4_endpoints,
                               false,
                               false,
                               false,
                               true);
    }
}

} // namespace someip
} // namespace com
} // namespace ara
