//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

#ifndef SOMEIP_IF_APL_H
#define SOMEIP_IF_APL_H

#include "ara/core/map.h"
#include "com-someip/constants.h"
#include "com-someip/handler_types.h"
#include "com-someip/primitive_types.h"

#include "gmock/gmock.h"

namespace ara
{
namespace com
{
namespace someip
{
class application
{
public:
    MOCK_METHOD0(init, bool());
    MOCK_METHOD0(start, void());
    MOCK_METHOD0(stop, void());
    MOCK_METHOD1(send_message, void(std::shared_ptr<message> message));

    MOCK_METHOD4(offer_service,
                 void(service_t service_id,
                      instance_id_t instance_id,
                      major_version_t major_version,
                      minor_version_t minor_version));
    MOCK_METHOD4(stop_offer_service,
                 void(service_t service_id,
                      instance_id_t instance_id,
                      major_version_t major_version,
                      minor_version_t minor_version));
    MOCK_METHOD4(is_available,
                 bool(service_t service_id,
                      instance_id_t instance_id,
                      major_version_t major_version,
                      minor_version_t minor_version));
    MOCK_METHOD1(
        get_available_instances,
        void(std::shared_ptr<ara::core::Map<std::tuple<service_t, instance_id_t, major_version_t, minor_version_t>, bool>>
                 service_instances));

    MOCK_METHOD5(register_availability_handler,
                 void(service_t service_id,
                      instance_id_t instance_id,
                      availability_handler_t handler,
                      major_version_t major,
                      minor_version_t minor));
    MOCK_METHOD4(unregister_availability_handler,
                 void(service_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor));

    MOCK_METHOD6(subscribe,
                 void(service_t service_id,
                      instance_id_t instance_id,
                      event_group_t eventgroup_id,
                      major_version_t major,
                      minor_version_t minor,
                      event_t event_id));

    void subscribe(service_t service_id,
                   instance_id_t instance_id,
                   event_group_t eventgroup_id,
                   major_version_t major,
                   minor_version_t minor)
    {
        subscribe(service_id, instance_id, eventgroup_id, major, minor, ANY_EVENT);
    };

    MOCK_METHOD6(unsubscribe,
                 void(service_t service_id,
                      instance_id_t instance_id,
                      event_group_t eventgroup_id,
                      event_t event_id,
                      major_version_t major,
                      minor_version_t minor));
    
    void unsubscribe(service_t service_id,
                             instance_id_t instance_id,
                             event_group_t eventgroup_id,
                             event_t event_id,
                             major_version_t major = ANY_MAJOR)
    {
        unsubscribe(service_id, instance_id, eventgroup_id, event_id, major, ANY_MINOR);
    };
    void unsubscribe(service_t service_id,
                             instance_id_t instance_id,
                             event_group_t eventgroup_id,
                             event_t event_id)
    {
        unsubscribe(service_id, instance_id, eventgroup_id, event_id, ANY_MAJOR, ANY_MINOR);
    };

    MOCK_METHOD7(register_subscriptionstate_handler,
                 void(service_t service_id,
                      instance_id_t instance_id,
                      event_group_t eventgroup_id,
                      major_version_t major,
                      minor_version_t minor,
                      event_t event_id,
                      const sub_state_handler_t& handler));
    MOCK_METHOD6(unregister_subscriptionstate_handler,
                 void(service_t service_id,
                      instance_id_t instance_id,
                      event_group_t eventgroup_id,
                      major_version_t major,
                      minor_version_t minor,
                      event_t event_id));

    MOCK_METHOD6(register_message_handler,
                 void(service_t service_id,
                      instance_id_t instance_id,
                      major_version_t major,
                      minor_version_t minor,
                      method_t method_id,
                      const message_handler_t& message_handler));
    MOCK_METHOD5(unregister_message_handler,
                 void(service_t service_id,
                      instance_id_t instance_id,
                      major_version_t major,
                      minor_version_t minor,
                      method_t method_id));
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_IF_APL_H
