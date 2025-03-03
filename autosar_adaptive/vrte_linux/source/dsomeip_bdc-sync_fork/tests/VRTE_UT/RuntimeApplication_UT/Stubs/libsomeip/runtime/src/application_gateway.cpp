#include "application_gateway.h"

namespace ara
{
namespace com
{
namespace someip
{
std::function<void(void)> application_gateway::m_init_handler;
std::function<void(void)> application_gateway::m_start_handler;
std::function<void(void)> application_gateway::m_stop_handler;
std::function<void(void)> application_gateway::m_send_handler;
std::function<void(void)> application_gateway::m_offer_handler;
std::function<void(void)> application_gateway::m_stop_offer_handler;
std::function<void(void)> application_gateway::m_available_handler;
std::function<void(void)> application_gateway::m_available_instances_handler;
std::function<void(void)> application_gateway::m_register_availability_handler;
std::function<void(void)> application_gateway::m_unregister_availability_handler;
std::function<void(void)> application_gateway::m_subscribe_handler;
std::function<void(void)> application_gateway::m_unsubscribe_handler;
std::function<void(void)> application_gateway::m_register_substate_handler;
std::function<void(void)> application_gateway::m_unregister_substate_handler;
std::function<void(void)> application_gateway::m_register_msg_handler;
std::function<void(void)> application_gateway::m_unregister_msg_handler;
uint8_t application_gateway::m_initialize_count = 0;
/**
 * \brief Constructor
 * \param[in] apl_name Application name
 */
application_gateway::application_gateway(const ara::core::String& apl_name)
{
}

/**
 * \brief Destructor
 */
application_gateway::~application_gateway()
{
}

void application_gateway::init()
{
    if (m_init_handler)
    {
        m_init_handler();
    }
    m_initialize_count++;
}
void application_gateway::start()
{
    if (m_start_handler)
    {
        m_start_handler();
    }
}
void application_gateway::stop()
{
    if (m_stop_handler)
    {
        m_stop_handler();
    }
}

bool application_gateway::send_message(std::shared_ptr<message> tx_msg) const
{
    if (m_send_handler)
    {
        m_send_handler();
    }
    return false;
}
void application_gateway::offer_service(service_id_t service_id,
                                        instance_id_t instance_id,
                                        major_version_t major,
                                        minor_version_t minor)
{
    if (m_offer_handler)
    {
        m_offer_handler();
    }
}

void application_gateway::stop_offer_service(service_id_t service_id,
                                             instance_id_t instance_id,
                                             major_version_t major,
                                             minor_version_t minor)
{
    if (m_stop_offer_handler)
    {
        m_stop_offer_handler();
    }
}

void application_gateway::subscribe(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major,
                                    event_id_t event_id)
{
    if (m_subscribe_handler)
    {
        m_subscribe_handler();
    }
}

void application_gateway::unsubscribe(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major,
                                      event_id_t event_id)
{
    if (m_unsubscribe_handler)
    {
        m_unsubscribe_handler();
    }
}

void application_gateway::register_availability_handler(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        major_version_t major,
                                                        minor_version_t minor,
                                                        bool any_flag,
                                                        const availability_handler_t& handler) const
{
    if (m_register_availability_handler)
    {
        m_register_availability_handler();
    }
}

void application_gateway::unregister_availability_handler(service_id_t service_id,
                                                          instance_id_t instance_id,
                                                          major_version_t major,
                                                          minor_version_t minor,
                                                          bool any_flag) const
{
    if (m_unregister_availability_handler)
    {
        m_unregister_availability_handler();
    }
}

void application_gateway::register_subscriptionstate_handler(service_id_t service_id,
                                                             instance_id_t instance_id,
                                                             major_version_t major,
                                                             event_id_t event,
                                                             const sub_state_handler_t& handler)
{
    if (m_register_substate_handler)
    {
        m_register_substate_handler();
    }
}

void application_gateway::unregister_subscriptionstate_handler(service_id_t service_id,
                                                               instance_id_t instance_id,
                                                               major_version_t major,
                                                               event_id_t event)
{
    if (m_unregister_substate_handler)
    {
        m_unregister_substate_handler();
    }
}

void application_gateway::register_message_handler(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   method_id_t method_id,
                                                   major_version_t major,
                                                   const message_handler_t& handler)
{
    if (m_register_msg_handler)
    {
        m_register_msg_handler();
    }
}

void application_gateway::unregister_message_handler(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     method_id_t method_id,
                                                     major_version_t major)
{
    if (m_unregister_msg_handler)
    {
        m_unregister_msg_handler();
    }
}

bool application_gateway::is_available(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       minor_version_t minor)
{
    if (m_available_handler)
    {
        m_available_handler();
    }
    return false;
}

void application_gateway::get_available_instances(std::shared_ptr<available_instance_map_t> instances)
{
    if (m_available_instances_handler)
    {
        m_available_instances_handler();
    }
}
// stubs for testing app_gw invocation

void application_gateway::set_init_cbk_stub(std::function<void(void)> handler)
{
    m_init_handler = handler;
}

void application_gateway::set_start_cbk_stub(std::function<void(void)> handler)
{
    m_start_handler = handler;
}

void application_gateway::set_stop_cbk_stub(std::function<void(void)> handler)
{
    m_stop_handler = handler;
}

void application_gateway::set_send_cbk_stub(std::function<void(void)> handler)
{
    m_send_handler = handler;
}

void application_gateway::set_offer_cbk_stub(std::function<void(void)> handler)
{
    m_offer_handler = handler;
}

void application_gateway::set_stop_offer_cbk_stub(std::function<void(void)> handler)
{
    m_stop_offer_handler = handler;
}

void application_gateway::set_available_cbk_stub(std::function<void(void)> handler)
{
    m_available_handler = handler;
}

void application_gateway::set_available_instances_cbk_stub(std::function<void(void)> handler)
{
    m_available_instances_handler = handler;
}

void application_gateway::set_register_availability_cbk_stub(std::function<void(void)> handler)
{
    m_register_availability_handler = handler;
}

void application_gateway::set_unregister_availability_cbk_stub(std::function<void(void)> handler)
{
    m_unregister_availability_handler = handler;
}

void application_gateway::set_subscribe_cbk_stub(std::function<void(void)> handler)
{
    m_subscribe_handler = handler;
}

void application_gateway::set_unsubscribe_cbk_stub(std::function<void(void)> handler)
{
    m_unsubscribe_handler = handler;
}

void application_gateway::set_register_substate_cbk_stub(std::function<void(void)> handler)
{
    m_register_substate_handler = handler;
}

void application_gateway::set_unregister_substate_cbk_stub(std::function<void(void)> handler)
{
    m_unregister_substate_handler = handler;
}

void application_gateway::set_register_msg_cbk_stub(std::function<void(void)> handler)
{
    m_register_msg_handler = handler;
}

void application_gateway::set_unregister_msg_cbk_stub(std::function<void(void)> handler)
{
    m_unregister_msg_handler = handler;
}

} // namespace someip
} // namespace com
} // namespace ara