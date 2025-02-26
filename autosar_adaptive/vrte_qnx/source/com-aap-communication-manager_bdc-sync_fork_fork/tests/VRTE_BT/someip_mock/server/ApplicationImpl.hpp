#ifndef SOMEIP_MOCK_APPLICATIONIMPL_HPP
#define SOMEIP_MOCK_APPLICATIONIMPL_HPP

#include "SomeipMockServer.hpp"
#include "com-someip/application.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * @brief Class implementation of the someip 'application' interface.
 *
 * Most of the functions just forwards the information to the SomeipMockServer.
 */
class ApplicationImpl : public application
{
public:
    ApplicationImpl() = default;

    bool init() override
    {
        return true;
    }

    void start() override
    {
    }

    void stop() override
    {
    }

    void send_message(std::shared_ptr<message> message) override
    {
        mockServer_.sendMessageNotification(*message);
    }

    void offer_service(service_id_t service_id,
                       instance_id_t instance_id,
                       major_version_t major_version,
                       minor_version_t minor_version) override
    {
        mockServer_.offerServiceNotification(service_id, instance_id, major_version, minor_version);
    }

    void stop_offer_service(service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            minor_version_t minor_version) override
    {
        mockServer_.stopOfferServiceNotification(service_id, instance_id, major_version, minor_version);
    }

    bool is_available(service_id_t, instance_id_t, major_version_t, minor_version_t) override
    {
        return true;
    }

    void get_available_instances(
        std::shared_ptr<ara::core::Map<std::tuple<service_id_t, instance_id_t, major_version_t, minor_version_t>, bool>>)
        override
    {
    }

    void register_availability_handler(service_id_t service_id,
                                       instance_id_t instance_id,
                                       const availability_handler_t& handler,
                                       major_version_t major,
                                       minor_version_t minor,
                                       bool) override
    {
        mockServer_.registerAvailabilityHandler(service_id, instance_id, handler, major, minor);
    }

    void unregister_availability_handler(service_id_t service_id,
                                         instance_id_t instance_id,
                                         major_version_t major,
                                         minor_version_t minor,
                                         bool) override
    {
        mockServer_.unregisterAvailabilityHandler(service_id, instance_id, major, minor);
    }

    void subscribe(service_id_t service_id,
                   instance_id_t instance_id,
                   major_version_t major,
                   event_id_t event_id = ANY_EVENT) override
    {
        mockServer_.subscribeNotification(service_id, instance_id, major, event_id);
    }

    void unsubscribe(service_id_t service_id,
                     instance_id_t instance_id,
                     event_id_t event_id,
                     major_version_t major) override
    {
        mockServer_.unsubscribeNotification(service_id, instance_id, event_id, major);
    }

    void register_subscriptionstate_handler(service_id_t service_id,
                                            instance_id_t instance_id,
                                            major_version_t major,
                                            event_id_t event_id,
                                            const sub_state_handler_t& handler) override
    {
        mockServer_.registerSubscriptionstateHandler(service_id, instance_id, major, event_id, handler);
    }

    void unregister_subscriptionstate_handler(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major,
                                              event_id_t event_id) override
    {
        mockServer_.unregisterSubscriptionstateHandler(service_id, instance_id, major, event_id);
    }

    void register_message_handler(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major,
                                  method_id_t method_id,
                                  const message_handler_t& message_handler) override
    {
        mockServer_.registerMessageHandler(service_id, instance_id, major, method_id, message_handler);
    }

    void unregister_message_handler(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major,
                                    method_id_t method_id) override
    {
        mockServer_.unregisterMessageHandler(service_id, instance_id, major, method_id);
    }

private:
    /** @brief MockServer member. */
    someip_mock::SomeipMockServer mockServer_;
};
} // namespace someip
} // namespace com
} // namespace ara

#endif
