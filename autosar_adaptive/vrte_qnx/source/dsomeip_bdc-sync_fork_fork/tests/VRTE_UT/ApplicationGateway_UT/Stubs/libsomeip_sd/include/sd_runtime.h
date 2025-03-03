#ifndef SOMEIP_SD_RUNTIME_H
#define SOMEIP_SD_RUNTIME_H

#include "ara/core/string.h"
#include "sd_handler_types.h"

#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
enum class class_state : uint8_t
{
    UNKNOWN     = 0,
    INITIALIZED = 1,
    STARTED     = 2,
    STOPPED     = 3
};

enum class sd_message : uint8_t
{
    UNKNOWN            = 0,
    FIND_SERVICE       = 1,
    STOP_FIND_SERVICE  = 2,
    OFFER_SERVICE      = 3,
    STOP_OFFER_SERVICE = 4,
    SUBSCRIBE          = 5,
    UNSUBSCRIBE        = 6,
    SUBSCRIBE_ACK      = 7,
    SUBSCRIBE_NACK     = 8
};

class sd_runtime
{
public:
    sd_runtime(const ara::core::String& apl_name);
    virtual ~sd_runtime();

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
    void get_tcp_connection_state();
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
    ara::core::String m_apl_name;
    bool m_availability_handler_invoked{false};
    bool m_subscription_handler_invoked{false};
    bool m_subscriber_handler_invoked{false};
    bool m_tcp_state_handler_invoked{false};
    bool m_tcp_state_connected{false};

private:
    class sd_runtime_impl;
    std::unique_ptr<sd_runtime_impl> m_sd_runtime;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_SD_RUNTIME_H
