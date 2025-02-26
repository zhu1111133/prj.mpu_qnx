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

#include "runtime_application.h"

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
runtime_application::runtime_application(const ara::core::String& apl_name)
    : m_initialized(false), m_apl_name(apl_name), m_app_gw(nullptr)
{
}

/**
 * \brief Destructor
 */
runtime_application::~runtime_application()
{
}

/**
 * \brief Initializes application_gateway class
 * \return True if success, otherwise False
 */
bool runtime_application::init()
{
    LOG_TRACE("START")
    bool success = true;

    if (!m_initialized)
    {
        LOG_DEBUG("initializing application { app:" << m_apl_name << "}")
        m_app_gw = std::make_shared<application_gateway>(m_apl_name);
        m_app_gw->init();
    }
    else
    {
        LOG_DEBUG("application already initialized { app:" << m_apl_name << "}")
    }

    LOG_TRACE("END")
    return success;
}

/**
 * \brief Starts the application_gateway class and sets the state handler to registered
 */
void runtime_application::start()
{
    LOG_TRACE("START")

    if (nullptr != m_app_gw)
    {
        LOG_DEBUG("starting application { app:" << m_apl_name << "}")
        m_app_gw->start();
    }
    else
    {
        LOG_DEBUG("could not start application : application is not initialized { app:" << m_apl_name << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Stops the application_gateway class
 */
void runtime_application::stop()
{
    if (nullptr != m_app_gw)
    {
        m_app_gw->stop();
    }
    else
    {
        LOG_DEBUG("could not stop application : application is not initialized { app:" << m_apl_name << "}")
    }

    // stop running thread and timer threads
    m_tmr_thr_pool.stop();
    m_thr_pool.stop();

    // disable usage of ara::log
    m_log_mgr.stop();
}

/**
 * \brief Function used for sending SOME/IP message
 * \param[message] Message to be sent
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void runtime_application::send_message(std::shared_ptr<message> message)
{
    LOG_TRACE("START")

    if (message != nullptr)
    {
        if (nullptr != m_app_gw)
        {
            LOG_DEBUG("sending message {" << message << "}")
            static_cast<void>(m_app_gw->send_message(message));
        }
        else
        {
            LOG_DEBUG("could not send message : application is not initialized { app:" << m_apl_name << "}")
        }
    }
    else
    {
        LOG_ERROR("could not send message : message is null")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used for sending offer service message
 */
void runtime_application::offer_service(service_id_t service_id,
                                        instance_id_t instance_id,
                                        major_version_t major_version,
                                        minor_version_t minor_version)
{
    LOG_TRACE("START")
    if (nullptr != m_app_gw)
    {
        LOG_DEBUG("sending OfferService { service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                                                    << "major:" << HEX_FORMAT(major_version)
                                                    << "minor:" << HEX_FORMAT(minor_version) << "}")
        m_app_gw->offer_service(service_id, instance_id, major_version, minor_version);
    }
    else
    {
        LOG_ERROR("could not send OfferService : application is not initialized { app:"
                  << m_apl_name << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_version) << "minor:" << HEX_FORMAT(minor_version) << "}")
    }
    LOG_TRACE("END")
}

/**
 * \brief Function used for sending stop offer service message
 */
void runtime_application::stop_offer_service(service_id_t service_id,
                                             instance_id_t instance_id,
                                             major_version_t major_version,
                                             minor_version_t minor_version)
{
    LOG_TRACE("START")
    if (nullptr != m_app_gw)
    {
        LOG_DEBUG("sending StopOfferService { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_version) << "minor:" << HEX_FORMAT(minor_version) << "}")
        m_app_gw->stop_offer_service(service_id, instance_id, major_version, minor_version);
    }
    else
    {
        LOG_ERROR("could not send StopOfferService : application is not initialized { app:"
                  << m_apl_name << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_version) << "minor:" << HEX_FORMAT(minor_version) << "}")
    }
    LOG_TRACE("END")
}

/**
 * \brief Function used to check if service instance is available
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major_version Major version of the service or service instance
 * \param[in] minor_version Minor version of the service or service instance
 */
bool runtime_application::is_available(service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major_version,
                                       minor_version_t minor_version)
{
    LOG_TRACE("START")
    bool result = false;

    if (nullptr != m_app_gw)
    {
        LOG_DEBUG("checking service availability { service:" << HEX_FORMAT(service_id)
                                                             << "instance:" << HEX_FORMAT(instance_id)
                                                             << "major:" << HEX_FORMAT(major_version))
        result = m_app_gw->is_available(service_id, instance_id, major_version, minor_version);
        LOG_DEBUG("service availability { service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                                                    << "major:" << HEX_FORMAT(major_version) << "minor:"
                                                    << HEX_FORMAT(minor_version) << "is_available:" << result << "}")
    }
    else
    {
        LOG_DEBUG("could not check service availability : application is not initialized { app:"
                  << m_apl_name << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major_version) << "minor:" << HEX_FORMAT(minor_version) << "}")
    }

    LOG_TRACE("END")
    return result;
}

/**
 * \brief Function used to get all available service instances
 * \param[out] instances list of service instances
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
void runtime_application::get_available_instances(std::shared_ptr<available_instance_map_t> instances)
{
    LOG_TRACE("START")

    if (nullptr != m_app_gw)
    {
        if (nullptr != instances)
        {
            LOG_DEBUG("getting all available instances")
            m_app_gw->get_available_instances(instances);
        }
    }
    else
    {
        LOG_DEBUG("could not get available instances : application is not initialized { app:" << m_apl_name << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used for registering availability handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] handler function to be called when service is available
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] any_flag Flag indicated whether minor version of FindService is minor version or ANY
 */
void runtime_application::register_availability_handler(service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        const availability_handler_t& handler,
                                                        major_version_t major,
                                                        minor_version_t minor,
                                                        bool any_flag)
{
#ifdef _POSIX_THREADS
    pthread_t runtime_app_th = pthread_self();
    std::array<char, THREAD_NAME_MAX_LENGTH> th_name{""};
#    ifdef _QNX_
    int rc = pthread_getname_np(runtime_app_th, th_name.data(), static_cast<int>(th_name.size()));
#    else
    int rc = pthread_getname_np(runtime_app_th, th_name.data(), th_name.size());
#    endif
    bool are_equal = std::equal(th_name.begin(), th_name.end(), "someip_domain_g");
    if ((rc == 0) && ((strnlen(th_name.data(), th_name.size()) == 0U) || are_equal))
    {
        (void)pthread_setname_np(runtime_app_th, "runtime_app_th");
    }
#endif
    LOG_TRACE("START")

    if (nullptr != m_app_gw)
    {
        LOG_DEBUG("registering availability handler { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "minor:" << HEX_FORMAT(minor) << "any_flag:" << HEX_FORMAT(static_cast<uint8_t>(any_flag)) << "}")
        m_app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);
    }
    else
    {
        LOG_ERROR("could not register availability handler : application is not initialized { app:"
                  << m_apl_name << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor)
                  << "any_flag:" << HEX_FORMAT(static_cast<uint8_t>(any_flag)) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used for unregistering availability handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] any_flag Flag indicated whether minor version of FindService is minor version or ANY
 */
void runtime_application::unregister_availability_handler(service_id_t service_id,
                                                          instance_id_t instance_id,
                                                          major_version_t major,
                                                          minor_version_t minor,
                                                          bool any_flag)
{
    LOG_TRACE("START")

    if (nullptr != m_app_gw)
    {
        LOG_DEBUG("unregistering availability handler { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id) << "major:" << HEX_FORMAT(major)
                  << "minor:" << HEX_FORMAT(minor) << "any_flag:" << HEX_FORMAT(static_cast<uint8_t>(any_flag)) << "}")
        m_app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);
    }
    else
    {
        LOG_ERROR("could not unregister availability handler : application is not initialized { app:"
                  << m_apl_name << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "major:" << HEX_FORMAT(major) << "minor:" << HEX_FORMAT(minor)
                  << "any_flag:" << HEX_FORMAT(static_cast<uint8_t>(any_flag)) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used for sending subscribe message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] event_id Event ID  of the service or service instance
 */
void runtime_application::subscribe(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major,
                                    event_id_t event_id)
{
    LOG_TRACE("START")
    if (nullptr != m_app_gw)
    {
        LOG_DEBUG("sending Subscribe { service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                                                 << "event:" << HEX_FORMAT(event_id) << "major:" << HEX_FORMAT(major)
                                                 << "}")
        m_app_gw->subscribe(service_id, instance_id, major, event_id);
    }
    else
    {
        LOG_ERROR("could not send Subscribe : application is not initialized { app:"
                  << m_apl_name << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "event:" << HEX_FORMAT(event_id) << "major:" << HEX_FORMAT(major) << "}")
    }
    LOG_TRACE("END")
}

/**
 * \brief Function used for sending unsubscribe message
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] event_id Event ID  of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 */
void runtime_application::unsubscribe(service_id_t service_id,
                                      instance_id_t instance_id,
                                      event_id_t event_id,
                                      major_version_t major)
{
    LOG_TRACE("START")
    if (nullptr != m_app_gw)
    {
        LOG_DEBUG("sending Unsubscribe { service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                                                   << "event:" << HEX_FORMAT(event_id) << "major:" << HEX_FORMAT(major)
                                                   << "}")
        m_app_gw->unsubscribe(service_id, instance_id, major, event_id);
    }
    else
    {
        LOG_ERROR("could not send Unsubscribe : application is not initialized { app:"
                  << m_apl_name << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "event:" << HEX_FORMAT(event_id) << "major:" << HEX_FORMAT(major) << "}")
    }
    LOG_TRACE("END")
}

/**
 * \brief Function used for registering subscription handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] event_id Event ID  of the service or service instance
 * \param[in] handler function to be called when subscriptionstate is available
 */
void runtime_application::register_subscriptionstate_handler(service_id_t service_id,
                                                             instance_id_t instance_id,
                                                             major_version_t major,
                                                             event_id_t event_id,
                                                             const sub_state_handler_t& handler)
{
    LOG_TRACE("START")

    if (nullptr != m_app_gw)
    {
        LOG_DEBUG("registering subscription state handler { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "eventgroup:" << "event:" << HEX_FORMAT(event_id)
                  << "major:" << HEX_FORMAT(major) << "}")
        m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event_id, handler);
    }
    else
    {
        LOG_ERROR("could not register subscription state handler : application is not initialized { app:"
                  << m_apl_name << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "eventgroup:" << "event:" << HEX_FORMAT(event_id)
                  << "major:" << HEX_FORMAT(major) << "}")
    }
    LOG_TRACE("END")
}

/**
 * \brief Function used for unregistering subscription handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] event_id Event ID  of the service or service instance
 */
void runtime_application::unregister_subscriptionstate_handler(service_id_t service_id,
                                                               instance_id_t instance_id,
                                                               major_version_t major,
                                                               event_id_t event_id)
{
    LOG_TRACE("START")

    if (nullptr != m_app_gw)
    {
        LOG_DEBUG("unregistering subscription state handler { service:"
                  << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "eventgroup:" << "event:" << HEX_FORMAT(event_id)
                  << "major:" << HEX_FORMAT(major) << "}")
        m_app_gw->unregister_subscriptionstate_handler(service_id, instance_id, major, event_id);
    }
    else
    {
        LOG_ERROR("could not unregister subscription state handler : application is not initialized { app:"
                  << m_apl_name << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "eventgroup:" << "event:" << HEX_FORMAT(event_id)
                  << "major:" << HEX_FORMAT(major) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used for registering message handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] method_id Method ID of the service or service instance
 * \param[in] message_handler function to be called when message with the same method ID is received
 */
void runtime_application::register_message_handler(service_id_t service_id,
                                                   instance_id_t instance_id,
                                                   major_version_t major,
                                                   method_id_t method_id,
                                                   const message_handler_t& message_handler)
{
#ifdef _POSIX_THREADS
    pthread_t runtime_app_th = pthread_self();
    std::array<char, THREAD_NAME_MAX_LENGTH> th_name{""};
#    ifdef _QNX_
    int rc = pthread_getname_np(runtime_app_th, th_name.data(), static_cast<int>(th_name.size()));
#    else
    int rc = pthread_getname_np(runtime_app_th, th_name.data(), th_name.size());
#    endif
    bool are_equal = std::equal(th_name.begin(), th_name.end(), "someip_domain_g");
    if ((rc == 0) && ((strnlen(th_name.data(), th_name.size()) == 0U) || are_equal))
    {
        (void)pthread_setname_np(runtime_app_th, "runtime_app_th");
    }
#endif
    LOG_TRACE("START")

    if (nullptr != m_app_gw)
    {
        if (instance_id != ANY_INSTANCE)
        {
            LOG_DEBUG("registering message handler { service:"
                      << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "method:" << HEX_FORMAT(method_id) << "major:" << HEX_FORMAT(major) << "}")
            m_app_gw->register_message_handler(service_id, instance_id, method_id, major, message_handler);
        }
        else
        {
            LOG_ERROR("could not register message handler : invalid instance id { service:"
                      << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "method:" << HEX_FORMAT(method_id) << "major:" << HEX_FORMAT(major) << "}")
        }
    }
    else
    {
        LOG_ERROR("could not register message handler : application is not "
                  "initialized { app:"
                  << m_apl_name << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "method:" << HEX_FORMAT(method_id) << "major:" << HEX_FORMAT(major) << "}")
    }

    LOG_TRACE("END")
}

/**
 * \brief Function used for unregistering message handler
 * \param[in] service_id Service ID of the service or service instance
 * \param[in] instance_id Instance ID of the service or service instance
 * \param[in] major Major version of the service or service instance
 * \param[in] minor Minor version of the service or service instance
 * \param[in] method_id Method ID of the service or service instance
 */
void runtime_application::unregister_message_handler(service_id_t service_id,
                                                     instance_id_t instance_id,
                                                     major_version_t major,
                                                     method_id_t method_id)
{
    LOG_TRACE("START")

    if (nullptr != m_app_gw)
    {
        if (instance_id != ANY_INSTANCE)
        {
            LOG_DEBUG("unregistering message handler { service:"
                      << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "method:" << HEX_FORMAT(method_id) << "major:" << HEX_FORMAT(major) << "}")
            m_app_gw->unregister_message_handler(service_id, instance_id, method_id, major);
        }
        else
        {
            LOG_ERROR("could not unregister message handler : invalid instance id { service:"
                      << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                      << "method:" << HEX_FORMAT(method_id) << "major:" << HEX_FORMAT(major) << "}")
        }
    }
    else
    {
        LOG_ERROR("could not unregister message handler : application is not initialized { app:"
                  << m_apl_name << "service:" << HEX_FORMAT(service_id) << "instance:" << HEX_FORMAT(instance_id)
                  << "method:" << HEX_FORMAT(method_id) << "major:" << HEX_FORMAT(major) << "}")
    }

    LOG_TRACE("END")
}

} // namespace someip
} // namespace com
} // namespace ara
