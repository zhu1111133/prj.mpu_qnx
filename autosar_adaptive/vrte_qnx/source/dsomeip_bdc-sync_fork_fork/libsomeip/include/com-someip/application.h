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
/**
 * \brief Abstract application class
 */
class application
{
public:
    /**
     * \brief Trivial virtual destructor
     */
    virtual ~application()
    {
    }
    // rule of five
    /**
     * \brief Deleted
     */
    application& operator=(const application&) = delete;
    /**
     * \brief Deleted
     */
    application& operator=(application&&) = delete;

    /**
     * \brief Pure virtual method, override before using, call after constructor
     */
    virtual bool init() = 0;
    /**
     * \brief Pure virtual method, override before using
     */
    virtual void start() = 0;
    /**
     * \brief Pure virtual method, override before using, call before destructor
     */
    virtual void stop() = 0;
    /**
     * \brief Pure virtual method, override before using
     * \param[in] message pointer of type someip::message
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    virtual void send_message(std::shared_ptr<message> message) = 0;

    /**
     * \brief Pure virtual method, override before using, sends an Offer Service
     * \param[in] service_id the service id of the offer
     * \param[in] instance_id the instance id of the offer
     * \param[in] major_version the major version of the offer
     * \param[in] minor_version the minor version of the offer
     */
    virtual void offer_service(service_id_t service_id,
                               instance_id_t instance_id,
                               major_version_t major_version,
                               minor_version_t minor_version)
        = 0;
    /**
     * \brief Pure virtual method, override before using, stops the Offer Service
     * \param[in] service_id the service id of the offer
     * \param[in] instance_id the instance id of the offer
     * \param[in] major_version the major version of the offer
     * \param[in] minor_version the minor version of the offer
     */
    virtual void stop_offer_service(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major_version,
                                    minor_version_t minor_version)
        = 0;
    /**
     * \brief Pure virtual method, override before using
     * \param[in] service_id the service id
     * \param[in] instance_id the instance id
     * \param[in] major_version the major version
     * \param[in] minor_version the minor version
     */
    virtual bool is_available(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major_version,
                              minor_version_t minor_version)
        = 0;
    /**
     * \brief Pure virtual method, override before using, checks the available instances
     * \param instances The instances to be checked for availability
     */
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    virtual void get_available_instances(
        std::shared_ptr<ara::core::Map<std::tuple<service_id_t, instance_id_t, major_version_t, minor_version_t>, bool>>
            instances)
        = 0;

    /**
     * \brief Pure virtual method, override before using, should handle availability registration
     * \param[in] service_id the service id
     * \param[in] instance_id the instance id
     * \param[in] handler availability handler
     * \param[in] major_version the major version
     * \param[in] minor_version the minor version
     * \param[in] any_flag
     */
    virtual void register_availability_handler(service_id_t service_id,
                                               instance_id_t instance_id,
                                               const availability_handler_t& handler,
                                               major_version_t major,
                                               minor_version_t minor,
                                               bool any_flag)
        = 0;
    /**
     * \brief Pure virtual method, override before using, should handle availability de-registration
     * \param[in] service_id the service id
     * \param[in] instance_id the instance id
     * \param[in] major_version the major version
     * \param[in] minor_version the minor version
     * \param[in] any_flag
     */
    virtual void unregister_availability_handler(service_id_t service_id,
                                                 instance_id_t instance_id,
                                                 major_version_t major,
                                                 minor_version_t minor,
                                                 bool any_flag)
        = 0;

    /**
     * \brief Pure virtual method, override before using, should be used to subscribe
     * \param[in] service_id the service id of the subscribe
     * \param[in] instance_id the instance id of the subscribe
     * \param[in] major_version the major version of the subscribe
     * \param[in] event_id the event id
     */
    virtual void subscribe(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major,
                           event_id_t event_id = ANY_EVENT)
        = 0;
    /**
     * \brief Pure virtual method, override before using, should be used to unsubscribe
     * \param[in] service_id the service id of the subscribe
     * \param[in] instance_id the instance id of the subscribe
     * \param[in] event_id the event id
     * \param[in] major the minor version of the subscribe
     */
    virtual void unsubscribe(service_id_t service_id,
                             instance_id_t instance_id,
                             event_id_t event_id,
                             major_version_t major)
        = 0;

    /**
     * \brief Pure virtual method, override before using, should handle subscription state registration
     * \param[in] service_id the service id of the subscribe
     * \param[in] instance_id the instance id of the subscribe
     * \param[in] major_version the major version of the subscribe
     * \param[in] event_id the event id
     * \param[in] handler
     */
    virtual void register_subscriptionstate_handler(service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major,
                                                    event_id_t event_id,
                                                    const sub_state_handler_t& handler)
        = 0;
    /**
     * \brief Pure virtual method, override before using, should handle subscription state de-registration
     * \param[in] service_id the service id of the subscribe
     * \param[in] instance_id the instance id of the subscribe
     * \param[in] major_version the major version of the subscribe
     * \param[in] event_id the event id
     */
    virtual void unregister_subscriptionstate_handler(service_id_t service_id,
                                                      instance_id_t instance_id,
                                                      major_version_t major,
                                                      event_id_t event_id)
        = 0;

    /**
     * \brief Pure virtual method, override before using, should handle message registration
     * \param[in] service_id the service id of the message
     * \param[in] instance_id the instance id of the message
     * \param[in] major_version the major version of the message
     * \param[in] minor_version the minor version of the message
     * \param[in] message_handler message handler
     */
    virtual void register_message_handler(service_id_t service_id,
                                          instance_id_t instance_id,
                                          major_version_t major,
                                          method_id_t method_id,
                                          const message_handler_t& message_handler)
        = 0;
    /**
     * \brief Pure virtual method, override before using, should handle message registration
     * \param[in] service_id the service id of the message
     * \param[in] instance_id the instance id of the message
     * \param[in] major_version the major version of the message
     * \param[in] method_id the method id of the message
     */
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
