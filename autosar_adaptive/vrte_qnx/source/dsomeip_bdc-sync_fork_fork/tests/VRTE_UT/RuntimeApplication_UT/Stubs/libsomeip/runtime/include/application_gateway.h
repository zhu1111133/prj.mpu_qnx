
#ifndef SOMEIP_APPLICATION_GATEWAY_H
#define SOMEIP_APPLICATION_GATEWAY_H

#include "config_manager.h"
#include "handler_types.h"
#include "primitive_types.h"
#include "someip_types.h"

#include <memory>

namespace ara
{
namespace com
{
namespace someip
{

class application_gateway : public std::enable_shared_from_this<application_gateway>
{
public:
    application_gateway(const ara::core::String& apl_name);
    virtual ~application_gateway();

    void init();
    void start();
    void stop();

    bool send_message(std::shared_ptr<message> tx_msg) const;
    void offer_service(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);
    void stop_offer_service(service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major,
                            minor_version_t minor);

    void subscribe(service_id_t service_id,
                   instance_id_t instance_id,
                   major_version_t major,
                   event_id_t event_id);
    void unsubscribe(service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major,
                     event_id_t event_id);

    void register_availability_handler(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       minor_version_t minor,
                                       bool any_flag,
                                       const availability_handler_t& handler) const;
    void unregister_availability_handler(service_id_t service_id,
                                         instance_id_t instance_id,
                                         major_version_t major,
                                         minor_version_t minor,
                                         bool any_flag) const;

    static void register_subscriptionstate_handler(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major,
                                                   event_id_t event,
                                                   const sub_state_handler_t& handler);
    static void unregister_subscriptionstate_handler(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major,
                                                     event_id_t event);

    static void register_message_handler(service_id_t service_id,
                                         instance_id_t instance_id,
                                         method_id_t method_id,
                                         major_version_t major,
                                         const message_handler_t& handler);
    static void unregister_message_handler(service_id_t service_id,
                                           instance_id_t instance_id,
                                           method_id_t method_id,
                                           major_version_t major);
    static bool is_available(service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor);
    static void get_available_instances(std::shared_ptr<available_instance_map_t> instances);

    // stubs for testing app_gw invocation
    static void set_init_cbk_stub(std::function<void(void)> handler);
    static void set_start_cbk_stub(std::function<void(void)> handler);
    static void set_stop_cbk_stub(std::function<void(void)> handler);
    static void set_send_cbk_stub(std::function<void(void)> handler);
    static void set_offer_cbk_stub(std::function<void(void)> handler);
    static void set_stop_offer_cbk_stub(std::function<void(void)> handler);
    static void set_available_cbk_stub(std::function<void(void)> handler);
    static void set_available_instances_cbk_stub(std::function<void(void)> handler);
    static void set_register_availability_cbk_stub(std::function<void(void)> handler);
    static void set_unregister_availability_cbk_stub(std::function<void(void)> handler);
    static void set_subscribe_cbk_stub(std::function<void(void)> handler);
    static void set_unsubscribe_cbk_stub(std::function<void(void)> handler);
    static void set_register_substate_cbk_stub(std::function<void(void)> handler);
    static void set_unregister_substate_cbk_stub(std::function<void(void)> handler);
    static void set_register_msg_cbk_stub(std::function<void(void)> handler);
    static void set_unregister_msg_cbk_stub(std::function<void(void)> handler);

    static std::function<void(void)> m_init_handler;
    static std::function<void(void)> m_start_handler;
    static std::function<void(void)> m_stop_handler;
    static std::function<void(void)> m_send_handler;
    static std::function<void(void)> m_offer_handler;
    static std::function<void(void)> m_stop_offer_handler;
    static std::function<void(void)> m_available_handler;
    static std::function<void(void)> m_available_instances_handler;
    static std::function<void(void)> m_register_availability_handler;
    static std::function<void(void)> m_unregister_availability_handler;
    static std::function<void(void)> m_subscribe_handler;
    static std::function<void(void)> m_unsubscribe_handler;
    static std::function<void(void)> m_register_substate_handler;
    static std::function<void(void)> m_unregister_substate_handler;
    static std::function<void(void)> m_register_msg_handler;
    static std::function<void(void)> m_unregister_msg_handler;

    static uint8_t m_initialize_count;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_APPLICATION_GATEWAY_H