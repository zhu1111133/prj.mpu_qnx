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

#include "someip_map_handler.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Adds the availability handler in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] any_flag Flag indicated whether minor version of FindService is minor version or ANY
 * \param[in] handler function to be called when service is available
 */
void someip_map_handler::add_availability_handler(service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major,
                                                  minor_version_t minor,
                                                  bool any_flag,
                                                  const availability_handler_t& handler)
{
    LOG_TRACE("START")

    availability_handler_key_t key        = {service_id, instance_id, major};
    availability_handler_minor_key_t key2 = {minor, any_flag};
    {
        std::lock_guard<std::mutex> lock(m_availability_mutex);
        m_availability_handlers[key][key2] = handler;
    }
    LOG_DEBUG("added availability handler { service:"
              << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
              << "minor:" << HEX_FORMAT(minor) << "any_flag:" << HEX_FORMAT(static_cast<uint8_t>(any_flag)) << "}")
    LOG_TRACE("END")
}

/**
 * \brief Deletes the availability handler in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] any_flag Flag indicated whether minor version of FindService is minor version or ANY
 */
void someip_map_handler::del_availability_handler(service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major,
                                                  minor_version_t minor,
                                                  bool any_flag)
{
    LOG_TRACE("START")
    bool is_deleted = false;
    {
        std::lock_guard<std::mutex> lock(m_availability_mutex);

        if (!m_availability_handlers.empty())
        {
            availability_handler_key_t key{service_id, instance_id, major};
            auto handler_itr = m_availability_handlers.find(key);
            if (m_availability_handlers.end() != handler_itr)
            {
                auto minor_itr = handler_itr->second.find(availability_handler_minor_key_t{minor, any_flag});
                if (handler_itr->second.end() != minor_itr)
                {
                    // delete handler : specific
                    static_cast<void>(m_availability_handlers[key].erase(minor_itr));
                    is_deleted = true;
                }
            }
        }
    }
    if (is_deleted)
    {
        LOG_DEBUG("deleted availability handler { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "minor:" << HEX_FORMAT(minor) << "any_flag:" << HEX_FORMAT(static_cast<uint8_t>(any_flag)) << "}")
    }
    else
    {
        LOG_DEBUG("could not delete availability handler { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "minor:" << HEX_FORMAT(minor) << "any_flag:" << HEX_FORMAT(static_cast<uint8_t>(any_flag)) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Gets the availability handler in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \return availability handler
 */
ara::core::Vector<availability_handler_t> someip_map_handler::get_availability_handler(service_id_t service_id,
                                                                                       instance_id_t instance_id,
                                                                                       major_version_t major,
                                                                                       minor_version_t minor)
{
    LOG_TRACE("START")
    ara::core::Vector<availability_handler_t> handler;

    {
        std::lock_guard<std::mutex> lock(m_availability_mutex);

        if (!m_availability_handlers.empty())
        {
            for (auto itr = m_availability_handlers.begin(); itr != m_availability_handlers.end(); ++itr)
            {
                if ((itr->first.service == service_id)
                    && ((itr->first.instance == instance_id) || (itr->first.instance == ANY_INSTANCE)
                        || (instance_id == ANY_INSTANCE))
                    && ((itr->first.major == major) || (itr->first.major == ANY_MAJOR) || (major == ANY_MAJOR)))
                {
                    for (auto itr_minor = itr->second.begin(); itr_minor != itr->second.end(); ++itr_minor)
                    {
                        if ((itr_minor->first.minor == minor) || (itr_minor->first.minor == ANY_MINOR)
                            || (minor == ANY_MINOR) || (itr_minor->first.any_flag == true))
                        {
                            handler.push_back(itr_minor->second);
                        }
                    }
                }
            }
        }
    }

    if (!handler.empty())
    {
        LOG_DEBUG("retrieved availability handler { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "minor:" << HEX_FORMAT(minor) << "}")
    }
    else
    {
        LOG_DEBUG("could not retrieve availability handler { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "minor:" << HEX_FORMAT(minor) << "}")
    }

    LOG_TRACE("END")
    return handler;
}

/**
 * \brief
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] event Event ID  of the service or service instance
 * \param[in] handler function to be called when subscriptionstate is available
 */
void someip_map_handler::add_subscriptionstate_handler(service_id_t service_id,
                                                       instance_id_t instance_id,
                                                       major_version_t major,
                                                       eventgroup_id_t eventgroup_id,
                                                       event_id_t event,
                                                       const sub_state_handler_t& handler)
{
    LOG_TRACE("START")
    subscription_handler_key_t key = {service_id, instance_id, major, eventgroup_id, event};
    {
        std::lock_guard<std::mutex> lock(m_subscription_mutex);
        m_subscription_handlers[key] = handler;
    }
    LOG_DEBUG("added subscription state handler { service:"
              << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
              << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "event:" << HEX_FORMAT(event) << "}")
    LOG_TRACE("END")
}

/**
 * \brief Deletes the subscription state handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] event Event ID  of the service or service instance
 */
void someip_map_handler::del_subscriptionstate_handler(service_id_t service_id,
                                                       instance_id_t instance_id,
                                                       major_version_t major,
                                                       eventgroup_id_t eventgroup_id,
                                                       event_id_t event)
{
    LOG_TRACE("START")
    bool is_deleted = false;
    {
        std::lock_guard<std::mutex> lock(m_subscription_mutex);

        if (!m_subscription_handlers.empty())
        {
            auto service_itr = m_subscription_handlers.find(
                subscription_handler_key_t{service_id, instance_id, major, eventgroup_id, event});
            if (m_subscription_handlers.end() != service_itr)
            {
                static_cast<void>(m_subscription_handlers.erase(service_itr));
                is_deleted = true;
            }
        }
    }
    if (is_deleted)
    {
        LOG_DEBUG("deleted subscription state handler { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "event:" << HEX_FORMAT(event) << "}")
    }
    else
    {
        LOG_DEBUG("could not delete subscription state handler { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "event:" << HEX_FORMAT(event) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Gets the subscription state handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] event Event ID  of the service or service instance
 * \return subscription state handler
 */
sub_state_handler_t someip_map_handler::get_subscriptionstate_handler(service_id_t service_id,
                                                                      instance_id_t instance_id,
                                                                      major_version_t major,
                                                                      eventgroup_id_t eventgroup_id,
                                                                      event_id_t event)
{
    sub_state_handler_t handler = nullptr;
    {
        std::lock_guard<std::mutex> lock(m_subscription_mutex);

        if (!m_subscription_handlers.empty())
        {
            auto service_itr = m_subscription_handlers.find(
                subscription_handler_key_t{service_id, instance_id, major, eventgroup_id, event});
            if (m_subscription_handlers.end() != service_itr)
            {
                handler = service_itr->second;
            }
        }
    }

    return handler;
}

/**
 * \brief Adds the message handler in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] method_id Method ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] handler function to be called when message with the same method ID is received
 */
void someip_map_handler::add_message_handler(service_id_t service_id,
                                             instance_id_t instance_id,
                                             method_id_t method_id,
                                             major_version_t major,
                                             const message_handler_t& handler)
{
    LOG_TRACE("START")

    if (ANY_METHOD >= method_id)
    {
        method_handler_key_t method_key = {service_id, instance_id, method_id, major};
        add_method_handler(method_key, handler);
    }
    else
    {
        event_handler_key_t event_key = {service_id, instance_id, method_id, major};
        add_event_handler(event_key, handler);
    }

    LOG_TRACE("END")
}

/**
 * \brief Deletes the message handler in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] method_id Method ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 */
void someip_map_handler::del_message_handler(service_id_t service_id,
                                             instance_id_t instance_id,
                                             method_id_t method_id,
                                             major_version_t major)
{
    LOG_TRACE("START")

    if (ANY_METHOD >= method_id)
    {
        method_handler_key_t method_key = {service_id, instance_id, method_id, major};
        del_method_handler(method_key);
    }
    else
    {
        event_handler_key_t event_key = {service_id, instance_id, method_id, major};
        del_event_handler(event_key);
    }

    LOG_TRACE("END")
}

/**
 * \brief Gets the message handler in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] method_id Method ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] serializer Serializer to be used (e.g. SOME/IP or signal-based)
 * \return message handler
 */
std::pair<message_handler_t, bool> someip_map_handler::get_message_handler(service_id_t service_id,
                                                                           instance_id_t instance_id,
                                                                           method_id_t method_id,
                                                                           major_version_t major,
                                                                           e_serializer serializer)
{
    LOG_TRACE("START")
    std::pair<message_handler_t, bool> handler = std::make_pair(nullptr, false);

    if (ANY_METHOD >= method_id)
    {
        method_handler_key_t method_key = {service_id, instance_id, method_id, major};
        handler                         = get_method_handler(method_key);
    }
    else
    {
        event_handler_key_t event_key = {service_id, instance_id, method_id, major};
        handler                       = get_event_handler(event_key, serializer);
    }

    LOG_TRACE("END")
    return handler;
}

/**
 * \brief Sets the availability of the message handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] method_id Method ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] serializer Serializer to be used (e.g. SOME/IP or signal-based)
 * \param[in] is_available Determines if handler is available or not
 */
void someip_map_handler::set_available_handler(service_id_t service_id,
                                               instance_id_t instance_id,
                                               method_id_t method_id,
                                               major_version_t major,
                                               e_serializer serializer,
                                               bool is_available)
{
    LOG_TRACE("START")

    if (ANY_METHOD >= method_id)
    {
        method_handler_key_t method_key = {service_id, instance_id, method_id, major};
        set_available_method_handler(method_key, is_available);
    }
    else
    {
        event_handler_key_t event_key = {service_id, instance_id, method_id, major};
        set_available_event_handler(event_key, serializer, is_available);
    }

    LOG_TRACE("END")
}

/**
 * \brief Adds the method handler in the map
 * \param[in] method_key Key to access method handlers in method_handler_key_t format
 * \param[in] handler function to be called when message with the same method ID is received
 */
void someip_map_handler::add_method_handler(method_handler_key_t method_key, const message_handler_t& handler)
{
    LOG_TRACE("START")
    if (m_method_handlers.find(method_key) == m_method_handlers.end())
    {
        {
            std::lock_guard<std::mutex> lock(m_method_mutex);
            static_cast<void>(m_method_handlers.emplace(method_key, std::make_pair(handler, true)));
        }
        LOG_DEBUG("added method handler { service:"
                  << HEX_FORMAT(method_key.service) << "instance:" << HEX_FORMAT(method_key.instance)
                  << "method:" << HEX_FORMAT(method_key.method) << "major:" << HEX_FORMAT(method_key.major) << "}")
    }
    else
    {
        LOG_DEBUG("could not add method handler : handler already exists { service:"
                  << HEX_FORMAT(method_key.service) << "instance:" << HEX_FORMAT(method_key.instance)
                  << "method:" << HEX_FORMAT(method_key.method) << "major:" << HEX_FORMAT(method_key.major) << "}")
    }
    LOG_TRACE("END")
}

/**
 * \brief Deletes the method handler in the map
 * \param[in] method_key Key to access method handlers in method_handler_key_t format
 */
void someip_map_handler::del_method_handler(method_handler_key_t method_key)
{
    LOG_TRACE("START")
    bool is_deleted = false;
    {
        std::lock_guard<std::mutex> lock(m_method_mutex);

        if (!m_method_handlers.empty())
        {
            auto handler_itr = m_method_handlers.find(method_key);
            if (m_method_handlers.end() != handler_itr)
            {
                static_cast<void>(m_method_handlers.erase(handler_itr));
                is_deleted = true;
            }
        }
    }
    if (is_deleted)
    {
        LOG_DEBUG("deleted method handler { service:"
                  << HEX_FORMAT(method_key.service) << "instance:" << HEX_FORMAT(method_key.instance)
                  << "method:" << HEX_FORMAT(method_key.method) << "major:" << HEX_FORMAT(method_key.major) << "}")
    }
    else
    {
        LOG_DEBUG("could not delete method handler { service:"
                  << HEX_FORMAT(method_key.service) << "instance:" << HEX_FORMAT(method_key.instance)
                  << "method:" << HEX_FORMAT(method_key.method) << "major:" << HEX_FORMAT(method_key.major) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Gets the method handler in the map
 * \param[in] method_key Key to access method handlers in method_handler_key_t format
 * \return method handler
 */
std::pair<message_handler_t, bool> someip_map_handler::get_method_handler(method_handler_key_t method_key)
{
    LOG_TRACE("START")
    std::pair<message_handler_t, bool> handler = std::make_pair(nullptr, false);
    // Set handler_key initial values
    method_handler_key_t handler_key{0U, 0U, 0U, 0U};
    {
        std::lock_guard<std::mutex> lock(m_method_mutex);
        if (!m_method_handlers.empty())
        {
            for (auto& handler_itr : m_method_handlers)
            {
                if ((handler_itr.first.service == method_key.service)
                    && (handler_itr.first.instance == method_key.instance))
                {
                    if ((handler_itr.first.method == method_key.method) || (handler_itr.first.method == ANY_METHOD))
                    {
                        if ((handler_itr.first.major == method_key.major) || (handler_itr.first.major == ANY_MAJOR))
                        {
                            handler_key                      = {handler_itr.first.service,
                                                                handler_itr.first.instance,
                                                                handler_itr.first.method,
                                                                handler_itr.first.major};
                            handler                          = handler_itr.second;
                            auto method_unavailable_list_itr = std::find(m_any_method_unavailable_list.begin(),
                                                                         m_any_method_unavailable_list.end(),
                                                                         method_key);
                            if (method_unavailable_list_itr != m_any_method_unavailable_list.end())
                            {
                                handler.second = false;
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
    if (nullptr != handler.first)
    {
        LOG_DEBUG("retrieved method handler { service:"
                  << HEX_FORMAT(handler_key.service) << "instance:" << HEX_FORMAT(handler_key.instance)
                  << "method:" << HEX_FORMAT(handler_key.method) << "major:" << HEX_FORMAT(handler_key.major) << "}")
    }
    else
    {
        LOG_DEBUG("could not retrieve method handler for this message { service:"
                  << HEX_FORMAT(method_key.service) << "instance:" << HEX_FORMAT(method_key.instance)
                  << "method:" << HEX_FORMAT(method_key.method) << "major:" << HEX_FORMAT(method_key.major) << "}")
    }

    LOG_TRACE("END")
    return handler;
}

/**
 * \brief Sets the availability of the method handler
 * \param[in] method_key Key to access method handlers in method_handler_key_t format
 * \param[in] is_available Determines if handler is available for use or not
 */
void someip_map_handler::set_available_method_handler(method_handler_key_t method_key, bool is_available)
{
    LOG_TRACE("START")
    {
        std::lock_guard<std::mutex> lock(m_method_mutex);

        auto itr = m_method_handlers.find(method_key);
        if (itr != m_method_handlers.end())
        {
            itr->second.second = is_available;
        }
        else
        {
            auto any_method = has_any_method_handler(method_key);
            if (any_method.second)
            {
                auto method_unavailable_list_itr = std::find(m_any_method_unavailable_list.begin(),
                                                             m_any_method_unavailable_list.end(),
                                                             method_key);
                if (method_unavailable_list_itr == m_any_method_unavailable_list.end())
                {
                    if (!is_available)
                    {
                        m_any_method_unavailable_list.emplace_back(method_key);
                    }
                }
                else
                {
                    if (is_available)
                    {
                        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                        static_cast<void>(m_any_method_unavailable_list.erase(method_unavailable_list_itr));
                    }
                }
            }
        }
    }
    LOG_TRACE("END")
}

/**
 * \brief Adds the event handler in the map
 * \param[in] event_key Key to access event handlers in event_handler_key_t format
 * \param[in] handler function to be called when message with the same event ID is received
 */
void someip_map_handler::add_event_handler(event_handler_key_t event_key, const message_handler_t& handler)
{
    LOG_TRACE("START")
    if (m_event_handlers.find(event_key) == m_event_handlers.end())
    {
        {
            std::lock_guard<std::mutex> lock(m_event_mutex);
            static_cast<void>(m_event_handlers.emplace(event_key, std::make_pair(handler, true)));
        }
        LOG_DEBUG("added event handler { service:"
                  << HEX_FORMAT(event_key.service) << "instance:" << HEX_FORMAT(event_key.instance)
                  << "event:" << HEX_FORMAT(event_key.event) << "major:" << HEX_FORMAT(event_key.major) << "}")
    }
    else
    {
        LOG_DEBUG("could not add event handler : handler already exists { service:"
                  << HEX_FORMAT(event_key.service) << "instance:" << HEX_FORMAT(event_key.instance)
                  << "event:" << HEX_FORMAT(event_key.event) << "major:" << HEX_FORMAT(event_key.major) << "}")
    }
    LOG_TRACE("END")
}

/**
 * \brief Deletes the event handler in the map
 * \param[in] event_key Key to access event handlers in event_handler_key_t format
 */
void someip_map_handler::del_event_handler(event_handler_key_t event_key)
{
    LOG_TRACE("START")
    bool is_deleted = false;
    {
        std::lock_guard<std::mutex> lock(m_event_mutex);

        if (!m_event_handlers.empty())
        {
            auto handler_itr = m_event_handlers.find(event_key);
            if (m_event_handlers.end() != handler_itr)
            {
                static_cast<void>(m_event_handlers.erase(handler_itr));
                is_deleted = true;
            }
        }
    }
    if (is_deleted)
    {
        LOG_DEBUG("deleted event handler { service:"
                  << HEX_FORMAT(event_key.service) << "instance:" << HEX_FORMAT(event_key.instance)
                  << "event:" << HEX_FORMAT(event_key.event) << "major:" << HEX_FORMAT(event_key.major) << "}")
    }
    else
    {
        LOG_DEBUG("could not delete event handler { service:"
                  << HEX_FORMAT(event_key.service) << "instance:" << HEX_FORMAT(event_key.instance)
                  << "event:" << HEX_FORMAT(event_key.event) << "major:" << HEX_FORMAT(event_key.major) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Gets the event handler in the map
 * \param[in] event_key Key to access event handlers in event_handler_key_t format
 * \param[in] serializer Serializer to be used (e.g. SOME/IP or signal-based)
 * \return event handler
 */
std::pair<message_handler_t, bool> someip_map_handler::get_event_handler(event_handler_key_t event_key,
                                                                         e_serializer serializer)
{
    std::pair<message_handler_t, bool> handler = std::make_pair(nullptr, false);
    // Set handler_key initial values
    event_handler_key_t handler_key{0U, 0U, 0U, 0U};
    {
        std::lock_guard<std::mutex> lock(m_event_mutex);
        if (!m_event_handlers.empty())
        {
            for (auto& handler_itr : m_event_handlers)
            {
                if ((handler_itr.first.service == event_key.service)
                    && (handler_itr.first.instance == event_key.instance))
                {
                    if ((handler_itr.first.event == event_key.event) || (handler_itr.first.event == ANY_EVENT))
                    {
                        if ((serializer == e_serializer::E_SIGNALBASED)
                            || ((handler_itr.first.major == event_key.major) || (handler_itr.first.major == ANY_MAJOR)))
                        {
                            handler_key                     = {handler_itr.first.service,
                                                               handler_itr.first.instance,
                                                               handler_itr.first.event,
                                                               handler_itr.first.major};
                            handler                         = handler_itr.second;
                            auto event_unavailable_list_itr = std::find(m_any_event_unavailable_list.begin(),
                                                                        m_any_event_unavailable_list.end(),
                                                                        event_key);
                            if (event_unavailable_list_itr != m_any_event_unavailable_list.end())
                            {
                                handler.second = false;
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
    if (nullptr != handler.first)
    {
        LOG_DEBUG("retrieved event handler { service:"
                  << HEX_FORMAT(handler_key.service) << "instance:" << HEX_FORMAT(handler_key.instance)
                  << "event:" << HEX_FORMAT(handler_key.event) << "major:" << HEX_FORMAT(handler_key.major) << "}")
    }
    else
    {
        LOG_DEBUG("could not retrieve event handler for this message { service:"
                  << HEX_FORMAT(event_key.service) << "instance:" << HEX_FORMAT(event_key.instance)
                  << "event:" << HEX_FORMAT(event_key.event) << "major:" << HEX_FORMAT(event_key.major) << "}")
    }

    return handler;
}

/**
 * \brief Sets the availability of the event handler
 * \param[in] event_key Key to access event handlers in event_handler_key_t format
 * \param[in] serializer Serializer to be used (e.g. SOME/IP or signal-based)
 * \param[in] is_available Determines if handler is available for use or not
 */
void someip_map_handler::set_available_event_handler(event_handler_key_t event_key,
                                                     e_serializer serializer,
                                                     bool is_available){
    LOG_TRACE("START"){std::lock_guard<std::mutex> lock(m_event_mutex);

auto itr = m_event_handlers.find(event_key);
if (itr != m_event_handlers.end())
{
    itr->second.second = is_available;
}
else
{
    auto any_event = has_any_event_handler(event_key, serializer);
    if (any_event.second)
    {
        auto event_unavailable_list_itr = std::find(m_any_event_unavailable_list.begin(),
                                                    m_any_event_unavailable_list.end(),
                                                    event_key);
        if (event_unavailable_list_itr == m_any_event_unavailable_list.end())
        {
            if (!is_available)
            {
                m_any_event_unavailable_list.emplace_back(event_key);
            }
        }
        else
        {
            if (is_available)
            {
                /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                static_cast<void>(m_any_event_unavailable_list.erase(event_unavailable_list_itr));
            }
        }
    }
}
} // namespace someip
LOG_TRACE("END")
} // namespace com

/**
 * \brief Checks if m_method_handlers contains ANY
 * \param[in] method_key Key to access method handlers in method_handler_key_t format
 * \return method handler key
 */
std::pair<method_handler_key_t, bool> someip_map_handler::has_any_method_handler(method_handler_key_t method_key)
{
    method_handler_key_t handler_key;
    std::pair<method_handler_key_t, bool> any_method = std::make_pair(handler_key, false);
    {
        if (!m_method_handlers.empty())
        {
            for (auto& handler_itr : m_method_handlers)
            {
                if ((handler_itr.first.service == method_key.service)
                    && (handler_itr.first.instance == method_key.instance))
                {
                    if ((handler_itr.first.method == method_key.method) || (handler_itr.first.method == ANY_METHOD))
                    {
                        if ((handler_itr.first.major == method_key.major) || (handler_itr.first.major == ANY_MAJOR))
                        {
                            any_method = std::make_pair(handler_itr.first, true);
                            break;
                        }
                    }
                }
            }
        }
    }
    return any_method;
}

/**
 * \brief Checks if m_event_handlers contain ANY
 * \param[in] event_key Key to access event handlers in event_handler_key_t format
 * \param[in] serializer Serializer to be used (e.g. SOME/IP or signal-based)
 * \return event handler key
 */
std::pair<event_handler_key_t, bool> someip_map_handler::has_any_event_handler(event_handler_key_t event_key,
                                                                               e_serializer serializer)
{
    event_handler_key_t handler_key;
    std::pair<event_handler_key_t, bool> any_event = std::make_pair(handler_key, false);
    {
        if (!m_event_handlers.empty())
        {
            for (auto& handler_itr : m_event_handlers)
            {
                if ((handler_itr.first.service == event_key.service)
                    && (handler_itr.first.instance == event_key.instance))
                {
                    if ((handler_itr.first.event == event_key.event) || (handler_itr.first.event == ANY_EVENT))
                    {
                        if ((serializer == e_serializer::E_SIGNALBASED)
                            || ((handler_itr.first.major == event_key.major) || (handler_itr.first.major == ANY_MAJOR)))
                        {
                            any_event = std::make_pair(handler_itr.first, true);
                            break;
                        }
                    }
                }
            }
        }
    }
    return any_event;
}

/**
 * \brief Adds subscribe info in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] endpoints Rx endpoints
 * \param[in] request_flag True if request, otherwise False
 */
void someip_map_handler::add_rx_subscribe(service_id_t service_id,
                                          instance_id_t instance_id,
                                          eventgroup_id_t eventgroup_id,
                                          major_version_t major,
                                          const event_endpoint_s& endpoints,
                                          bool request_flag)
{
    LOG_TRACE("START")
    rx_eventgroup_entry_key_t key = {service_id, instance_id, major, eventgroup_id, endpoints};
    {
        std::lock_guard<std::mutex> lock(m_rx_subscribe_someip_map_mutex);
        auto itr = m_rx_subscribe_someip_map.find(key);
        if (m_rx_subscribe_someip_map.end() == itr)
        { // eventgroup key not yet in the list
            m_rx_subscribe_someip_map[key] = request_flag;
            LOG_DEBUG("added Rx Subscribe { service:"
                      << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "major:" << HEX_FORMAT(major)
                      << "tcp addr:" << endpoints.tcp.first << "tcp port:" << endpoints.tcp.second
                      << "udp addr:" << endpoints.udp.first << "udp port:" << endpoints.udp.second << "multicast addr:"
                      << endpoints.multicast.first << "multicast port:" << endpoints.multicast.second
                      << "map size:" << m_rx_subscribe_someip_map.size() << "}")
        }
        else
        { // eventgroup already in the list. update request_flag
            m_rx_subscribe_someip_map[key] = request_flag;
        }
    }
    LOG_TRACE("END")
}

/**
 * \brief Gets the subscribe endpoints from the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \return List of endpoints
 */
rx_eventgroup_endpoints_t someip_map_handler::get_rx_subscribe_endpoints(service_id_t service_id,
                                                                         instance_id_t instance_id,
                                                                         major_version_t major,
                                                                         eventgroup_id_t eventgroup_id)
{
    rx_eventgroup_endpoints_t endpoint_list;
    std::lock_guard<std::mutex> lock(m_rx_subscribe_someip_map_mutex);
    for (auto const& rx_subscribe : m_rx_subscribe_someip_map)
    {
        bool is_found = ((service_id == rx_subscribe.first.service) && (instance_id == rx_subscribe.first.instance)
                         && (major == rx_subscribe.first.major) && (eventgroup_id == rx_subscribe.first.eventgroup));
        if (is_found)
        {
            endpoint_list.emplace_back(rx_subscribe.first.endpoints);
            LOG_DEBUG("retrieved Rx Subscribe { service:" << HEX_FORMAT(service_id) << "instance:"
                                                          << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                                                          << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "}")
        }
    }
    return endpoint_list;
}

/**
 * \brief Deletes subscribe info in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 */
void someip_map_handler::del_rx_subscribers(service_id_t service_id, instance_id_t instance_id, major_version_t major)
{
    LOG_TRACE("START")
    ara::core::Vector<rx_eventgroup_entry_key_t> subscriber_key_list;
    {
        std::lock_guard<std::mutex> lock(m_rx_subscribe_someip_map_mutex);
        for (auto& subscriber : m_rx_subscribe_someip_map)
        {
            if ((subscriber.first.service == service_id) && (subscriber.first.instance == instance_id)
                && (subscriber.first.major == major))
            {
                static_cast<void>(subscriber_key_list.emplace(subscriber_key_list.cend(), subscriber.first));
            }
        }

        for (auto& key : subscriber_key_list)
        {
            auto itr = m_rx_subscribe_someip_map.find(key);
            if (m_rx_subscribe_someip_map.end() != itr)
            {
                static_cast<void>(m_rx_subscribe_someip_map.erase(itr));
            }
        }
    }

    LOG_DEBUG("deleted Rx Subscribe { service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                                                << "major:" << HEX_FORMAT(major)
                                                << "map size:" << m_rx_subscribe_someip_map.size() << "}")
    LOG_TRACE("END")
}

/**
 * \brief Deletes subscribe info in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] endpoints Event endpoints
 */
void someip_map_handler::del_rx_subscribe(service_id_t service_id,
                                          instance_id_t instance_id,
                                          eventgroup_id_t eventgroup_id,
                                          major_version_t major,
                                          const event_endpoint_s& endpoints)
{
    LOG_TRACE("START")
    rx_eventgroup_entry_key_t key = {service_id, instance_id, major, eventgroup_id, endpoints};
    {
        std::lock_guard<std::mutex> lock(m_rx_subscribe_someip_map_mutex);
        auto itr = m_rx_subscribe_someip_map.find(key);

        if (m_rx_subscribe_someip_map.end() != itr)
        {
            LOG_DEBUG("deleted Rx Subscribe { service:"
                      << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id)
                      << "tcp addr:" << endpoints.tcp.first << "tcp port:" << endpoints.tcp.second
                      << "udp addr:" << endpoints.udp.first << "udp port:" << endpoints.udp.second
                      << "map size:" << m_rx_subscribe_someip_map.size() << "}")
            static_cast<void>(m_rx_subscribe_someip_map.erase(itr));
        }
        else
        {
            LOG_DEBUG("could not delete Rx Subscribe : key not found { service:"
                      << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "major:" << HEX_FORMAT(major) << "eventgroup:" << HEX_FORMAT(eventgroup_id)
                      << "tcp addr:" << endpoints.tcp.first << "tcp port:" << endpoints.tcp.second
                      << "udp addr:" << endpoints.udp.first << "udp port:" << endpoints.udp.second
                      << "map size:" << m_rx_subscribe_someip_map.size() << "}")
        }
    }

    LOG_TRACE("END")
}

/**
 * \brief Adds subscribe info in the map (Tx)
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] info Subscribe info
 * \return Subscriber state
 */
/* RULECHECKER_comment(6, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
e_subscriber_state someip_map_handler::add_tx_subscribe(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        eventgroup_id_t eventgroup_id,
                                                        major_version_t major,
                                                        event_id_t event,
                                                        std::shared_ptr<tx_subscribe_info> info)
{
    LOG_TRACE("START")
    e_subscriber_state ret     = e_subscriber_state::UNSUBSCRIBED;
    tx_subscribe_map_key_s key = {service_id, instance_id, major, eventgroup_id};
    {
        std::lock_guard<std::mutex> lock(m_tx_subscribe_someip_map_mutex);
        auto subscribe_itr = m_tx_subscribe_someip_map.find(key);
        {
            if (m_tx_subscribe_someip_map.end() == subscribe_itr)
            {
                info->rx_event_list[event]     = nullptr;
                m_tx_subscribe_someip_map[key] = info;
                LOG_DEBUG("added Tx Subscribe { service:"
                          << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                          << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "event:" << HEX_FORMAT(event)
                          << "major:" << HEX_FORMAT(major) << "map size:" << m_tx_subscribe_someip_map.size() << "}")
            }
            else
            {
                bool event_exists = false;
                for (auto& get_event : subscribe_itr->second->rx_event_list)
                {
                    if (event == get_event.first)
                    {
                        event_exists = true;
                        break;
                    }
                }

                if (!event_exists)
                {
                    m_tx_subscribe_someip_map[key]->rx_event_list[event] = nullptr;
                    LOG_DEBUG("added event to Tx Subscribe map { service:"
                              << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                              << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "event:" << HEX_FORMAT(event) << "major:"
                              << HEX_FORMAT(major) << "map size:" << m_tx_subscribe_someip_map.size() << "}")
                }

                ret = subscribe_itr->second->state;
            }
        }
    }
    LOG_TRACE("END")
    return ret;
}

/**
 * \brief Gets get_tx_subscribe_map
 * \return tx_subscribe_map_t
 */
tx_subscribe_map_t someip_map_handler::get_tx_subscribe_map()
{
    std::lock_guard<std::mutex> lock(m_tx_subscribe_someip_map_mutex);
    return m_tx_subscribe_someip_map;
}

/**
 * \brief Sets subscriber status in the map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] state subscriber state
 */
void someip_map_handler::set_tx_subscribers_status(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major,
                                                   e_subscriber_state state)
{
    LOG_TRACE("START")
    {
        std::lock_guard<std::mutex> lock(m_tx_subscribe_someip_map_mutex);

        for (auto& get_subscribe : m_tx_subscribe_someip_map)
        {
            if ((service_id == get_subscribe.first.service) && (instance_id == get_subscribe.first.instance)
                && (major == get_subscribe.first.major))
            {
                get_subscribe.second->state = state;
                if (get_subscribe.second->state != e_subscriber_state::PENDING)
                {
                    for (auto& get_event : get_subscribe.second->rx_event_list)
                    {
                        auto event_key{get_event.first};
                        get_subscribe.second->rx_event_list[event_key].reset();
                        get_subscribe.second->rx_event_list[event_key] = nullptr;
                    }
                }
                {
                    // stop existing threads
                    std::unique_lock<std::mutex> retry_lock(get_subscribe.second->m_retry_connect_mutex);
                    if (get_subscribe.second->retry_connect)
                    {
                        get_subscribe.second->retry_connect = false;
                        get_subscribe.second->stopped       = true;
                        retry_lock.unlock();
                        get_subscribe.second->retry_connect_cv.notify_all();
                    }
                }
            }
        }
    }

    LOG_TRACE("END")
}

bool someip_map_handler::has_subscribers(service_id_t service_id, instance_id_t instance_id, major_version_t major)
{
    LOG_TRACE("START")
    bool result = false;
    std::lock_guard<std::mutex> lock(m_tx_subscribe_someip_map_mutex);

    for (auto& get_subscribe : m_tx_subscribe_someip_map)
    {
        if ((get_subscribe.first.service == service_id) && (get_subscribe.first.instance == instance_id)
            && (get_subscribe.first.major == major) && (get_subscribe.second->state == e_subscriber_state::SUBSCRIBED)
            && (!get_subscribe.second->rx_event_list.empty()))
        {
            result = true;
            break;
        }
    }

    LOG_TRACE("END")
    return result;
}

/**
 * \brief Gets the list of pair of eventgroup and event
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \return List of pair of eventgroup ID and event
 */
eventgroup_event_list_pair_t someip_map_handler::get_tx_eventgroup_event_list_pair(service_id_t service_id,
                                                                                   instance_id_t instance_id,
                                                                                   major_version_t major)
{
    LOG_TRACE("START")
    eventgroup_event_list_pair_t eventgroup_event_list_pair;
    {
        std::lock_guard<std::mutex> lock(m_tx_subscribe_someip_map_mutex);
        for (auto& get_subscribe : m_tx_subscribe_someip_map)
        {
            if ((service_id == get_subscribe.first.service) && (instance_id == get_subscribe.first.instance)
                && (major == get_subscribe.first.major))
            {
                ara::core::Vector<event_id_t> event_list;

                for (auto& event : get_subscribe.second->rx_event_list)
                {
                    event_list.emplace_back(event.first);
                }

                eventgroup_event_pair_t eventgroup_event_list(get_subscribe.first.eventgroup, event_list);
                static_cast<void>(
                    eventgroup_event_list_pair.emplace(eventgroup_event_list_pair.cend(), eventgroup_event_list));
            }
        }
    }

    LOG_TRACE("END")
    return eventgroup_event_list_pair;
}

/**
 * \brief Gets subscribe info (tx_subscribe_info) from subscribe map (m_tx_subscribe_someip_map)
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \return Subscribe info as tx_subscribe_info
 */
std::shared_ptr<tx_subscribe_info> someip_map_handler::get_tx_subscribe(service_id_t service_id,
                                                                        instance_id_t instance_id,
                                                                        eventgroup_id_t eventgroup_id,
                                                                        major_version_t major)
{
    std::shared_ptr<tx_subscribe_info> info = nullptr;
    tx_subscribe_map_key_s key              = {service_id, instance_id, major, eventgroup_id};

    {
        std::lock_guard<std::mutex> lock(m_tx_subscribe_someip_map_mutex);
        auto subscribe_itr = m_tx_subscribe_someip_map.find(key);

        if (m_tx_subscribe_someip_map.end() != subscribe_itr)
        {
            info = m_tx_subscribe_someip_map[key];
        }
    }

    return info;
}

/**
 * \brief Gets the instance id from subscribe map (m_tx_subscribe_someip_map)
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] major Major Version of the service or service instance
 * \param[in] event_id Event ID of the service or service instance
 * \param[in] multicast Multicast source endpoint
 * \param[out] Instance ID of the service or service instance
 * \param[out] major Major version of the service or service instance
 * \return return code
 */
e_return_code someip_map_handler::get_multicast_instance(service_id_t service_id,
                                                         event_id_t event_id,
                                                         const ip_endpoint_t& multicast,
                                                         instance_id_t& instance,
                                                         major_version_t& major)
{
    instance = 0U;
    bool is_found{false};
    e_return_code status = e_return_code::E_NOT_OK;
    {
        std::lock_guard<std::mutex> lock(m_tx_subscribe_someip_map_mutex);
        for (auto& map : m_tx_subscribe_someip_map)
        {
            if (map.first.service == service_id)
            {
                for (auto& event : map.second->rx_event_list)
                {
                    if (event.first == event_id)
                    {
                        if (map.second->endpoints.multicast == multicast)
                        {
                            instance = map.first.instance;
                            major    = map.first.major;
                            is_found = true;
                            break;
                        }
                    }
                    else
                    {
                        status = e_return_code::E_UNKNOWN_METHOD;
                    }
                }
            }
            else
            {
                status = e_return_code::E_UNKNOWN_SERVICE;
            }

            if (is_found)
            {
                status = e_return_code::E_OK;
                break;
            }
        }
    }

    return status;
}

/**
 * \brief Removed specified subscribe entry from map
 * based on service-instance-eventgroup-major combination
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 */
void someip_map_handler::del_tx_subscribe(service_id_t service_id,
                                          instance_id_t instance_id,
                                          eventgroup_id_t eventgroup_id,
                                          major_version_t major)
{
    tx_subscribe_map_key_s key = {service_id, instance_id, major, eventgroup_id};
    {
        std::lock_guard<std::mutex> lock(m_tx_subscribe_someip_map_mutex);
        auto subscribe_itr = m_tx_subscribe_someip_map.find(key);
        if (m_tx_subscribe_someip_map.end() != subscribe_itr)
        {
            static_cast<void>(m_tx_subscribe_someip_map.erase(subscribe_itr));
        }
    }
}

/**
 * \brief Removes specified event from subscribe map (m_tx_subscribe_someip_map)
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] event  Event ID of the service or service instance
 * \return size of list of events from map (m_tx_subscribe_someip_map) in int format
 */
int someip_map_handler::del_event_in_tx_subscribe(service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  eventgroup_id_t eventgroup_id,
                                                  major_version_t major,
                                                  event_id_t event)
{
    LOG_TRACE("START")
    tx_subscribe_map_key_s key = {service_id, instance_id, major, eventgroup_id};
    auto subscribe_itr         = m_tx_subscribe_someip_map.find(key);
    int event_list_size        = -1;
    {
        std::lock_guard<std::mutex> lock(m_tx_subscribe_someip_map_mutex);
        if (m_tx_subscribe_someip_map.end() != subscribe_itr)
        {
            for (auto& event_inst : m_tx_subscribe_someip_map[key]->rx_event_list)
            {
                if (event_inst.first == event)
                {
                    static_cast<void>(m_tx_subscribe_someip_map[key]->rx_event_list.erase(event));
                    event_list_size = static_cast<int>(m_tx_subscribe_someip_map[key]->rx_event_list.size());
                    break;
                }
            }
        }
        else
        {
            LOG_DEBUG("could not delete event in Tx subscribe : key not found { service:"
                      << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "eventgroup:" << HEX_FORMAT(eventgroup_id) << "major:" << HEX_FORMAT(major) << "}")
        }
    }

    LOG_TRACE("END")
    return event_list_size;
}

/**
 * \brief clear tx_subscribe_map
 */
void someip_map_handler::clear_tx_subscribe_map()
{
    std::lock_guard<std::mutex> lock(m_tx_subscribe_someip_map_mutex);
    m_tx_subscribe_someip_map.clear();
}

/**
 * \brief Adds (Tx) Offer in map (m_tx_offer_map)
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 */
void someip_map_handler::add_tx_offer(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major,
                                      minor_version_t minor)
{
    LOG_TRACE("START")
    {
        std::lock_guard<std::mutex> lock(m_tx_offer_map_mutex);
        m_tx_offer_map[tx_offer_key_t{service_id, instance_id, major}] = tx_offer_value_t{{minor, true}};
    }
    LOG_DEBUG("added Tx OfferService { service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                                                 << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor)
                                                 << "}")
    LOG_TRACE("END")
}

/**
 * \brief Removes (Tx) Offer from map (m_tx_offer_map)
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 */
void someip_map_handler::del_tx_offer(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major,
                                      minor_version_t minor)
{
    LOG_TRACE("START")
    bool is_deleted = false;
    {
        std::lock_guard<std::mutex> lock(m_tx_offer_map_mutex);

        if (!m_tx_offer_map.empty())
        {
            auto itr = m_tx_offer_map.find(tx_offer_key_t{service_id, instance_id, major});
            if (m_tx_offer_map.end() != itr)
            {
                static_cast<void>(m_tx_offer_map.erase(itr));
                is_deleted = true;
            }
        }
    }
    if (is_deleted)
    {
        LOG_DEBUG("deleted Tx OfferService { service:" << HEX_FORMAT(service_id) << "instance:"
                                                       << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                                                       << "minor:" << HEX_FORMAT(minor) << "}")
    }
    else
    {
        LOG_DEBUG("could not delete Tx OfferService { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "minor:" << HEX_FORMAT(minor) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Gets (Tx) Offer availability status from map m_tx_offer_map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \return bool true if status is available otherwise false
 */
bool someip_map_handler::get_tx_offer(service_id_t service_id, instance_id_t instance_id, major_version_t major)
{
    LOG_TRACE("START")
    bool is_available = false;
    {
        std::lock_guard<std::mutex> lock(m_tx_offer_map_mutex);

        if (!m_tx_offer_map.empty())
        {
            auto itr = m_tx_offer_map.find(tx_offer_key_t{service_id, instance_id, major});
            if (m_tx_offer_map.end() != itr)
            {
                is_available = itr->second.begin()->second;
            }
        }
    }
    if (is_available)
    {
        LOG_DEBUG("retrieved Tx OfferService { service:" << HEX_FORMAT(service_id)
                                                         << "instance:" << HEX_FORMAT(instance_id)
                                                         << "major:" << HEX_FORMAT(major) << "}")
    }
    else
    {
        LOG_DEBUG("could not retrieve Tx OfferService { service:" << HEX_FORMAT(service_id)
                                                                  << "instance:" << HEX_FORMAT(instance_id)
                                                                  << "major:" << HEX_FORMAT(major) << "}")
    }

    LOG_TRACE("END")
    return is_available;
}

/**
 * \brief Adds (Rx) Offer in map (m_rx_offer_map)
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 */
void someip_map_handler::add_rx_offer(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major,
                                      minor_version_t minor)
{
    LOG_TRACE("START")
    {
        std::lock_guard<std::mutex> lock(m_rx_offer_map_mutex);
        m_rx_offer_map[rx_offer_key_t{service_id, instance_id, major}] = rx_offer_value_t{minor, true};
    }
    LOG_DEBUG("added Rx OfferService { service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                                                 << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor)
                                                 << "}")
    LOG_TRACE("END")
}

/**
 * \brief Removes (Rx) Offer Entry from map (m_rx_offer_map)
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 */
void someip_map_handler::del_rx_offer(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major,
                                      minor_version_t minor)
{
    LOG_TRACE("START")
    bool is_deleted = false;
    {
        std::lock_guard<std::mutex> lock(m_rx_offer_map_mutex);

        auto itr = m_rx_offer_map.find(rx_offer_key_t{service_id, instance_id, major});
        if (m_rx_offer_map.end() != itr)
        {
            static_cast<void>(m_rx_offer_map.erase(itr));
            is_deleted = true;
        }
    }
    if (is_deleted)
    {
        LOG_DEBUG("deleted Rx OfferService { service:" << HEX_FORMAT(service_id) << "instance:"
                                                       << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                                                       << "minor:" << HEX_FORMAT(minor) << "}")
    }
    else
    {
        LOG_DEBUG("could not delete Rx OfferService { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "minor:" << HEX_FORMAT(minor) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Gets (Rx) Offer Entry from map (m_rx_offer_map)
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 */
rx_offer_map_t someip_map_handler::get_rx_offer_map(service_id_t service_id,
                                                    instance_id_t instance_id,
                                                    major_version_t major,
                                                    minor_version_t minor)
{
    LOG_TRACE("START")
    rx_offer_map_t rx_offer;
    {
        std::lock_guard<std::mutex> lock(m_rx_offer_map_mutex);

        if (!m_rx_offer_map.empty())
        {
            if ((ANY_INSTANCE != instance_id) && (ANY_MAJOR != major) && (ANY_MINOR != minor))
            {
                auto itr = m_rx_offer_map.find(rx_offer_key_t{service_id, instance_id, major});
                if ((m_rx_offer_map.end() != itr) && (itr->second.minor == minor))
                {
                    rx_offer[rx_offer_key_t{service_id, instance_id, major}]
                        = rx_offer_value_t{minor, itr->second.is_available};
                }
            }
            else
            {
                for (auto itr = m_rx_offer_map.begin(); itr != m_rx_offer_map.end(); ++itr)
                {
                    if (compare_service_key(itr, service_id, instance_id, major, minor))
                    {
                        rx_offer[rx_offer_key_t{itr->first.service, itr->first.instance, itr->first.major}]
                            = rx_offer_value_t{itr->second.minor, itr->second.is_available};
                    }
                }
            }
        }
    }
    if (!rx_offer.empty())
    {
        LOG_DEBUG("retrieved Rx OfferService { service:" << HEX_FORMAT(service_id) << "instance:"
                                                         << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                                                         << "minor:" << HEX_FORMAT(minor) << "}")
    }
    else
    {
        LOG_DEBUG("could not retrieve Rx OfferService { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "minor:" << HEX_FORMAT(minor) << "}")
    }

    LOG_TRACE("END")
    return rx_offer;
}

/**
 * \brief Checks if service-instance-major-minor is available
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \return
 */
bool someip_map_handler::is_available(service_id_t service_id,
                                      instance_id_t instance_id,
                                      major_version_t major,
                                      minor_version_t minor)
{
    LOG_TRACE("START")
    bool is_available = false;
    {
        std::lock_guard<std::mutex> lock(m_rx_offer_map_mutex);

        if (!m_rx_offer_map.empty())
        {
            if ((ANY_INSTANCE != instance_id) && (ANY_MAJOR != major) && (ANY_MINOR != minor))
            {
                auto itr = m_rx_offer_map.find(rx_offer_key_t{service_id, instance_id, major});
                if ((m_rx_offer_map.end() != itr) && (itr->second.minor == minor) && (itr->second.is_available == true))
                {
                    is_available = true;
                }
            }
            else
            {
                for (auto itr = m_rx_offer_map.begin(); itr != m_rx_offer_map.end();)
                {
                    if (compare_service_key(itr, service_id, instance_id, major, minor)
                        && (itr->second.is_available == true))
                    {
                        is_available = true;
                        break;
                    }
                    else
                    {
                        ++itr;
                    }
                }
            }
        }
    }

    LOG_TRACE("END")
    return is_available;
}

/**
 * \brief Gets received available service-instance from map (m_rx_offer_map)
 * \param[out] instances
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void someip_map_handler::get_available_instances(std::shared_ptr<available_instance_map_t> instances)
{
    LOG_TRACE("START")
    {
        std::lock_guard<std::mutex> lock(m_rx_offer_map_mutex);
        for (auto& itr : m_rx_offer_map)
        {
            static_cast<void>(instances->emplace(std::make_tuple(itr.first.service,
                                                                 itr.first.instance,
                                                                 itr.first.major,
                                                                 itr.second.minor),
                                                 true));
        }
    }
    LOG_TRACE("END")
}

/**
 * \brief Adds (Tx) request routing information in map m_tx_request_route
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] route_info Routing information in tx_request_route_ptr_t format
 */
/* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void someip_map_handler::add_tx_request_route(service_id_t service,
                                              instance_id_t instance,
                                              major_version_t major,
                                              tx_request_route_ptr_t route_info)
{
    LOG_TRACE("START")
    tx_route_key_s key = {service, instance, major};
    std::pair<tx_request_route_map_t::iterator, bool> result;
    {
        std::lock_guard<std::mutex> lock(m_tx_request_route_mutex);
        result = m_tx_request_route.emplace(key, route_info);
    }
    if (result.second)
    {
        LOG_DEBUG("added Tx request route { service:" << HEX_FORMAT(service) << "instance:" << HEX_FORMAT(instance)
                                                      << "major:" << HEX_FORMAT(major) << "}")
        if (nullptr != m_tx_request_route_handler)
        {
            /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Enum type used as function parameter can be ignored.", false) */
            m_tx_request_route_handler(key, route_info, e_map_entry_state::E_ADDED);
        }
    }
    else
    {
        LOG_DEBUG("could not add Tx request route { service:"
                  << HEX_FORMAT(service) << "instance:" << HEX_FORMAT(instance) << "major:" << HEX_FORMAT(major) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Removes (Tx) request routing information
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 */
void someip_map_handler::del_tx_request_route(service_id_t service, instance_id_t instance, major_version_t major)
{
    LOG_TRACE("START")
    bool is_deleted = false;
    {
        std::unique_lock<std::mutex> lock(m_tx_request_route_mutex);
        if (!m_tx_request_route.empty())
        {
            tx_route_key_s key = {service, instance, major};
            auto itr           = m_tx_request_route.find(key);
            if (m_tx_request_route.end() != itr)
            {
                tx_request_route_ptr_t route_info = itr->second;
                static_cast<void>(m_tx_request_route.erase(itr));
                lock.unlock();
                is_deleted = true;

                if ((!has_subscribers(service, instance, major)) && (nullptr != m_tx_request_route_handler))
                {
                    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Enum type used as function parameter can be ignored.", false) */
                    m_tx_request_route_handler(key, route_info, e_map_entry_state::E_DELETED);
                }
            }
        }
    }
    if (is_deleted)
    {
        LOG_DEBUG("deleted Tx request route { service:" << HEX_FORMAT(service) << "instance:" << HEX_FORMAT(instance)
                                                        << "major:" << HEX_FORMAT(major) << "}")
    }
    else
    {
        LOG_DEBUG("could not delete Tx request route { service:"
                  << HEX_FORMAT(service) << "instance:" << HEX_FORMAT(instance) << "major:" << HEX_FORMAT(major) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Gets get_tx_request_route_map
 * \return tx_request_route_map_t
 */
tx_request_route_map_t someip_map_handler::get_tx_request_route_map()
{
    std::lock_guard<std::mutex> lock(m_tx_request_route_mutex);
    return m_tx_request_route;
}

/**
 * \brief Gets (Tx) Request Routing information
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \return Routing information as tx_request_route_ptr_t
 */
tx_request_route_ptr_t someip_map_handler::get_tx_request_route(service_id_t service,
                                                                instance_id_t instance,
                                                                major_version_t major)
{
    LOG_TRACE("START")
    tx_request_route_ptr_t route_info = nullptr;
    {
        std::lock_guard<std::mutex> lock(m_tx_request_route_mutex);

        if (!m_tx_request_route.empty())
        {
            tx_route_key_s key = {service, instance, major};
            auto itr           = m_tx_request_route.find(key);
            if (m_tx_request_route.end() != itr)
            {
                route_info = itr->second;
            }
        }
    }
    if (nullptr != route_info)
    {
        LOG_DEBUG("retrieved Tx request route { service:" << HEX_FORMAT(service) << "instance:" << HEX_FORMAT(instance)
                                                          << "major:" << HEX_FORMAT(major) << "}")
    }
    else
    {
        LOG_DEBUG("could not retrieve Tx request route { service:"
                  << HEX_FORMAT(service) << "instance:" << HEX_FORMAT(instance) << "major:" << HEX_FORMAT(major) << "}")
    }

    LOG_TRACE("END")
    return route_info;
}

/**
 * \brief Adds (Rx) Request routing information in map m_rx_request_route
 * \param[in] src Source Endpoint of received message
 * \param[in] service Service ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] route_info routing information as rx_request_route_ptr_t
 */
/* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void someip_map_handler::add_rx_request_route(const ip_endpoint_sock_s& src,
                                              bool is_reliable,
                                              service_id_t service,
                                              major_version_t major,
                                              rx_request_route_ptr_t route_info)
{
    LOG_TRACE("START")
    rx_route_key_s key = {src.addr, static_cast<int>(src.port), is_reliable, service, major};
    std::pair<rx_request_route_map_t::iterator, bool> result;
    {
        std::lock_guard<std::mutex> lock(m_rx_request_route_mutex);
        result = m_rx_request_route.emplace(key, route_info);
    }

    if (result.second)
    {
        LOG_DEBUG("added Rx request route { service:" << HEX_FORMAT(service) << "major:" << HEX_FORMAT(major)
                                                      << "addr:" << src.addr << "port:" << src.port << "}")
        if (nullptr != m_rx_request_route_handler)
        {
            /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Enum type used as function parameter can be ignored.", false) */
            m_rx_request_route_handler(key, route_info, e_map_entry_state::E_ADDED);
        }
    }
    else
    {
        LOG_DEBUG("could not add Rx request route { service:" << HEX_FORMAT(service) << "major:" << HEX_FORMAT(major)
                                                              << "addr:" << src.addr << "port:" << src.port << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Removes (Rx) request routing information from map (m_rx_request_route)
 * \param[in] src Source Endpoint of received message
 * \param[in] service Service ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 */
void someip_map_handler::del_rx_request_route(const ip_endpoint_sock_s& src,
                                              bool is_reliable,
                                              service_id_t service,
                                              major_version_t major)
{
    LOG_TRACE("START")
    bool is_deleted = false;
    {
        std::unique_lock<std::mutex> lock(m_rx_request_route_mutex);
        if (!m_rx_request_route.empty())
        {
            rx_route_key_s key = {src.addr, static_cast<int>(src.port), is_reliable, service, major};
            auto itr           = m_rx_request_route.find(key);
            if (m_rx_request_route.end() != itr)
            {
                rx_request_route_ptr_t route_info = itr->second;
                static_cast<void>(m_rx_request_route.erase(itr));
                lock.unlock();
                is_deleted = true;

                if (nullptr != m_rx_request_route_handler)
                {
                    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Enum type used as function parameter can be ignored.", false) */
                    m_rx_request_route_handler(key, route_info, e_map_entry_state::E_DELETED);
                }
            }
        }
    }
    if (is_deleted)
    {
        LOG_DEBUG("deleted Rx request route { service:" << HEX_FORMAT(service) << "major:" << HEX_FORMAT(major)
                                                        << "addr:" << src.addr << "port:" << src.port << "}")
    }
    else
    {
        LOG_DEBUG("could not delete Rx request route { service:" << HEX_FORMAT(service) << "major:" << HEX_FORMAT(major)
                                                                 << "addr:" << src.addr << "port:" << src.port << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Adds (Tx) Event routing information in map (m_tx_route_event_map)
 * \param[in] service Service ID of the service or service instance
 * \param[in] instance Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] event_id Event ID of the service or service instance
 * \param[in] route_info routing information as tx_route_event_ptr_t
 */
/* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void someip_map_handler::add_tx_route_event(service_id_t service,
                                            instance_id_t instance,
                                            major_version_t major,
                                            event_id_t event_id,
                                            tx_route_event_ptr_t route_info)
{
    LOG_TRACE("START")
    tx_event_key_s key = {service, instance, major, event_id};
    std::pair<tx_route_event_map_t::iterator, bool> result(m_tx_route_event_map.end(), false);
    {
        std::lock_guard<std::mutex> lock(m_tx_route_event_mutex);
        result = m_tx_route_event_map.emplace(key, route_info);
    }
    if (result.second)
    {
        LOG_DEBUG("added Tx route event { service:"
                  << HEX_FORMAT(service) << "instance:" << HEX_FORMAT(instance) << "major:" << HEX_FORMAT(major)
                  << "event:" << HEX_FORMAT(event_id) << "field:" << route_info->is_field
                  << "reliable:" << route_info->is_reliable << "has_payload:" << (!route_info->payload.empty()) << "}")
    }
    else
    {
        LOG_DEBUG("could not add Tx route event { service:"
                  << HEX_FORMAT(service) << "instance:" << HEX_FORMAT(instance) << "major:" << HEX_FORMAT(major)
                  << "event:" << HEX_FORMAT(event_id) << "field:" << route_info->is_field
                  << "reliable:" << route_info->is_reliable << "has_payload:" << (!route_info->payload.empty()) << "}")
    }
    LOG_TRACE("END")
}

/**
 * \brief Gets (Tx) Event Routing information
 * \param[in] service Service ID of the service or service instance
 * \param[in] instance Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] event_id Event ID of the service or service instance
 * \return Routing Information as tx_route_event_ptr_t
 */
tx_route_event_ptr_t someip_map_handler::get_tx_route_event(service_id_t service,
                                                            instance_id_t instance,
                                                            major_version_t major,
                                                            event_id_t event_id)
{
    LOG_TRACE("START")
    tx_route_event_ptr_t route_event = nullptr;
    tx_event_key_s key               = {service, instance, major, event_id};
    {
        std::lock_guard<std::mutex> lock(m_tx_route_event_mutex);
        if (!m_tx_route_event_map.empty())
        {
            auto itr = m_tx_route_event_map.find(key);
            if (m_tx_route_event_map.end() != itr)
            {
                route_event = itr->second;
            }
        }
    }
    if (nullptr != route_event)
    {
        LOG_DEBUG("retrieved Tx route event { service:" << HEX_FORMAT(service) << "instance:" << HEX_FORMAT(instance)
                                                        << "major:" << HEX_FORMAT(major)
                                                        << "event:" << HEX_FORMAT(event_id) << "}")
    }
    else
    {
        LOG_DEBUG("could not retrieve Tx route event { service:"
                  << HEX_FORMAT(service) << "instance:" << HEX_FORMAT(instance) << "major:" << HEX_FORMAT(major)
                  << "event:" << HEX_FORMAT(event_id) << "}")
    }

    LOG_TRACE("END")
    return route_event;
}

/**
 * \brief Gets (Rx) Routing information from map (m_rx_request_route)
 * \param[in] src Source Endpoint of the received message
 * \param[in] service Service ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \return Routing information as rx_request_route_ptr_t
 */
rx_request_route_ptr_t someip_map_handler::get_rx_request_route(const ip_endpoint_sock_s& src,
                                                                bool is_reliable,
                                                                service_id_t service,
                                                                major_version_t major)
{
    LOG_TRACE("START")
    rx_request_route_ptr_t route_info = nullptr;
    {
        std::lock_guard<std::mutex> lock(m_rx_request_route_mutex);

        if (!m_rx_request_route.empty())
        {
            rx_route_key_s key = {src.addr, static_cast<int>(src.port), is_reliable, service, major};
            auto itr           = m_rx_request_route.find(key);
            if (m_rx_request_route.end() != itr)
            {
                route_info = itr->second;
            }
        }
    }
    if (nullptr != route_info)
    {
        LOG_DEBUG("retrieved Rx route event { service:" << HEX_FORMAT(service) << "major:" << HEX_FORMAT(major)
                                                        << "addr:" << src.addr << "port:" << src.port << "}")
    }
    else
    {
        LOG_DEBUG("could not retrieve Rx route event { service:" << HEX_FORMAT(service) << "major:" << HEX_FORMAT(major)
                                                                 << "addr:" << src.addr << "port:" << src.port << "}")
    }

    LOG_TRACE("END")
    return route_info;
}

/**
 * \brief Adds Request ID (Tx) and information into map (m_tx_request)
 * \param[in] request_id Request ID in request_id_t format
 * \param[in] request_info Request information in tx_request_info_ptr_t format
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void someip_map_handler::add_tx_request(request_id_t request_id, tx_request_info_ptr_t request_info)
{
    LOG_TRACE("START")

    auto result = m_tx_request.emplace(request_id, request_info);
    if (result.second)
    {
        LOG_DEBUG("added Tx request { request:" << HEX_FORMAT(request_id) << "}")
    }
    else
    {
        LOG_DEBUG("could not add Tx request { request:" << HEX_FORMAT(request_id) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Removes (Tx) Request information from map (m_tx_request) based on Request ID
 * \param[in] request_id Request ID in request_id_t format
 */
void someip_map_handler::del_tx_request(request_id_t request_id)
{
    LOG_TRACE("START")
    bool is_deleted = false;

    if (!m_tx_request.empty())
    {
        if (request_id == 0U)
        {
            auto req_itr = m_tx_request.begin();
            request_id   = req_itr->first;
            static_cast<void>(m_tx_request.erase(req_itr));
            is_deleted = true;
        }
        auto itr = m_tx_request.find(request_id);
        if (m_tx_request.end() != itr)
        {
            static_cast<void>(m_tx_request.erase(itr));
            is_deleted = true;
        }
    }

    if (is_deleted)
    {
        LOG_DEBUG("deleted Tx request { request:" << HEX_FORMAT(request_id) << "}")
    }
    else
    {
        LOG_DEBUG("could not delete Tx request { request:" << HEX_FORMAT(request_id) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Gets (Tx) Request Information based on Request ID
 * \param[in] request_id Request ID in request_id_t format
 * \return Request Information as tx_request_info_ptr_t
 */
tx_request_info_ptr_t someip_map_handler::get_tx_request(request_id_t request_id)
{
    LOG_TRACE("START")
    tx_request_info_ptr_t request_info = nullptr;
    {
        std::lock_guard<std::mutex> lock(m_tx_request_mutex);

        if (!m_tx_request.empty())
        {
            auto itr = m_tx_request.find(request_id);
            if (m_tx_request.end() != itr)
            {
                request_info = itr->second;
            }
        }
    }
    if (nullptr != request_info)
    {
        LOG_DEBUG("retrieved Tx request { request:" << HEX_FORMAT(request_id) << "}")
    }
    else
    {
        LOG_DEBUG("could not retrieve Tx request { request:" << HEX_FORMAT(request_id) << "}")
    }

    LOG_TRACE("END")
    return request_info;
}

/**
 * \brief Gets the tx request map
 * \return All request information
 */
tx_request_map_t someip_map_handler::get_tx_request_map() const
{
    return m_tx_request;
}

/**
 * \brief Adds (Rx) Request ID and Information in map (m_rx_request)
 * \param[in] request_id Request ID in request_id_t format
 * \param[in] request_info Request Information as rx_request_info_ptr_t
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void someip_map_handler::add_rx_request(request_id_t request_id, rx_request_info_ptr_t request_info)
{
    LOG_TRACE("START")
    std::pair<rx_request_map_t::iterator, bool> result;
    {
        std::lock_guard<std::mutex> lock(m_rx_request_mutex);
        result = m_rx_request.emplace(request_id, request_info);
    }
    if (result.second)
    {
        LOG_DEBUG("added Rx request { request:" << HEX_FORMAT(request_id) << "src_addr:" << request_info->src.addr
                                                << "src_port:" << request_info->src.port
                                                << "dst_addr:" << request_info->dst.addr
                                                << "dst_port:" << request_info->dst.port << "}")
    }
    else
    {
        LOG_DEBUG("could not add Rx request { request:"
                  << HEX_FORMAT(request_id) << "src_addr:" << request_info->src.addr
                  << "src_port:" << request_info->src.port << "dst_addr:" << request_info->dst.addr
                  << "dst_port:" << request_info->dst.port << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Removes (Rx) Request Information from map (m_rx_request) based on Request ID
 * \param[in] request_id Request ID in request_id_t format
 */
void someip_map_handler::del_rx_request(request_id_t request_id)
{
    LOG_TRACE("START")
    bool is_deleted = false;
    {
        std::lock_guard<std::mutex> lock(m_rx_request_mutex);

        if (!m_rx_request.empty())
        {
            auto itr = m_rx_request.find(request_id);
            if (m_rx_request.end() != itr)
            {
                static_cast<void>(m_rx_request.erase(itr));
                is_deleted = true;
            }
        }
    }
    if (is_deleted)
    {
        LOG_DEBUG("deleted Rx request { request:" << HEX_FORMAT(request_id) << "}")
    }
    else
    {
        LOG_DEBUG("could not delete Rx request { request:" << HEX_FORMAT(request_id) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Gets (Rx) Request Information based on Request ID
 * \param[in] request_id Request ID in request_id_t format
 * \return Request Information as rx_request_info_ptr_t
 */
rx_request_info_ptr_t someip_map_handler::get_rx_request(request_id_t request_id)
{
    LOG_TRACE("START")
    rx_request_info_ptr_t request_info = nullptr;
    {
        std::lock_guard<std::mutex> lock(m_rx_request_mutex);

        if (!m_rx_request.empty())
        {
            auto itr = m_rx_request.find(request_id);
            if (m_rx_request.end() != itr)
            {
                request_info = itr->second;
            }
        }
    }
    if (nullptr != request_info)
    {
        LOG_DEBUG("retrieved Rx request { request:" << HEX_FORMAT(request_id) << "src_addr:" << request_info->src.addr
                                                    << "src_port:" << request_info->src.port
                                                    << "dst_addr:" << request_info->dst.addr
                                                    << "dst_port:" << request_info->dst.port << "}")
    }
    else
    {
        LOG_DEBUG("could not retrieve Rx request { request:" << HEX_FORMAT(request_id) << "}")
    }

    LOG_TRACE("END")
    return request_info;
}

/**
 * \brief Sets (Tx) Callback to application_gateway when map (m_tx_request_route) is updated
 * \param[in] handler Callback Function as tx_request_route_handler_t
 */
void someip_map_handler::set_tx_method_route_handler(const tx_request_route_handler_t& handler)
{
    m_tx_request_route_handler = handler;
}

/**
 * \brief Sets (Rx) Callback to application_gateway when map (m_rx_request_route) is updated
 * \param[in] handler Callback Function as rx_request_route_handler_t
 */
void someip_map_handler::set_rx_method_route_handler(const rx_request_route_handler_t& handler)
{
    m_rx_request_route_handler = handler;
}

/**
 * \brief Helper Function to compare key (service_map_key_t) with
 * service-instance-major-minor for ANY Value support
 * \param[in] key Key to Compare with in service_map_key_t format
 * \param[in] service Service ID of the service or service instance
 * \param[in] instance Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \return bool true if key and param matches otherwise false
 */
template<typename service_map_key_t>
bool someip_map_handler::compare_service_key(service_map_key_t key,
                                             service_id_t service,
                                             instance_id_t instance,
                                             major_version_t major,
                                             minor_version_t minor)
{
    bool result = (key->first.service == service) && ((ANY_INSTANCE == instance) || (key->first.instance == instance))
                  && ((ANY_MAJOR == major) || (key->first.major == major))
                  && ((ANY_MINOR == minor) || (key->second.minor == minor));

    return result;
}

/**
 * \brief Helper Function to compare key (eventgroup_key_t) with
 * service-instance-major-eventgroup for ANY Value support
 * \param[in] key Key to Compare with in eventgroup_key_t format
 * \param[in] service Service ID of the service or service instance
 * \param[in] instance Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] eventgroup Eventgroup ID of the service or service instance
 * \return bool true if key and params matches otherwise false
 */
bool someip_map_handler::compare_eventgroup_key(eventgroup_key_t key,
                                                service_id_t service,
                                                instance_id_t instance,
                                                major_version_t major,
                                                eventgroup_id_t eventgroup)
{
    bool result = false;

    if (ANY_INSTANCE == instance)
    {
        result = (key.service == service);
    }
    else
    {
        if (ANY_MAJOR == major)
        {
            result = ((key.service == service) && (key.instance == instance));
        }
        else
        {
            if (ANY_EVENTGROUP == eventgroup)
            {
                result = ((key.service == service) && (key.instance == instance) && (key.major == major));
            }
        }
    }

    return result;
}

/**
 * \brief Adds (Tx) Session ID in vector (m_tx_session)
 * \param[in] session Session ID as session_id_t to be inserted
 */
void someip_map_handler::add_tx_session(session_id_t session)
{
    std::lock_guard<std::mutex> lock(m_tx_session_mutex);
    m_tx_session.emplace_back(session);
}

/**
 * \brief Removes (Rx) Session ID from vector (m_tx_session)
 * \param[in] session Session ID as session_id_t to be removed
 */
void someip_map_handler::del_tx_session(session_id_t session)
{
    std::lock_guard<std::mutex> lock(m_tx_session_mutex);
    if (!m_tx_session.empty())
    {
        if (session == 0U)
        {
            static_cast<void>(m_tx_session.erase(m_tx_session.cbegin()));
        }
        else
        {
            auto itr = std::find(m_tx_session.begin(), m_tx_session.end(), session);
            if (itr != m_tx_session.end())
            {
                /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
                static_cast<void>(m_tx_session.erase(itr));
            }
        }
    }
}

/**
 * \brief Gets (Tx) Session ID from vector (m_tx_session)
 * \param[in] session Session ID as session_id_t to be searched
 * \return Session ID State in e_session_flag format
 */
e_session_flag someip_map_handler::get_tx_session(session_id_t session)
{
    e_session_flag found = e_session_flag::E_NOT_FOUND;
    std::lock_guard<std::mutex> lock(m_tx_session_mutex);
    if (!m_tx_session.empty())
    {
        if (m_tx_session.size() == MAX_SESSION_ID)
        {
            found = e_session_flag::E_MAX_SIZE;
        }
        else
        {
            auto itr = std::find(m_tx_session.begin(), m_tx_session.end(), session);
            if (itr != m_tx_session.end())
            {
                found = e_session_flag::E_FOUND;
            }
        }
    }
    return found;
}

/**
 * \brief Adds initial event received in map
 * \param[in] service Service ID of the service or service instance
 * \param[in] instance Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] eventgroup Eventgroup ID of the service or service instance
 * \param[in] event Event ID of the received message
 * \param[in] src_endpoint Source endpoints
 * \param[in] dst_endpoint Destination endpoints
 * \param[in] msg Message received
 * \param[in] is_reliable True if reliable, otherwise False
 */
void someip_map_handler::add_initial_event(service_id_t service,
                                           instance_id_t instance,
                                           major_version_t major,
                                           eventgroup_id_t eventgroup,
                                           event_id_t event,
                                           const ip_endpoint_t& src_endpoint,
                                           const ip_endpoint_t& dst_endpoint,
                                           const ara::core::Vector<uint8_t>& msg,
                                           bool is_reliable)
{
    tx_subscribe_map_key_s key = {service, instance, major, eventgroup};
    std::lock_guard<std::mutex> lock(m_tx_subscribe_someip_map_mutex);
    auto& subscribe_itr = m_tx_subscribe_someip_map[key];
    auto& event_info    = subscribe_itr->rx_event_list[event];

    // Check if not yet initialized
    if (event_info == nullptr)
    {
        rx_init_event_info_ptr_t init_event_info = std::make_shared<rx_init_event_info_s>();

        init_event_info->msg          = msg;
        init_event_info->dst_endpoint = dst_endpoint;
        init_event_info->is_reliable  = is_reliable;

        event_info                  = init_event_info;
        subscribe_itr->src_endpoint = src_endpoint;
    }
    else
    {
        event_info->msg          = msg;
        event_info->dst_endpoint = dst_endpoint;
        event_info->is_reliable  = is_reliable;
    }
}

/**
 * \brief Retrieves corresponding event/eventgroup info from map
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] dst Destination Endpoint of the Received Message
 * \param[in] event Event ID of the service or service instance
 * \return tx_subscribe_info ptr type where event id is found
 */
std::shared_ptr<tx_subscribe_info> someip_map_handler::get_event_info(service_id_t service_id,
                                                                      instance_id_t instance_id,
                                                                      major_version_t major,
                                                                      const ip_endpoint_t& dst,
                                                                      event_id_t event)
{
    std::shared_ptr<tx_subscribe_info> event_info{nullptr};

    {
        std::lock_guard<std::mutex> lock(m_tx_subscribe_someip_map_mutex);
        for (auto const& tx_subscribe : m_tx_subscribe_someip_map)
        {
            ip_endpoint_t tx_subscribe_multicast_endpoint = tx_subscribe.second->endpoints.multicast;
            ip_endpoint_t tx_subscribe_tcp_endpoint       = tx_subscribe.second->endpoints.tcp;
            ip_endpoint_t tx_subscribe_udp_endpoint       = tx_subscribe.second->endpoints.udp;
            if ((service_id == tx_subscribe.first.service) && (instance_id == tx_subscribe.first.instance)
                && (major == tx_subscribe.first.major)
                && ((dst == tx_subscribe_multicast_endpoint) || (dst == tx_subscribe_tcp_endpoint)
                    || (dst == tx_subscribe_udp_endpoint)))
            {
                for (auto& get_event : tx_subscribe.second->rx_event_list)
                {
                    if (event == get_event.first)
                    {
                        event_info = tx_subscribe.second;
                        break;
                    }
                }
            }
        }
    }

    return event_info;
}

/**
 * \brief Clear all someip maps
 */
void someip_map_handler::clear_all_someip_maps()
{
    // as a client
    {
        std::lock_guard<std::mutex> lock(m_rx_offer_map_mutex);
        m_rx_offer_map.clear();
    }

    {
        std::lock_guard<std::mutex> lock(m_tx_subscribe_someip_map_mutex);
        m_tx_subscribe_someip_map.clear();
    }

    {
        std::lock_guard<std::mutex> lock(m_tx_request_route_mutex);
        m_tx_request_route.clear();
    }

    // as a server
    {
        std::lock_guard<std::mutex> lock(m_tx_offer_map_mutex);
        m_tx_offer_map.clear();
    }

    {
        std::lock_guard<std::mutex> lock(m_rx_subscribe_someip_map_mutex);
        m_rx_subscribe_someip_map.clear();
    }

    {
        std::lock_guard<std::mutex> lock(m_tx_route_event_mutex);
        m_tx_route_event_map.clear();
    }

    {
        std::lock_guard<std::mutex> lock(m_rx_request_route_mutex);
        m_rx_request_route.clear();
    }

    // clear all handlers
    {
        std::lock_guard<std::mutex> lock(m_availability_mutex);
        m_availability_handlers.clear();
    }

    {
        std::lock_guard<std::mutex> lock(m_subscription_mutex);
        m_subscription_handlers.clear();
    }

    {
        std::lock_guard<std::mutex> lock(m_method_mutex);
        m_method_handlers.clear();
    }

    {
        std::lock_guard<std::mutex> lock(m_event_mutex);
        m_event_handlers.clear();
    }

    // clear all session IDs
    {
        std::lock_guard<std::mutex> lock(m_tx_session_mutex);
        m_tx_session.clear();
    }

    {
        std::lock_guard<std::mutex> lock(m_tx_request_mutex);
        m_tx_request.clear();
    }

    {
        std::lock_guard<std::mutex> lock(m_rx_request_mutex);
        m_rx_request.clear();
    }
}

} // namespace ara
} // namespace com
} // namespace ara
