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

#include "sd_runtime.h"

#include "local_gateway.h"
#include "log_manager.h"

namespace ara
{
namespace com
{
namespace someip
{

/**
 * \brief Constructor
 * \param[in] apl_name Application name
 */
sd_runtime::sd_runtime(const ara::core::String& apl_name) : m_sd_runtime(std::make_unique<sd_runtime_impl>(apl_name))
{
}

/**
 * \brief Destructor
 */
sd_runtime::~sd_runtime()
{
}

/**
 * \brief Initializes the service discovery manager
 * \return True if success, otherwise False
 */
bool sd_runtime::init() const
{
    return m_sd_runtime->init();
}

/**
 * \brief Starts service discovery
 */
void sd_runtime::start() const
{
    m_sd_runtime->start();
}

/**
 * \brief Stops service discovery
 */
void sd_runtime::stop() const
{
    m_sd_runtime->stop();
}

/**
 * \brief Starts the server state machine for the specified service
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] minor_version Minor version of the service
 */
void sd_runtime::offer_service(service_id_t service_id,
                               instance_id_t instance_id,
                               major_version_t major_version,
                               minor_version_t minor_version) const
{
    m_sd_runtime->offer_service(service_id, instance_id, major_version, minor_version);
}

/**
 * \brief Stops the server state machine for the specified service
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] minor_version Minor version of the service
 */
void sd_runtime::stop_offer_service(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major_version,
                                    minor_version_t minor_version) const
{
    m_sd_runtime->stop_offer_service(service_id, instance_id, major_version, minor_version);
}

/**
 * \brief Starts the client state machine for the specified service
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] minor_version Minor version of the service
 */
void sd_runtime::find_service(service_id_t service_id,
                              instance_id_t instance_id,
                              major_version_t major_version,
                              minor_version_t minor_version) const
{
    m_sd_runtime->find_service(service_id, instance_id, major_version, minor_version);
}

/**
 * \brief Stops the client state machine for the specified service
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] minor_version Minor version of the service
 */
void sd_runtime::stop_find_service(service_id_t service_id,
                                   instance_id_t instance_id,
                                   major_version_t major_version,
                                   minor_version_t minor_version) const
{
    m_sd_runtime->stop_find_service(service_id, instance_id, major_version, minor_version);
}

/**
 * \brief Subscribes the specified endpoint to the specified eventgroup
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] eventgroup_id Unique identifier of the Eventgroup
 * \param[in] endpoints Endpoints to subscribe
 */
void sd_runtime::subscribe(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major_version,
                           eventgroup_id_t eventgroup_id,
                           const ara::core::Map<protocol_type, endpoint_t>& endpoints) const
{
    m_sd_runtime->subscribe(service_id, instance_id, major_version, eventgroup_id, endpoints);
}

/**
 * \brief Unsubscribes the specified endpoint to the specified eventgroup
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] eventgroup_id Unique identifier of the Eventgroup
 * \param[in] endpoints Endpoints to subscribe
 */
void sd_runtime::unsubscribe(service_id_t service_id,
                             instance_id_t instance_id,
                             major_version_t major_version,
                             eventgroup_id_t eventgroup_id,
                             const ara::core::Map<protocol_type, endpoint_t>& endpoints) const
{
    m_sd_runtime->unsubscribe(service_id, instance_id, major_version, eventgroup_id, endpoints);
}

/**
 * \brief Registers the specified handler for availability state changes
 * \param[in] handler Handler to invoke when service state changes (available, unavailable, expired)
 */
void sd_runtime::register_availability_handler(const sd_availability_handler_t& handler) const
{
    m_sd_runtime->register_availability_handler(handler);
}

/**
 * \brief Registers the specified handler for client's subscription state changes
 * \param[in] handler Handler to invoke when subscription state changes (subscribed, unsubscribed, expired)
 */
void sd_runtime::register_subscription_handler(const sd_subscription_handler_t& handler) const
{
    m_sd_runtime->register_subscription_handler(handler);
}

/**
 * \brief Registers the specified handler for server's subscriber state changes
 * \param[in] handler Handler to invoke when subscriber state changes (subscribed, unsubscribed, expired)
 */
void sd_runtime::register_subscriber_handler(const sd_subscriber_handler_t& handler) const
{
    m_sd_runtime->register_subscriber_handler(handler);
}

/**
 * \brief Registers the specified handler for checking TCP connection status
 * \param[in] handler Handler to invoke to check TCP connection status
 */
void sd_runtime::register_tcp_state_handler(const sd_tcp_state_handler_t& handler) const
{
    m_sd_runtime->register_tcp_state_handler(handler);
}

//******************************************************************************
// Interface Implementation
//******************************************************************************

/**
 * \brief Constructor
 * \param[in] apl_name Application name
 */
sd_runtime::sd_runtime_impl::sd_runtime_impl(const ara::core::String& apl_name)
    : m_local_gw(std::make_shared<local_gateway>(apl_name))
{
}

/**
 * \brief Destructor
 */
sd_runtime::sd_runtime_impl::~sd_runtime_impl()
{
}

/**
 * \brief Initializes the service discovery manager
 * \return True if success, otherwise False
 */
bool sd_runtime::sd_runtime_impl::init() const
{
    bool initialized = false;

    // Initialize local_gateway
    if (m_local_gw)
    {
        initialized = m_local_gw->init();
    }

    return initialized;
}

/**
 * \brief Starts service discovery
 */
void sd_runtime::sd_runtime_impl::start() const
{
    if (m_local_gw)
    {
        m_local_gw->start();
    }
}

/**
 * \brief Stops service discovery
 */
void sd_runtime::sd_runtime_impl::stop() const
{
    if (m_local_gw)
    {
        m_local_gw->stop();
    }
}

/**
 * \brief Starts the server state machine for the specified service
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] minor_version Minor version of the service
 */
void sd_runtime::sd_runtime_impl::offer_service(service_id_t service_id,
                                                instance_id_t instance_id,
                                                major_version_t major_version,
                                                minor_version_t minor_version) const
{
    if (m_local_gw)
    {
        m_local_gw->offer_service(service_id, instance_id, major_version, minor_version);
    }
}

/**
 * \brief Stops the server state machine for the specified service
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] minor_version Minor version of the service
 */
void sd_runtime::sd_runtime_impl::stop_offer_service(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major_version,
                                                     minor_version_t minor_version) const
{
    if (m_local_gw)
    {
        m_local_gw->stop_offer_service(service_id, instance_id, major_version, minor_version);
    }
}

/**
 * \brief Starts the client state machine for the specified service
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] minor_version Minor version of the service
 */
void sd_runtime::sd_runtime_impl::find_service(service_id_t service_id,
                                               instance_id_t instance_id,
                                               major_version_t major_version,
                                               minor_version_t minor_version) const
{
    if (m_local_gw)
    {
        m_local_gw->find_service(service_id, instance_id, major_version, minor_version);
    }
}

/**
 * \brief Stops the client state machine for the specified service
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] minor_version Minor version of the service
 */
void sd_runtime::sd_runtime_impl::stop_find_service(service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major_version,
                                                    minor_version_t minor_version) const
{
    if (m_local_gw)
    {
        m_local_gw->stop_find_service(service_id, instance_id, major_version, minor_version);
    }
}

/**
 * \brief Subscribes the specified endpoint to the specified eventgroup
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] eventgroup_id Unique identifier of the Eventgroup
 * \param[in] endpoints Endpoints to subscribe
 */
void sd_runtime::sd_runtime_impl::subscribe(service_id_t service_id,
                                            instance_id_t instance_id,
                                            major_version_t major_version,
                                            eventgroup_id_t eventgroup_id,
                                            const ara::core::Map<protocol_type, endpoint_t>& endpoints) const
{
    if (m_local_gw)
    {
        m_local_gw->subscribe(service_id, instance_id, major_version, eventgroup_id, endpoints);
    }
}

/**
 * \brief Unsubscribes the specified endpoint to the specified eventgroup
 * \param[in] service_id Unique identifier of the service
 * \param[in] instance_id Unique identifier of the service instance
 * \param[in] major_version Major version of the service
 * \param[in] eventgroup_id Unique identifier of the Eventgroup
 * \param[in] endpoints Endpoints to subscribe
 */
void sd_runtime::sd_runtime_impl::unsubscribe(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major_version,
                                              eventgroup_id_t eventgroup_id,
                                              const ara::core::Map<protocol_type, endpoint_t>& endpoints) const
{
    if (m_local_gw)
    {
        m_local_gw->unsubscribe(service_id, instance_id, major_version, eventgroup_id, endpoints);
    }
}

/**
 * \brief Registers the specified handler for availability state changes
 * \param[in] handler Handler to invoke when service state changes (available, unavailable, expired)
 */
void sd_runtime::sd_runtime_impl::register_availability_handler(const sd_availability_handler_t& handler) const
{
    if (m_local_gw)
    {
        m_local_gw->register_availability_handler(handler);
    }
}

/**
 * \brief Registers the specified handler for client's subscription state changes
 * \param[in] handler Handler to invoke when subscription state changes (subscribed, unsubscribed, expired)
 */
void sd_runtime::sd_runtime_impl::register_subscription_handler(const sd_subscription_handler_t& handler) const
{
    if (m_local_gw)
    {
        m_local_gw->register_subscription_handler(handler);
    }
}

/**
 * \brief Registers the specified handler for server's subscriber state changes
 * \param[in] handler Handler to invoke when subscriber state changes (subscribed, unsubscribed, expired)
 */
void sd_runtime::sd_runtime_impl::register_subscriber_handler(const sd_subscriber_handler_t& handler) const
{
    if (m_local_gw)
    {
        m_local_gw->register_subscriber_handler(handler);
    }
}

/**
 * \brief Registers the specified handler for checking TCP connection status
 * \param[in] handler Handler to invoke to check TCP connection status
 */
void sd_runtime::sd_runtime_impl::register_tcp_state_handler(const sd_tcp_state_handler_t& handler) const
{
    if (m_local_gw)
    {
        m_local_gw->register_tcp_state_handler(handler);
    }
}

} // namespace someip
} // namespace com
} // namespace ara
