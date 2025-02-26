#ifndef SOMEIP_SD_MANAGER_H
#define SOMEIP_SD_MANAGER_H

#include "sd_map_handler.h"
#include "sd_message_factory.h"

#include <ara/core/map.h>
#include <ara/core/string.h>

namespace ara
{
namespace com
{
namespace someip
{

using lg_find_ttl_expiry_cbk_t
    = std::function<void(service_id_t, instance_id_t, major_version_t, minor_version_t, const ara::core::String&)>;
using lg_offer_ttl_expiry_cbk_t = std::function<void(service_id_t, instance_id_t, major_version_t, minor_version_t)>;
using lg_availability_cbk_t
    = std::function<void(service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool, option_arr_t&)>;
using lg_server_subscription_cbk_t = std::function<
    void(service_id_t, instance_id_t, eventgroup_id_t, major_version_t, bool, bool, option_arr_t&, bool, bool)>;
using lg_client_subscription_cbk_t = std::function<
    void(service_id_t, instance_id_t, eventgroup_id_t, major_version_t, bool, bool, option_arr_t&, bool, bool)>;
using lg_request_tcp_state_cbk_t
    = std::function<void(service_id_t, instance_id_t, major_version_t, eventgroup_id_t, option_arr_t&)>;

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

class service_discovery_manager
{
public:
    static service_discovery_manager& get();

    bool init();
    void start();
    void stop();

    void local_find_service(const ara::core::String& app_name,
                            service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major,
                            minor_version_t minor);
    void local_stop_find_service(const ara::core::String& app_name,
                                 service_id_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major,
                                 minor_version_t minor);
    void local_offer_service(const ara::core::String& app_name,
                             service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major,
                             minor_version_t minor);
    void local_stop_offer_service(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major,
                                  minor_version_t minor);
    void local_subscribe(const ara::core::String& app_name,
                         service_id_t service_id,
                         instance_id_t instance_id,
                         major_version_t major,
                         eventgroup_id_t eventgroup_id,
                         const source_endpoint_s& source_endpoint);
    void local_unsubscribe(const ara::core::String& app_name,
                           service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major,
                           eventgroup_id_t eventgroup_id,
                           const source_endpoint_s& source_endpoint);
    void send_subscribe_response(service_id_t service_id,
                                 instance_id_t instance_id,
                                 major_version_t major,
                                 eventgroup_id_t eventgroup_id,
                                 const event_endpoint_s& endpoints,
                                 bool suback);
    void handle_aa_reboot(ara::core::String app_name);
    void set_find_ttl_expiry_cbk(const lg_find_ttl_expiry_cbk_t& cbk);
    void set_offer_ttl_expiry_cbk(const lg_offer_ttl_expiry_cbk_t& cbk);
    void set_availability_cbk(const lg_availability_cbk_t& cbk);
    void set_client_subscribe_cbk(const lg_client_subscription_cbk_t& cbk);
    void set_server_subscribe_cbk(const lg_server_subscription_cbk_t& cbk);
    void set_request_tcp_state_cbk(const lg_request_tcp_state_cbk_t& cbk);
    void invoke_find_ttl_expiry_cbk_stub();
    void invoke_find_not_sent_availability_cbk_stub();

    lg_find_ttl_expiry_cbk_t m_find_ttl_cbk;
    lg_offer_ttl_expiry_cbk_t m_offer_ttl_cbk;
    lg_availability_cbk_t m_availability_cbk;
    lg_client_subscription_cbk_t m_lg_client_subscribe_cbk;
    lg_server_subscription_cbk_t m_lg_server_subscribe_cbk;
    lg_request_tcp_state_cbk_t m_tcp_state_cbk;

    bool m_initialized;
    class_state m_state{class_state::UNKNOWN};
    sd_message m_sd_message{sd_message::UNKNOWN};
    ara::core::Map<offer_service_keys_s, minor_version_t> dummy_offer_map;

    bool m_subscribe_response;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
