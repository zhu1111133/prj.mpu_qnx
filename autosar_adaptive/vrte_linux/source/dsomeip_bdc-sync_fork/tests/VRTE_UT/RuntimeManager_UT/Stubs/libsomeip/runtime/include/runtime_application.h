#ifndef SOMEIP_LIB_APL_IMPL_H
#define SOMEIP_LIB_APL_IMPL_H

#include "application.h"
#include "someip_types.h"

namespace ara
{
namespace com
{
namespace someip
{
class runtime_application : public application
{
public:
    runtime_application(ara::core::String apl_name);
    ~runtime_application() override;

    bool init() override;
    void start() override;
    void stop() override;
    void send_message(std::shared_ptr<message> message) override;

    void offer_service(service_id_t service_id,
                       instance_id_t instance_id,
                       major_version_t major_version,
                       minor_version_t minor_version) override;
    void stop_offer_service(service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            minor_version_t minor_version) override;
    bool is_available(service_id_t service_id,
                      instance_id_t instance_id,
                      major_version_t major_version,
                      minor_version_t minor_version) override;
    void get_available_instances(std::shared_ptr<available_instance_map_t> instances) override;

    void register_availability_handler(service_id_t service_id,
                                       instance_id_t instance_id,
                                       const availability_handler_t& handler,
                                       major_version_t major,
                                       minor_version_t minor,
                                       bool any_flag) override;
    void unregister_availability_handler(service_id_t service_id,
                                         instance_id_t instance_id,
                                         major_version_t major,
                                         minor_version_t minor,
                                         bool any_flag) override;

    void subscribe(service_id_t service_id,
                   instance_id_t instance_id,
                   major_version_t major,
                   event_id_t event_id) override;
    void unsubscribe(service_id_t service_id,
                     instance_id_t instance_id,
                     event_id_t event_id,
                     major_version_t major) override;

    void register_subscriptionstate_handler(service_id_t service_id,
                                            instance_id_t instance_id,
                                            major_version_t major,
                                            event_id_t event_id,
                                            const sub_state_handler_t& handler) override;
    void unregister_subscriptionstate_handler(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major,
                                              event_id_t event_id) override;

    void register_message_handler(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major,
                                  method_id_t method_id,
                                  const message_handler_t& message_handler) override;
    void unregister_message_handler(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major,
                                    method_id_t method_id) override;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_APL_IMPL_H
