#include "runtime_application.h"

namespace ara
{
namespace com
{
namespace someip
{
runtime_application::runtime_application(ara::core::String apl_name)
{
}
runtime_application::~runtime_application()
{
}

bool runtime_application::init()
{
    return true;
}
void runtime_application::start()
{
}
void runtime_application::stop()
{
}
void runtime_application::send_message(std::shared_ptr<message> message)
{
}

void runtime_application::offer_service(service_id_t service_id,
                                        instance_id_t instance_id,
                                        major_version_t major_version,
                                        minor_version_t minor_version)
{
}
void runtime_application::stop_offer_service(service_id_t service_id,
                                             instance_id_t instance_id,
                                             major_version_t major_version,
                                             minor_version_t minor_version)
{
}
bool runtime_application::is_available(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major_version,
                                       minor_version_t minor_version)
{
    return true;
}
void runtime_application::get_available_instances(std::shared_ptr<available_instance_map_t> instances)
{
}

void runtime_application::register_availability_handler(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        const availability_handler_t& handler,
                                                        major_version_t major,
                                                        minor_version_t minor,
                                                        bool any_flag)
{
}
void runtime_application::unregister_availability_handler(service_id_t service_id,
                                                          instance_id_t instance_id,
                                                          major_version_t major,
                                                          minor_version_t minor,
                                                          bool any_flag)
{
}

void runtime_application::subscribe(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major,
                                    event_id_t event_id)
{
}
void runtime_application::unsubscribe(service_id_t service_id,
                                      instance_id_t instance_id,
                                      event_id_t event_id,
                                      major_version_t major)
{
}

void runtime_application::register_subscriptionstate_handler(service_id_t service_id,
                                                             instance_id_t instance_id,
                                                             major_version_t major,
                                                             event_id_t event_id,
                                                             const sub_state_handler_t& handler)
{
}
void runtime_application::unregister_subscriptionstate_handler(service_id_t service_id,
                                                               instance_id_t instance_id,
                                                               major_version_t major,
                                                               event_id_t event_id)
{
}

void runtime_application::register_message_handler(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major,
                                                   method_id_t method_id,
                                                   const message_handler_t& message_handler)
{
}
void runtime_application::unregister_message_handler(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major,
                                                     method_id_t method_id)
{
}

} // namespace someip
} // namespace com
} // namespace ara
