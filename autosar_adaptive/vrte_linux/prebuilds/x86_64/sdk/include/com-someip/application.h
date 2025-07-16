//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#ifndef SOMEIP_IF_APL_H
#define SOMEIP_IF_APL_H

#include "constants.h"
#include "handler_types.h"
#include "message.h"
#include "primitive_types.h"

#include <ara/core/map.h>
#include <memory>
#include <tuple>

namespace ara
{
namespace com
{
namespace someip
{
class application
{
public:
    virtual ~application()
    {
    }
    // rule of five
    application& operator=(const application&) = delete;
    application& operator=(application&&)      = delete;

    virtual bool init()  = 0;
    virtual void start() = 0;
    virtual void stop()  = 0;
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    virtual void send_message(std::shared_ptr<message> message) = 0;

    virtual void offer_service(service_id_t service_id,
                               instance_id_t instance_id,
                               major_version_t major_version,
                               minor_version_t minor_version)
        = 0;
    virtual void stop_offer_service(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major_version,
                                    minor_version_t minor_version)
        = 0;
    virtual bool is_available(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major_version,
                              minor_version_t minor_version)
        = 0;
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    virtual void get_available_instances(
        std::shared_ptr<ara::core::Map<std::tuple<service_id_t, instance_id_t, major_version_t, minor_version_t>, bool>>
            instances)
        = 0;

    virtual void register_availability_handler(service_id_t service_id,
                                               instance_id_t instance_id,
                                               const availability_handler_t& handler,
                                               major_version_t major,
                                               minor_version_t minor,
                                               bool any_flag)
        = 0;
    virtual void unregister_availability_handler(service_id_t service_id,
                                                 instance_id_t instance_id,
                                                 major_version_t major,
                                                 minor_version_t minor,
                                                 bool any_flag)
        = 0;

    virtual void subscribe(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major,
                           event_id_t event_id = ANY_EVENT)
        = 0;
    virtual void unsubscribe(service_id_t service_id,
                             instance_id_t instance_id,
                             event_id_t event_id,
                             major_version_t major)
        = 0;

    virtual void register_subscriptionstate_handler(service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major,
                                                    event_id_t event_id,
                                                    const sub_state_handler_t& handler)
        = 0;
    virtual void unregister_subscriptionstate_handler(service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major,
                                                      event_id_t event_id)
        = 0;

    virtual void register_message_handler(service_id_t service_id,
                                          instance_id_t instance_id,
                                          major_version_t major,
                                          method_id_t method_id,
                                          const message_handler_t& message_handler)
        = 0;
    virtual void unregister_message_handler(service_id_t service_id,
                                            instance_id_t instance_id,
                                            major_version_t major,
                                            method_id_t method_id)
        = 0;

protected:
    application()                   = default;
    application(const application&) = default;
    application(application&&)      = default;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_IF_APL_H
